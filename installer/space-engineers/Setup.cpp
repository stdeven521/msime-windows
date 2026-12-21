#define UNICODE
#define _UNICODE
#include <windows.h>

#include <fstream>
#include <sddl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>
#include <vector>

struct Payload {
  int id;
  const wchar_t *name;
};
const Payload files[] = {{101, L"MetasequoiaIME_Setup_v0.11.1.exe"},
                         {102, L"MetasequoiaImeTsf.dll"},
                         {103, L"Apply-R7.ps1"},
                         {104, L"Install.ps1"},
                         {105, L"dll-sha256.txt"},
                         {106, L"LICENSE"},
                         {107, L"THIRD_PARTY_NOTICES.txt"},
                         {108, L"README.md"},
                         {109, L"Install-Plan.ps1"},
                         {110, L"Update.ps1"},
                         {111, L"MetasequoiaImeServer.exe"},
                         {112, L"MetasequoiaImeSettings.exe"},
                         {113, L"MetasequoiaImeServer.exe.sha256"},
                         {114, L"MetasequoiaImeSettings.exe.sha256"}};
bool extract(const std::wstring &dir) {
  for (auto file : files) {
    HRSRC r = FindResourceW(nullptr, MAKEINTRESOURCEW(file.id), RT_RCDATA);
    if (!r)
      return false;
    auto data = LockResource(LoadResource(nullptr, r));
    DWORD size = SizeofResource(nullptr, r), written = 0;
    HANDLE h = CreateFileW((dir + L"\\" + file.name).c_str(), GENERIC_WRITE, 0,
                           nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
      return false;
    bool ok = WriteFile(h, data, size, &written, nullptr) && written == size;
    CloseHandle(h);
    if (!ok)
      return false;
  }
  return true;
}
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
  int argc = 0;
  auto argv = CommandLineToArgvW(GetCommandLineW(), &argc);
  if (argc == 2 &&
      (std::wstring(argv[1]) == L"/help" ||
       std::wstring(argv[1]) == L"--help" || std::wstring(argv[1]) == L"/?")) {
    const char *help =
        "Metasequoia Space Engineers FULL Setup r8 ABC (unsigned)\r\nContains "
        "upstream v0.11.1 full installer plus r7 DLL and ABC "
        "Server/Settings.\r\nNo arguments: install base if missing, wait for "
        "wizard, then apply r7 automatically.\r\n/rollback: restore original "
        "Server, Settings and x64 DLL registration.\r\n/extract "
        "<NEW_DIRECTORY>: unpack ALL payloads for review; no install, no "
        "UAC.\r\n/help, --help, /?: show this help; no install, no "
        "UAC.\r\nWindows x64 only. Save work and exit Space Engineers before "
        "installing.\r\nOther installed versions will not be downgraded.\r\n";
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!out || out == INVALID_HANDLE_VALUE) {
      AttachConsole(ATTACH_PARENT_PROCESS);
      out = GetStdHandle(STD_OUTPUT_HANDLE);
    }
    DWORD written = 0;
    if (!out || out == INVALID_HANDLE_VALUE ||
        !WriteFile(out, help, static_cast<DWORD>(strlen(help)), &written,
                   nullptr))
      MessageBoxW(nullptr,
                  L"小马哥水杉 r8 内含官方 v0.11.1、r7 修复和智能 ABC "
                  L"常用字。\n双击：安装原版后自动应用修复。\n/"
                  L"rollback：恢复原版服务、设置和 DLL\n/extract "
                  L"<新目录>：只解包审查，不安装、不提权\n/"
                  L"help：帮助\n未签名测试版，仅支持 Windows x64。",
                  L"安装帮助", MB_OK);
    LocalFree(argv);
    return 0;
  }
  bool verify = argc == 3 && std::wstring(argv[1]) == L"/extract";
  bool rollback = argc == 2 && std::wstring(argv[1]) == L"/rollback";
  bool elevated = argc == 2 && std::wstring(argv[1]) == L"/install-elevated";
  bool elevatedRollback =
      argc == 2 && std::wstring(argv[1]) == L"/rollback-elevated";
  if (verify) {
    std::wstring dest = argv[2];
    LocalFree(argv);
    if (!CreateDirectoryW(dest.c_str(), nullptr))
      return 2;
    return extract(dest) ? 0 : 3;
  }
  if (argc != 1 && !rollback && !elevated && !elevatedRollback) {
    LocalFree(argv);
    return 2;
  }
  LocalFree(argv);
  if (!elevated && !elevatedRollback) {
    const wchar_t *msg =
        rollback ? L"恢复官方 v0.11.1 的服务、设置和 x64 "
                   L"DLL？\n请先保存工作并退出太空工程师。"
                 : L"安装小马哥水杉输入法 r8 · 太空工程师 1 兼容版？\n\n本 EXE "
                   L"是完整整合包，已内置官方 v0.11.1 安装器、词库、r7 "
                   L"修复和智能 ABC "
                   L"首选词，无需自行下载前置包或手动打补丁。\n\n首次安装：完成"
                   L"内置的官方安装向导后，本程序自动继续应用修复。已有对应版本"
                   L"：直接应用修复。请保留本程序运行。\n\n将备份并替换服务和设"
                   L"置程序，水杉会短暂停止。修改版未签名，管理员窗口输入可能受"
                   L"限。其他游戏未测试；早期诊断默认关闭。不安装任何测试根证书"
                   L"。\n\n请先保存工作、退出游戏。是否继续？";
    if (MessageBoxW(nullptr, msg, L"Metasequoia Space Engineers r8",
                    MB_OKCANCEL | MB_ICONINFORMATION) != IDOK)
      return 1223;
    wchar_t self[32768];
    GetModuleFileNameW(nullptr, self, 32768);
    SHELLEXECUTEINFOW info{sizeof(info)};
    info.fMask = SEE_MASK_NOCLOSEPROCESS;
    info.lpVerb = L"runas";
    info.lpFile = self;
    info.lpParameters = rollback ? L"/rollback-elevated" : L"/install-elevated";
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info))
      return GetLastError();
    WaitForSingleObject(info.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(info.hProcess, &code);
    CloseHandle(info.hProcess);
    if (code == 0) {
      wchar_t path[MAX_PATH] = {};
      DWORD len = GetEnvironmentVariableW(L"ProgramFiles", path, MAX_PATH);
      if (len && len < MAX_PATH && !IsUserAnAdmin()) {
        std::wstring server =
            std::wstring(path) +
            L"\\metasequoiaime\\server\\MetasequoiaImeServer.exe";
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        PROCESS_INFORMATION pi{};
        if (CreateProcessW(server.c_str(), nullptr, nullptr, nullptr, FALSE, 0,
                           nullptr, nullptr, &si, &pi)) {
          CloseHandle(pi.hThread);
          CloseHandle(pi.hProcess);
        }
      }
    }
    return code;
  }
  wchar_t tmp[MAX_PATH];
  if (!GetTempPathW(MAX_PATH, tmp))
    return 4;
  GUID guid;
  if (FAILED(CoCreateGuid(&guid)))
    return 4;
  wchar_t guidText[40];
  StringFromGUID2(guid, guidText, 40);
  std::wstring dir = std::wstring(tmp) + L"MSIME-SE-r8-" + guidText;
  PSECURITY_DESCRIPTOR sd = nullptr;
  // Payloads cannot be replaced by non-elevated processes before execution.
  if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
          L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)", SDDL_REVISION_1, &sd,
          nullptr))
    return 4;
  SECURITY_ATTRIBUTES sa{sizeof(sa), sd, FALSE};
  bool made = CreateDirectoryW(dir.c_str(), &sa);
  LocalFree(sd);
  if (!made || !extract(dir)) {
    MessageBoxW(nullptr, L"Failed to unpack the installer.",
                L"Installation failed", MB_ICONERROR);
    return 4;
  }
  wchar_t sys[MAX_PATH];
  GetSystemDirectoryW(sys, MAX_PATH);
  std::wstring exe =
      std::wstring(sys) + L"\\WindowsPowerShell\\v1.0\\powershell.exe";
  std::wstring command =
      L"\"" + exe +
      L"\" -NoProfile -NonInteractive -ExecutionPolicy RemoteSigned -File \"" +
      dir + L"\\Install.ps1\"" + (elevatedRollback ? L" -Rollback" : L"");
  STARTUPINFOW si{sizeof(si)};
  PROCESS_INFORMATION pi{};
  DWORD code = 1;
  if (CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE,
                     CREATE_NEW_CONSOLE, nullptr, dir.c_str(), &si, &pi)) {
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
  }
  if (code == 0) {
    for (auto file : files)
      DeleteFileW((dir + L"\\" + file.name).c_str());
    DeleteFileW((dir + L"\\install-result.txt").c_str());
    RemoveDirectoryW(dir.c_str());
    MessageBoxW(
        nullptr,
        elevatedRollback
            ? L"已恢复原版服务、设置程序和 x64 DLL。请重启使用输入法的应用。"
            : L"整合安装完成，已核对游戏修复和首选词程序。\n请在水杉设置 → "
              L"输入中使用中文全拼。\n请重启太空工程师和其他输入应用。\n若游戏"
              L"不能选择水杉，请开启设置中的游戏兼容名称后重启游戏。\n恢复原版"
              L"：运行本 EXE 并加 /rollback 参数。",
        L"安装完成", MB_OK | MB_ICONINFORMATION);
  } else {
    std::wstring msg =
        L"Installation stopped. No success is claimed. If upstream setup "
        L"completed, it remains installed.\n\nDiagnostic details (failure.txt) "
        L"and extracted files:\n" +
        dir;
    MessageBoxW(nullptr, msg.c_str(), L"Installation failed",
                MB_OK | MB_ICONERROR);
  }
  return code;
}
