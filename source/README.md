# NT230 - Anti-Dynamic Analysis Demo
## Nhóm G10 Group

### Mô tả
Chương trình demo các kỹ thuật chống phân tích động (anti-dynamic analysis) bao gồm:
- **Anti-debugging**: Phát hiện debugger bằng Windows API và manual PEB check
- **Anti-VM**: Phát hiện máy ảo bằng artifact-based và hardware-based checks
- **Anti-sandbox**: Phát hiện sandbox bằng user interaction check

### Cấu trúc source code

```
source/
├── main.cpp            # Entry point, logic tổng hợp
├── payload.h/cpp       # MessageBox payload + simulated infection
├── anti_debug.h/cpp    # Anti-debugging (2 phương thức)
├── anti_vm.h/cpp       # Anti-VM (2 phương thức)
├── anti_sandbox.h/cpp  # Anti-sandbox (1 phương thức)
├── utils.h/cpp         # Tiện ích chung, debug logging
└── CMakeLists.txt      # Build system
```

### Cách build

#### Yêu cầu
- Windows 10/11
- Visual Studio 2019/2022 (MSVC compiler)
- CMake >= 3.15

#### Build bằng CMake + MSVC

```batch
REM Tạo thư mục build
cd source
mkdir build && cd build

REM Build x64
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release

REM Build x86
cmake .. -G "Visual Studio 17 2022" -A Win32
cmake --build . --config Release
```

#### Build trực tiếp bằng cl.exe

```batch
REM === x64 Basic ===
cl /DBASIC_BUILD /DUNICODE /D_UNICODE /O1 /Os /MT /W4 ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:basic_x64.exe /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib

REM === x64 Advanced ===
cl /DUNICODE /D_UNICODE /O1 /Os /MT /W4 ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:advanced_x64.exe /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib

REM === x86 (mở x86 Native Tools Command Prompt) ===
REM Tương tự nhưng output là basic_x86.exe / advanced_x86.exe
```

### Cách chạy

1. **Chạy clean** (trên máy bare-metal, không debugger):
   - Double-click `sample_basic.exe` hoặc `sample_advanced.exe`
   - Kết quả mong đợi: MessageBox hiện "G10 Group"

2. **Chạy dưới debugger** (x64dbg):
   - Mở x64dbg → File → Open → chọn sample exe
   - Kết quả mong đợi: Chương trình exit im lặng, không hiện MessageBox

3. **Chạy trong VM** (VMware/VirtualBox):
   - Kết quả mong đợi: Chương trình exit im lặng (phát hiện VM artifacts)

### Môi trường test

| Môi trường | Debugger | VM | Sandbox | Kết quả mong đợi |
|---|---|---|---|---|
| Bare-metal, clean | Không | Không | Không | MessageBox hiện |
| x64dbg | Có | - | - | Exit im lặng |
| VMware/VirtualBox | - | Có | - | Exit im lặng |
| Sandbox (không di chuột) | - | - | Có | Exit im lặng |

### Các test case

1. ✅ Chạy clean → MessageBox "G10 Group" hiện
2. ✅ Chạy dưới x64dbg → không hiện popup, exit
3. ✅ Chạy trong VM → không hiện popup, exit
4. ✅ Chạy không di chuột → không hiện popup (sandbox detection)
5. ✅ Chạy và di chuột → MessageBox hiện (môi trường sạch)

### Bản Basic vs Advanced

| Feature | Basic | Advanced |
|---|---|---|
| Anti-debug API | ✅ | ✅ |
| Anti-debug Manual PEB | ❌ | ✅ |
| Anti-debug Timing | ❌ | ✅ |
| Anti-VM Artifact | ✅ | ✅ |
| Anti-VM Hardware | ❌ | ✅ |
| Anti-sandbox Mouse | ✅ | ✅ |
| Anti-sandbox Sleep | ❌ | ✅ |

### ⚠️ Lưu ý quan trọng

**Chỉ chạy trong lab isolated** (FLARE VM / máy ảo chuyên dụng, cô lập).
Đây là bài tập học thuật – nghiêm cấm sử dụng ngoài mục đích nghiên cứu.
