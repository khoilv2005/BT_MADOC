# Hướng dẫn Test / Demo — NT230 Anti-Dynamic Analysis
## Nhóm G10 Group

> ⚠️ **Lưu ý**: Chỉ chạy trong **lab isolated** (FLARE VM / máy ảo chuyên dụng, cô lập mạng).  
> Đây là bài tập học thuật — nghiêm cấm sử dụng ngoài mục đích nghiên cứu.

---

## Mục lục

1. [Chuẩn bị môi trường](#1-chuẩn-bị-môi-trường)
2. [Build từ source](#2-build-từ-source)
3. [Test Case 1 — Chạy clean (payload hiện)](#3-test-case-1--chạy-clean-payload-hiện)
4. [Test Case 2 — Anti-Debugging (x64dbg)](#4-test-case-2--anti-debugging-x64dbg)
5. [Test Case 3 — Anti-VM (VMware / VirtualBox)](#5-test-case-3--anti-vm-vmware--virtualbox)
6. [Test Case 4 — Anti-Sandbox (mouse movement)](#6-test-case-4--anti-sandbox-mouse-movement)
7. [Phân tích Static (PEStudio / DIE / strings)](#7-phân-tích-static-pestudio--die--strings)
8. [Phân tích Dynamic (ProcMon / Process Explorer)](#8-phân-tích-dynamic-procmon--process-explorer)
9. [Test YARA rule](#9-test-yara-rule)
10. [Bảng tổng hợp kết quả](#10-bảng-tổng-hợp-kết-quả)
11. [Ghi video demo](#11-ghi-video-demo)

---

## 1. Chuẩn bị môi trường

### Tools cần cài đặt

| Tool | Mục đích | Link tải |
|------|----------|----------|
| Visual Studio 2022 | Build source code | [visualstudio.com](https://visualstudio.microsoft.com/) |
| x64dbg | Test anti-debugging | [x64dbg.com](https://x64dbg.com/) |
| PEStudio | Phân tích static PE | [winitor.com](https://www.winitor.com/) |
| Detect It Easy (DIE) | Nhận diện compiler/packer | [github.com/horsicq/DIE-engine](https://github.com/horsicq/DIE-engine) |
| Process Monitor | Phân tích dynamic (registry, file, process) | [Sysinternals](https://learn.microsoft.com/en-us/sysinternals/downloads/procmon) |
| Process Explorer | Xem process tree | [Sysinternals](https://learn.microsoft.com/en-us/sysinternals/downloads/process-explorer) |
| YARA | Test YARA rule | [virustotal.github.io/yara](https://virustotal.github.io/yara/) |

### Môi trường test đề xuất

| # | Môi trường | Mô tả |
|---|-----------|-------|
| A | **Bare-metal** (hoặc máy sạch giả lập) | Máy thật không có VM tools, không debugger — dùng để test payload clean |
| B | **FLARE VM** (VMware/VirtualBox) | Máy ảo cài tools phân tích — dùng để test anti-VM, anti-debug |

---

## 2. Build từ source

### Cách 1: Dùng build script (khuyến nghị)

```batch
cd d:\UIT\Cơ chế\BT\source
build.bat
```

Kết quả sẽ tạo 4 file trong thư mục `bin/`:

| File | Mô tả |
|------|-------|
| `basic_x64.exe` | Bản basic, 64-bit — chỉ API anti-debug + artifact anti-VM |
| `basic_x86.exe` | Bản basic, 32-bit |
| `advanced_x64.exe` | Bản advanced, 64-bit — full checks |
| `advanced_x86.exe` | Bản advanced, 32-bit |

### Cách 2: Build thủ công bằng cl.exe

Mở **x64 Native Tools Command Prompt for VS 2022**, chạy:

```batch
cd d:\UIT\Cơ chế\BT\source

REM Build bản advanced x64
cl /nologo /DUNICODE /D_UNICODE /O1 /Os /MT /W4 /EHsc ^
   main.cpp payload.cpp anti_debug.cpp anti_vm.cpp anti_sandbox.cpp utils.cpp ^
   /Fe:..\bin\advanced_x64.exe ^
   /link /SUBSYSTEM:WINDOWS iphlpapi.lib user32.lib advapi32.lib
```

Đổi sang **x86 Native Tools Command Prompt** để build x86. Thêm `/DBASIC_BUILD` để build bản basic.

---

## 3. Test Case 1 — Chạy clean (payload hiện)

**Mục tiêu**: Xác nhận payload MessageBox hiện đúng khi môi trường sạch.

### Các bước

1. **Đảm bảo** không có debugger nào đang chạy (tắt x64dbg, IDA, WinDbg).
2. **Đảm bảo** đang chạy trên máy thật (hoặc máy ảo **không** cài VMware Tools / VBox Guest Additions).
3. Double-click `basic_x64.exe` (hoặc `advanced_x64.exe`).
4. **Quan trọng** (bản advanced): **Di chuyển chuột** trong 3 giây đầu tiên (anti-sandbox sẽ kiểm tra).
5. Chờ MessageBox hiện lên.

### Kết quả mong đợi

```
┌──────────────────────────────────────┐
│  G10 Group - Payload                 │
│──────────────────────────────────────│
│                                      │
│  G10 Group                           │
│                                      │
│  NT230 - Cơ chế hoạt động của mã độc │
│  Anti-Dynamic Analysis Demo          │
│                                      │
│  Payload executed successfully!      │
│  Không phát hiện môi trường phân tích│
│                                      │
│              [ OK ]                  │
└──────────────────────────────────────┘
```

Đồng thời kiểm tra file marker đã được tạo:

```batch
type C:\LabDemo\infected_marker.txt
```

Nội dung mong đợi:
```
Simulated infection by G10 Group
NT230 - Anti-Dynamic Analysis Lab Demo
This file was created as part of a lab exercise.
```

### Screenshot cần chụp
- ✅ Cửa sổ MessageBox hiện mã nhóm
- ✅ File `infected_marker.txt` đã được tạo

---

## 4. Test Case 2 — Anti-Debugging (x64dbg)

**Mục tiêu**: Chương trình phát hiện debugger và exit im lặng.

### Test 2a — Mở trực tiếp trong x64dbg

1. Mở **x64dbg** (dùng x64dbg cho exe 64-bit, x32dbg cho 32-bit).
2. File → Open → chọn `advanced_x64.exe`.
3. Nhấn **F9** (Run) để chạy.
4. Quan sát: chương trình **exit im lặng**, không có MessageBox.

### Test 2b — Attach debugger sau khi chạy

1. Double-click `advanced_x64.exe`.
2. Nhanh chóng mở x64dbg → File → **Attach** → chọn process `advanced_x64.exe`.
3. Kết quả: nếu attach kịp trước khi check xong → exit im lặng.

### Test 2c — So sánh Basic vs Advanced

| Kỹ thuật | Basic | Advanced |
|----------|-------|----------|
| `IsDebuggerPresent()` | ✅ Phát hiện | ✅ Phát hiện |
| `CheckRemoteDebuggerPresent()` | ✅ Phát hiện | ✅ Phát hiện |
| Manual PEB `BeingDebugged` | ❌ Không check | ✅ Phát hiện |
| Timing anomaly | ❌ Không check | ✅ Phát hiện (khi single-step) |

### Kết quả mong đợi

| Trường hợp | Debugger? | MessageBox? |
|------------|-----------|-------------|
| Chạy bình thường | Không | ✅ Hiện |
| Chạy trong x64dbg | Có | ❌ Không hiện, exit im lặng |
| Attach debugger | Có | ❌ Không hiện, exit im lặng |

### Screenshot cần chụp
- ✅ x64dbg mở sample → process exit, không popup
- ✅ x64dbg Log/Console hiện process terminated

---

## 5. Test Case 3 — Anti-VM (VMware / VirtualBox)

**Mục tiêu**: Chương trình phát hiện VM và exit im lặng.

### Test 3a — Chạy trong VM có Guest Tools

1. Đảm bảo đang trong **VMware** (có VMware Tools) hoặc **VirtualBox** (có Guest Additions).
2. Copy `advanced_x64.exe` vào VM.
3. Double-click chạy.
4. Kết quả mong đợi: **Exit im lặng** (phát hiện VM registry/process/MAC).

### Test 3b — Xác minh VM artifact nào bị phát hiện

Kiểm tra thủ công các artifact:

```batch
REM Kiểm tra registry
reg query "HKLM\SOFTWARE\VMware, Inc.\VMware Tools" 2>nul && echo [FOUND] VMware Tools registry
reg query "HKLM\SOFTWARE\Oracle\VirtualBox Guest Additions" 2>nul && echo [FOUND] VirtualBox registry

REM Kiểm tra process
tasklist | findstr /i "vmtoolsd VBoxService VBoxTray vmwaretray" && echo [FOUND] VM process

REM Kiểm tra MAC address (3 byte đầu)
getmac /v | findstr /i "00-0C-29 00-50-56 08-00-27 00-15-5D"
```

### Test 3c — So sánh Basic vs Advanced

| Kỹ thuật | Basic | Advanced |
|----------|-------|----------|
| Registry keys VM | ✅ Check | ✅ Check |
| Process scan | ✅ Check | ✅ Check |
| MAC address OUI | ✅ Check | ✅ Check |
| Disk size < 60GB | ❌ Không | ✅ Check |
| RAM ≤ 2GB | ❌ Không | ✅ Check |
| CPU ≤ 2 cores | ❌ Không | ✅ Check |

### Kết quả mong đợi

| Môi trường | VM Artifact | Hardware Flag | Payload |
|-----------|-------------|---------------|---------|
| FLARE VM (VMware) | ✅ Phát hiện | Có thể có | ❌ Exit im lặng |
| Bare-metal | ❌ Không | ❌ Không | ✅ MessageBox |

### Screenshot cần chụp
- ✅ Chạy trong VM → không hiện popup
- ✅ Output `reg query` / `tasklist` thấy artifact
- ✅ Chạy trên bare-metal → popup hiện

---

## 6. Test Case 4 — Anti-Sandbox (mouse movement)

**Mục tiêu**: Chương trình phát hiện không có tương tác user → exit.

### Test 4a — Không di chuột (mô phỏng sandbox)

1. Double-click `advanced_x64.exe`.
2. **KHÔNG di chuột** trong 3 giây đầu.
3. Kết quả mong đợi: **Exit im lặng** (sandbox detection).

### Test 4b — Di chuột (user thật)

1. Double-click `advanced_x64.exe`.
2. **Di chuyển chuột liên tục** trong 3 giây đầu.
3. Kết quả mong đợi: MessageBox hiện (nếu không bị chặn bởi anti-debug/anti-VM).

### Test 4c — Sleep acceleration (chỉ bản Advanced)

Bản advanced có thêm check: nếu `Sleep(2000)` bị sandbox rút ngắn xuống < 1500ms → phát hiện.

Trên máy thật, sleep hoạt động bình thường nên check này sẽ **PASS** (không phát hiện sandbox).

### Kết quả mong đợi

| Hành vi user | Sandbox? | Payload |
|-------------|----------|---------|
| Không di chuột 3s | ✅ Nghi ngờ | ❌ Exit im lặng |
| Di chuột trong 3s | ❌ User thật | ✅ MessageBox |

### Screenshot cần chụp
- ✅ Không di chuột → exit im lặng
- ✅ Di chuột → MessageBox hiện

---

## 7. Phân tích Static (PEStudio / DIE / strings)

### 7a — PEStudio

1. Mở PEStudio → kéo thả `advanced_x64.exe` vào.
2. Chụp screenshot các tab:
   - **General**: Architecture (x64), Subsystem (Windows GUI), Compiler
   - **Imports**: Tìm các API đáng chú ý:
     - `kernel32.dll`: `IsDebuggerPresent`, `CheckRemoteDebuggerPresent`, `GetTickCount64`, `Sleep`, `GetCursorPos`, `ExitProcess`
     - `user32.dll`: `MessageBoxW`
     - `advapi32.dll`: `RegOpenKeyExW`, `RegCloseKey`
     - `iphlpapi.dll`: `GetAdaptersInfo`
   - **Strings**: Tìm `G10 Group`, `VMware`, `VirtualBox`, `sandbox`

### 7b — Detect It Easy (DIE)

1. Mở DIE → chọn `advanced_x64.exe`.
2. Chụp screenshot:
   - Compiler: Microsoft Visual C++
   - Linker version
   - Không bị pack (plain PE)

### 7c — strings (command line)

```batch
strings advanced_x64.exe | findstr /i "G10 debug VMware VBox sandbox"
```

Kết quả mong đợi: thấy các string như `G10 Group`, `IsDebuggerPresent`, `VMware`, `VBoxService`, etc.

### Screenshot cần chụp
- ✅ PEStudio: General info
- ✅ PEStudio: Import table (highlight API anti-analysis)
- ✅ PEStudio: Strings đáng chú ý
- ✅ DIE: Compiler/Linker info

---

## 8. Phân tích Dynamic (ProcMon / Process Explorer)

### 8a — Process Monitor (ProcMon)

1. Mở ProcMon.
2. Set filter: `Process Name is advanced_x64.exe then Include`.
3. Chạy `advanced_x64.exe`.
4. Quan sát các sự kiện:

| Loại event | Mong đợi thấy |
|-----------|----------------|
| `RegOpenKey` | Truy cập `HKLM\SOFTWARE\VMware, Inc.\VMware Tools`, `...\Oracle\VirtualBox Guest Additions` |
| `Process Create` | Snapshot process list (CreateToolhelp32Snapshot) |
| `File Create` | `C:\LabDemo\infected_marker.txt` (nếu clean) |
| `Process Exit` | Exit code 0 (nếu detect) |

### 8b — Process Explorer

1. Mở Process Explorer.
2. Chạy sample.
3. Quan sát:
   - Process xuất hiện rồi biến mất nhanh (nếu detect VM).
   - Hoặc process chạy rồi hiện MessageBox (nếu clean).

### So sánh hành vi Clean vs Detect

| Sự kiện | Clean | Detect |
|---------|-------|--------|
| Registry access | ✅ Có (check VM keys) | ✅ Có |
| MessageBox call | ✅ Có | ❌ Không |
| File create (marker) | ✅ Có | ❌ Không |
| Process lifetime | Vài giây (chờ user đóng popup) | < 1 giây |

### Screenshot cần chụp
- ✅ ProcMon: Filter setup
- ✅ ProcMon: Registry access events (VM artifact check)
- ✅ ProcMon: File create event (infected_marker.txt) khi clean
- ✅ Process Explorer: Process tree

---

## 9. Test YARA rule

### Chuẩn bị

Cài YARA hoặc dùng yara64.exe portable.

### Chạy test

```batch
cd d:\UIT\Cơ chế\BT

REM Scan PE files
yara64.exe rules\nt230_g10.yar bin\advanced_x64.exe
yara64.exe rules\nt230_g10.yar bin\basic_x64.exe

REM Scan marker file (nếu đã tạo)
yara64.exe rules\nt230_g10.yar C:\LabDemo\infected_marker.txt
```

### Kết quả mong đợi

```
NT230_AntiDynamic_Demo_G10 bin\advanced_x64.exe
NT230_AntiDynamic_Demo_G10 bin\basic_x64.exe
NT230_AntiDynamic_SimulatedInfection_G10 C:\LabDemo\infected_marker.txt
```

### Screenshot cần chụp
- ✅ YARA scan match trên PE file
- ✅ YARA scan match trên infection marker

---

## 10. Bảng tổng hợp kết quả

Điền vào bảng sau khi test xong (dùng cho báo cáo):

| # | Test Case | File | Môi trường | Debugger | Di chuột | Kết quả | Pass? |
|---|-----------|------|-----------|----------|----------|---------|-------|
| 1 | Clean run | basic_x64.exe | Bare-metal | ❌ | ✅ | MessageBox hiện | ☐ |
| 2 | Clean run | advanced_x64.exe | Bare-metal | ❌ | ✅ | MessageBox hiện | ☐ |
| 3 | Anti-debug | advanced_x64.exe | x64dbg | ✅ | — | Exit im lặng | ☐ |
| 4 | Anti-debug | basic_x64.exe | x64dbg | ✅ | — | Exit im lặng | ☐ |
| 5 | Anti-VM | advanced_x64.exe | VMware/VBox | ❌ | ✅ | Exit im lặng | ☐ |
| 6 | Anti-VM | basic_x64.exe | VMware/VBox | ❌ | ✅ | Exit im lặng | ☐ |
| 7 | Anti-sandbox | advanced_x64.exe | Bare-metal | ❌ | ❌ | Exit im lặng | ☐ |
| 8 | Anti-sandbox | advanced_x64.exe | Bare-metal | ❌ | ✅ | MessageBox hiện | ☐ |
| 9 | x86 basic | basic_x86.exe | Bare-metal | ❌ | ✅ | MessageBox hiện | ☐ |
| 10 | x86 advanced | advanced_x86.exe | Bare-metal | ❌ | ✅ | MessageBox hiện | ☐ |
| 11 | Static analysis | advanced_x64.exe | PEStudio | — | — | Thấy imports/strings | ☐ |
| 12 | Dynamic analysis | advanced_x64.exe | ProcMon | — | — | Thấy registry/file events | ☐ |
| 13 | YARA rule | advanced_x64.exe | yara64 | — | — | Rule match | ☐ |

---

## 11. Ghi video demo

### Yêu cầu
- Thời lượng: **≤ 4 phút**
- Ghi màn hình (OBS Studio, ShareX, hoặc Xbox Game Bar)
- Nói giải thích hoặc thêm text overlay

### Kịch bản đề xuất (3:30)

| Thời gian | Nội dung | Ghi chú |
|-----------|----------|---------|
| 0:00–0:15 | Giới thiệu nhóm G10, mục tiêu bài lab | Slide hoặc text |
| 0:15–0:30 | Giới thiệu cấu trúc source code | Mở VS Code, lướt qua files |
| 0:30–0:50 | Build từ source (`build.bat`) | Terminal, thấy 4 exe output |
| 0:50–1:20 | **Test 1**: Clean run → MessageBox hiện | Double-click, di chuột, popup hiện |
| 1:20–1:50 | **Test 2**: Anti-debug (x64dbg) | Mở x64dbg, load exe, F9, exit im lặng |
| 1:50–2:20 | **Test 3**: Anti-VM (trong VM) | Chạy trong VMware/VBox, exit im lặng |
| 2:20–2:40 | **Test 4**: Anti-sandbox (không di chuột) | Chạy, không di chuột, exit |
| 2:40–3:00 | Static analysis (PEStudio) | Import table, strings |
| 3:00–3:15 | Dynamic analysis (ProcMon) | Registry access events |
| 3:15–3:30 | YARA rule test | yara64 scan, match |

### Tips quay video
- Phóng to cửa sổ cho rõ chữ (font size lớn trong terminal)
- Highlight vùng quan trọng bằng zoom hoặc annotation
- Nếu test anti-sandbox (mouse): ghi rõ "Lưu ý: không di chuột" trên màn hình

---

## Troubleshooting

### MessageBox không hiện trên bare-metal?
- Kiểm tra `disk size > 60GB`, `RAM > 2GB`, `CPU > 2 cores` (bản advanced check hardware)
- Nếu máy có spec thấp, thử bản **basic** (không check hardware)

### Exit quá nhanh, không kịp thấy gì?
- Build bản **Debug** (`/D_DEBUG`) → log sẽ xuất ra OutputDebugString
- Dùng **DbgView** (Sysinternals) để xem log `[G10-AntiDynamic]`

### Build failed?
- Đảm bảo mở đúng **Native Tools Command Prompt** (x64 hoặc x86)
- Kiểm tra `cl.exe` có trong PATH: `where cl`
- Kiểm tra Visual Studio 2022 có workload **Desktop development with C++**

### YARA không match?
- Đảm bảo dùng `yara64.exe` cho file 64-bit
- Kiểm tra file YARA rule không bị lỗi cú pháp: `yara64.exe -w rules\nt230_g10.yar`
