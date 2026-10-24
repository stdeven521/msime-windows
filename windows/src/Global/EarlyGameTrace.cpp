#include "EarlyGameTrace.h"
#ifdef MSIME_EARLY_GAME_TRACE
#include "Globals.h"
#include <shlobj.h>
#include <KnownFolders.h>
#include <atomic>
#include <cwchar>
#include <string>

namespace EarlyGameTrace
{
namespace
{
constexpr DWORD Capacity = 256;
constexpr LONGLONG MaxBytes = 4 * 1024 * 1024;
struct Record
{
    ULONGLONG tick;
    DWORD thread;
    wchar_t event[80];
    ULONG_PTR a, b, c;
};
SRWLOCK lock = SRWLOCK_INIT;
Record records[Capacity]{};
DWORD count = 0;
bool scheduled = false;
std::atomic<bool> enabled{false};
std::atomic<DWORD> dropped{0};
INIT_ONCE once = INIT_ONCE_STATIC_INIT;
ULONGLONG deadline = 0;
// Read-only debugger metadata, including failures before the log is enabled.
volatile DWORD initStage = 0;
volatile DWORD optInStatus = ERROR_SUCCESS;
volatile DWORD optInValue = 0;
void CALLBACK Flush(PTP_CALLBACK_INSTANCE instance, PVOID module);

void ScheduleLocked()
{
    if (!scheduled && count != 0)
    {
        HMODULE module = PinThisModuleForCallback();
        if (module)
        {
            scheduled = TrySubmitThreadpoolCallback(Flush, module, nullptr) != FALSE;
            if (!scheduled)
                FreeLibrary(module);
        }
    }
}

bool OptedIn()
{
    DWORD value = 0, bytes = sizeof(value);
    const LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, L"Software\\Metasequoia\\Debug", L"EarlyGameTrace",
                                        RRF_RT_REG_DWORD, nullptr, &value, &bytes);
    optInStatus = status;
    optInValue = value;
    if (status == ERROR_SUCCESS)
        return value == 1;
    // Some hosts cannot see the developer's per-user registry switch. An
    // explicit marker in this diagnostic DLL's version directory is fallback
    // opt-in. Only the worker/initialization reads it, never key callbacks.
    wchar_t path[32768]{};
    const DWORD length = GetModuleFileNameW(Global::dllInstanceHandle, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path))
        return false;
    wchar_t *end = wcsrchr(path, L'\\');
    if (!end || wcscpy_s(end + 1, ARRAYSIZE(path) - (end + 1 - path), L"early-game-trace.enabled") != 0)
        return false;
    const DWORD attributes = GetFileAttributesW(path);
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

BOOL CALLBACK Init(PINIT_ONCE, PVOID, PVOID *)
{
    wchar_t process[32768]{};
    initStage = 1;
    if (!GetModuleFileNameW(nullptr, process, ARRAYSIZE(process)))
        return TRUE;
    initStage = 2;
    const wchar_t *name = wcsrchr(process, L'\\');
    if (_wcsicmp(name ? name + 1 : process, L"SpaceEngineers.exe") != 0)
        return TRUE;
    initStage = 3;
    if (!OptedIn())
        return TRUE;
    deadline = GetTickCount64() + 15 * 60 * 1000;
    enabled.store(true, std::memory_order_release);
    initStage = 4;
    return TRUE;
}

HANDLE OpenTrace()
{
    wchar_t name[100]{};
    swprintf_s(name, L"\\MSIME-SpaceEngineers-%lu.log", GetCurrentProcessId());
    PWSTR folder = nullptr;
    HANDLE file = INVALID_HANDLE_VALUE;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Desktop, 0, nullptr, &folder)))
    {
        std::wstring path = std::wstring(folder) + name;
        CoTaskMemFree(folder);
        file = CreateFileW(path.c_str(), FILE_APPEND_DATA | FILE_READ_ATTRIBUTES, FILE_SHARE_READ, nullptr, OPEN_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    if (file == INVALID_HANDLE_VALUE && SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &folder)))
    {
        std::wstring path = std::wstring(folder) + L"\\metasequoiaime";
        CoTaskMemFree(folder);
        CreateDirectoryW(path.c_str(), nullptr);
        path += L"\\logs";
        CreateDirectoryW(path.c_str(), nullptr);
        path += name;
        file = CreateFileW(path.c_str(), FILE_APPEND_DATA | FILE_READ_ATTRIBUTES, FILE_SHARE_READ, nullptr, OPEN_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    return file;
}

void CALLBACK Flush(PTP_CALLBACK_INSTANCE instance, PVOID module)
{
    FreeLibraryWhenCallbackReturns(instance, static_cast<HMODULE>(module));
    Sleep(250);
    // Only this worker does registry/file I/O. No text, window titles, candidates or commits.
    try
    {
        if (!OptedIn())
            enabled.store(false, std::memory_order_release);
        Record batch[Capacity];
        AcquireSRWLockExclusive(&lock);
        const DWORD size = count;
        memcpy(batch, records, size * sizeof(Record));
        count = 0;
        // Keep scheduled set until all file work completes: only one writer per process.
        ReleaseSRWLockExclusive(&lock);
        if (enabled.load(std::memory_order_acquire))
        {
            HANDLE file = OpenTrace();
            if (file != INVALID_HANDLE_VALUE)
            {
                LARGE_INTEGER length{};
                if (GetFileSizeEx(file, &length) && length.QuadPart < MaxBytes)
                {
                    if (length.QuadPart == 0)
                    {
                        const wchar_t header[] = L"\xfeffMSIME v0.11.1 early trace v1; SpaceEngineers.exe only; a/b/c "
                                                 L"are hexadecimal metadata\r\n";
                        DWORD written;
                        WriteFile(file, header, sizeof(header) - sizeof(wchar_t), &written, nullptr);
                        length.QuadPart += sizeof(header);
                    }
                    for (DWORD i = 0; i < size; ++i)
                    {
                        wchar_t line[256]{};
                        const auto &r = batch[i];
                        const int units =
                            swprintf_s(line, L"tick=%llu pid=%lu tid=%lu %s a=%llx b=%llx c=%llx dropped=%lu\r\n",
                                       r.tick, GetCurrentProcessId(), r.thread, r.event,
                                       static_cast<unsigned long long>(r.a), static_cast<unsigned long long>(r.b),
                                       static_cast<unsigned long long>(r.c), dropped.exchange(0));
                        if (units <= 0 || length.QuadPart + units * sizeof(wchar_t) > MaxBytes)
                            break;
                        DWORD written = 0;
                        if (!WriteFile(file, line, units * sizeof(wchar_t), &written, nullptr))
                            break;
                        length.QuadPart += written;
                    }
                }
                CloseHandle(file);
            }
        }
    }
    catch (...)
    {
    } // Diagnostic failure cannot escape into a host callback.
    AcquireSRWLockExclusive(&lock);
    scheduled = false;
    if (!enabled.load(std::memory_order_acquire))
        count = 0;
    else
        ScheduleLocked();
    ReleaseSRWLockExclusive(&lock);
}
} // namespace

void Initialize() noexcept
{
    InitOnceExecuteOnce(&once, Init, nullptr, nullptr);
}

void Event(const wchar_t *event, ULONG_PTR a, ULONG_PTR b, ULONG_PTR c) noexcept
{
    if (!enabled.load(std::memory_order_acquire) || GetTickCount64() > deadline)
        return;
    if (!TryAcquireSRWLockExclusive(&lock))
    {
        dropped.fetch_add(1);
        return;
    }
    if (count < Capacity)
    {
        auto &r = records[count++];
        r.tick = GetTickCount64();
        r.thread = GetCurrentThreadId();
        wcsncpy_s(r.event, event, _TRUNCATE);
        r.a = a;
        r.b = b;
        r.c = c;
    }
    else
        dropped.fetch_add(1);
    ScheduleLocked();
    ReleaseSRWLockExclusive(&lock);
}
} // namespace EarlyGameTrace
#endif
