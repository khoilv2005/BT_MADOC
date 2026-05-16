#ifndef UTILS_H
#define UTILS_H

#include <windows.h>
#include <string>

// ============================================================
// Utility Module
// Các hàm tiện ích dùng chung cho các module
// ============================================================

// Log thông tin debug (chỉ hiển thị khi build DEBUG)
void DebugLog(const wchar_t* message);

// Log với format string
void DebugLogf(const wchar_t* format, ...);

// Lấy tên chương trình hiện tại
std::wstring GetCurrentExeName();

#endif // UTILS_H
