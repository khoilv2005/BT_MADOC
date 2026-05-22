@echo off
REM ============================================================
REM Build script cho NT230 Anti-Dynamic Analysis Demo
REM G10 Group
REM ============================================================

echo === NT230 Anti-Dynamic Analysis - Build Script ===
echo.

REM Tạo thư mục output
if not exist "..\bin" mkdir "..\bin"
if not exist "..\bin\obj_adv64" mkdir "..\bin\obj_adv64"
if not exist "..\bin\obj_bas64" mkdir "..\bin\obj_bas64"
if not exist "..\bin\obj_adv86" mkdir "..\bin\obj_adv86"
if not exist "..\bin\obj_bas86" mkdir "..\bin\obj_bas86"

REM Thiết lập MSVC environment x64
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul 2>&1

echo [1/4] Building advanced_x64.exe...
cl /nologo /DUNICODE /D_UNICODE /utf-8 /O1 /Os /MT /W4 /EHsc ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:..\bin\advanced_x64.exe /Fo:..\bin\obj_adv64\ ^
   /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib advapi32.lib
if %ERRORLEVEL% NEQ 0 (echo FAILED: advanced_x64 & goto :error)
echo    OK

echo [2/4] Building basic_x64.exe...
cl /nologo /DBASIC_BUILD /DUNICODE /D_UNICODE /utf-8 /O1 /Os /MT /W4 /EHsc ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:..\bin\basic_x64.exe /Fo:..\bin\obj_bas64\ ^
   /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib advapi32.lib
if %ERRORLEVEL% NEQ 0 (echo FAILED: basic_x64 & goto :error)
echo    OK

echo.
echo === Switching to x86 environment ===
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul 2>&1

echo [3/4] Building advanced_x86.exe...
cl /nologo /DUNICODE /D_UNICODE /utf-8 /O1 /Os /MT /W4 /EHsc ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:..\bin\advanced_x86.exe /Fo:..\bin\obj_adv86\ ^
   /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib advapi32.lib
if %ERRORLEVEL% NEQ 0 (echo FAILED: advanced_x86 & goto :error)
echo    OK

echo [4/4] Building basic_x86.exe...
cl /nologo /DBASIC_BUILD /DUNICODE /D_UNICODE /utf-8 /O1 /Os /MT /W4 /EHsc ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:..\bin\basic_x86.exe /Fo:..\bin\obj_bas86\ ^
   /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib advapi32.lib
if %ERRORLEVEL% NEQ 0 (echo FAILED: basic_x86 & goto :error)
echo    OK

echo.
echo === Build completed successfully! ===
echo Output files:
dir /B ..\bin\*.exe
echo.
goto :end

:error
echo.
echo === BUILD FAILED ===
exit /b 1

:end
echo === Done ===
