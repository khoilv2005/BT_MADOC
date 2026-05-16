#include "utils.h"
#include <cstdarg>
#include <cstdio>

// ============================================================
// Utility Functions
// ============================================================

/**
 * DebugLog() - Xuất thông báo debug
 * 
 * Chỉ hoạt động khi build với _DEBUG defined.
 * Dùng OutputDebugString để ghi vào debug output,
 * có thể xem bằng DbgView hoặc Visual Studio Output window.
 */
void DebugLog(const wchar_t* message)
{
#ifdef _DEBUG
    OutputDebugStringW(L"[G10-AntiDynamic] ");
    OutputDebugStringW(message);
    OutputDebugStringW(L"\n");
#else
    // Release build: không xuất gì
    (void)message;
#endif
}

/**
 * DebugLogf() - Xuất thông báo debug có format
 */
void DebugLogf(const wchar_t* format, ...)
{
#ifdef _DEBUG
    wchar_t buffer[512];
    va_list args;
    va_start(args, format);
    _vsnwprintf_s(buffer, _countof(buffer), _TRUNCATE, format, args);
    va_end(args);
    DebugLog(buffer);
#else
    (void)format;
#endif
}

/**
 * GetCurrentExeName() - Lấy tên file exe hiện tại
 */
std::wstring GetCurrentExeName()
{
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    std::wstring fullPath(path);
    size_t pos = fullPath.find_last_of(L"\\/");
    if (pos != std::wstring::npos)
        return fullPath.substr(pos + 1);
    return fullPath;
}
