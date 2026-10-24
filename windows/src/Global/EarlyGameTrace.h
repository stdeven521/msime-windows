#pragma once
#include <Windows.h>

// Explicit developer build + per-user opt-in. Never call from DllMain.
namespace EarlyGameTrace
{
#ifdef MSIME_EARLY_GAME_TRACE
void Initialize() noexcept;
void Event(const wchar_t *event, ULONG_PTR a = 0, ULONG_PTR b = 0, ULONG_PTR c = 0) noexcept;
#else
inline void Initialize() noexcept
{
}
inline void Event(const wchar_t *, ULONG_PTR = 0, ULONG_PTR = 0, ULONG_PTR = 0) noexcept
{
}
#endif
inline HRESULT Result(const wchar_t *event, HRESULT result) noexcept
{
    Event(event, static_cast<ULONG_PTR>(result));
    return result;
}
} // namespace EarlyGameTrace
