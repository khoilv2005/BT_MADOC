# Hướng Dẫn Tái Hiện Demo NT230 - Group 10

Tài liệu này tóm tắt cách tái hiện demo từ báo cáo `[NT230.Q21.ANTT]_BTLT_GROUP10.docx` và source hiện tại trong repo.

> Chỉ chạy trong môi trường lab isolated. Đây là chương trình demo học thuật về anti-dynamic analysis, không dùng ngoài mục đích nghiên cứu.

## 1. Tổng Quan

Repo gồm:

```text
BT/
├── source/                 # Source C++ Windows
├── bin/                    # File PE đã build
├── rules/                  # YARA và Sigma rule
├── TESTING_GUIDE.md        # Hướng dẫn test chi tiết
└── [NT230.Q21.ANTT]_BTLT_GROUP10.docx
```

Chương trình có 2 nhóm build:

| File | Mô tả |
|---|---|
| `basic_x64.exe`, `basic_x86.exe` | Anti-debug API, anti-VM artifact, anti-sandbox mouse |
| `advanced_x64.exe`, `advanced_x86.exe` | Thêm manual PEB, timing, disk/RAM/CPU, sleep acceleration |

Logic chung:

```text
Start
  -> Anti-debug checks
  -> Anti-VM checks
  -> Anti-sandbox checks
  -> Nếu detect: exit im lặng, không hiện MessageBox, không tạo marker
  -> Nếu clean: hiện MessageBox "G10 Group" và tạo C:\LabDemo\infected_marker.txt
```

## 2. Điều Kiện Chuẩn Bị

Cần có:

- Windows 10/11.
- Visual Studio 2022 có workload `Desktop development with C++`.
- x64dbg/x32dbg để test anti-debug.
- VMware hoặc VirtualBox để test anti-VM.
- ProcMon/Process Explorer để test dynamic analysis.
- PEStudio hoặc Detect It Easy để xem static analysis.
- YARA portable nếu cần test rule.

Lưu ý khi test clean trên máy thật:

- Tắt x64dbg, WinDbg, IDA, Visual Studio debugger.
- Tắt VMware Workstation/VirtualBox UI nếu đang mở, vì process VM tool/UI có thể làm anti-VM trigger.
- Đảm bảo máy có disk `>= 60GB`, RAM `> 2GB`, CPU `> 2 cores` nếu test bản advanced.
- Khi chạy, di chuyển chuột ít nhất `3` lần trong `10` giây đầu để vượt anti-sandbox mouse check.

## 3. Biên Dịch Lại File PE

Mở PowerShell hoặc Developer Command Prompt:

```powershell
cd "D:\UIT\Cơ chế\BT\source"
.\build.bat
```

Kết quả mong đợi:

```text
[1/4] Building advanced_x64.exe... OK
[2/4] Building basic_x64.exe... OK
[3/4] Building advanced_x86.exe... OK
[4/4] Building basic_x86.exe... OK
```

Kiểm tra output:

```powershell
cd "D:\UIT\Cơ chế\BT"
Get-ChildItem .\bin\*.exe | Select-Object Name,Length,LastWriteTime
```

Phải có:

```text
advanced_x64.exe
advanced_x86.exe
basic_x64.exe
basic_x86.exe
```

## 4. Demo 1 - Chạy Trong Môi Trường Sạch, Payload Được Thực Thi

Mục tiêu: chứng minh khi không detect môi trường phân tích, payload được chạy.

Bước làm:

1. Chạy trên máy thật hoặc môi trường không có VM/debugger artifact.
2. Đóng debugger và VM UI đang chạy.
3. Chạy file:

```powershell
cd "D:\UIT\Cơ chế\BT\bin"
.\advanced_x64.exe
```

4. Trong `10` giây đầu, di chuyển chuột ít nhất `3` lần.
5. Chờ thêm khoảng `2` giây do advanced có sleep acceleration check.

Kết quả mong đợi:

- Hiện MessageBox tiêu đề `G10 Group - Payload`.
- Nội dung có `G10 Group`, `Payload executed successfully`.
- File marker được tạo:

```powershell
Get-Content "C:\LabDemo\infected_marker.txt"
```

Nội dung mong đợi:

```text
Simulated infection by G10 Group
NT230 - Anti-Dynamic Analysis Lab Demo
This file was created as part of a lab exercise.
```

Ảnh cần chụp:

- MessageBox payload.
- Nội dung `C:\LabDemo\infected_marker.txt`.

## 5. Demo 2 - Anti-Debugging Bằng x64dbg

Mục tiêu: chương trình detect debugger và exit im lặng.

Bước làm:

1. Mở `x64dbg`.
2. `File -> Open`.
3. Chọn:

```text
D:\UIT\Cơ chế\BT\bin\advanced_x64.exe
```

4. Bấm `F9` để Run.

Kết quả mong đợi:

- Process kết thúc nhanh.
- Không hiện MessageBox payload.
- Không tạo/cập nhật marker payload.
- x64dbg log hiện process terminated.

Giải thích trong báo cáo:

- API method: `IsDebuggerPresent()`, `CheckRemoteDebuggerPresent()`.
- Manual method: đọc PEB `BeingDebugged` bằng `GS:[0x60]` trên x64 hoặc `FS:[0x30]` trên x86.
- Advanced có thêm timing check.

Ảnh cần chụp:

- x64dbg đang load `advanced_x64.exe`.
- Sau khi `F9`, process terminated, không có popup.

## 6. Demo 3 - Anti-VM

Mục tiêu: chương trình detect VMware/VirtualBox guest artifact và exit im lặng.

Môi trường để demo:

- VMware/VirtualBox guest Windows có VMware Tools hoặc VirtualBox Guest Additions.
- Copy folder `bin/` vào VM, hoặc copy riêng `advanced_x64.exe`.

Bước làm trong VM:

1. Chạy:

```powershell
.\advanced_x64.exe
```

2. Di chuyển chuột ít nhất `3` lần trong `10` giây đầu để tránh nhầm với sandbox mouse check.

Kết quả mong đợi:

- Không hiện MessageBox payload.
- Process exit im lặng.
- Không tạo `C:\LabDemo\infected_marker.txt`.

Lệnh kiểm tra artifact VM thủ công:

```powershell
reg query "HKLM\SOFTWARE\VMware, Inc.\VMware Tools"
reg query "HKLM\SOFTWARE\Oracle\VirtualBox Guest Additions"
tasklist | findstr /i "vmtoolsd VBoxService VBoxTray qemu-ga"
getmac /v | findstr /i "00-0C-29 00-50-56 00-05-69 08-00-27 00-1C-42 52-54-00"
```

Giải thích trong báo cáo:

- Artifact-based: registry, process, service, MAC OUI.
- Hardware/behavior-based: disk `< 60GB`, RAM `<= 2GB`, CPU `<= 2 cores`.

Ảnh cần chụp:

- Artifact command output.
- Chạy `advanced_x64.exe` trong VM không có popup.

## 7. Demo 4 - Anti-Sandbox Bằng Mouse Movement

Mục tiêu: chứng minh nếu không có tương tác người dùng thì process exit im lặng.

Trường hợp A - Giả lập sandbox tự động:

1. Chạy trên môi trường clean, không có debugger/VM artifact.
2. Chạy:

```powershell
cd "D:\UIT\Cơ chế\BT\bin"
.\advanced_x64.exe
```

3. Không di chuyển chuột trong `10` giây đầu.

Kết quả mong đợi:

- Process exit im lặng.
- Không hiện MessageBox.
- Không tạo marker payload.

Trường hợp B - Người dùng thật:

1. Chạy lại `advanced_x64.exe`.
2. Di chuyển chuột ít nhất `3` lần trong `10` giây đầu.
3. Chờ sleep check kết thúc.

Kết quả mong đợi:

- MessageBox payload hiện nếu không có check khác bị trigger.
- Marker file được tạo.

Giải thích trong báo cáo:

- Code đọc tọa độ chuột bằng `GetCursorPos`.
- Mỗi `500ms` lấy mẫu một lần.
- Nếu có đủ `3` lần thay đổi tọa độ trong `10s`, coi là user thật.
- Nếu hết `10s` chưa đủ, coi là sandbox.

## 8. Demo 5 - Sleep Acceleration Check

Mục tiêu: demo nhanh advanced sleep check bằng tham số test có sẵn.

Bước làm:

```powershell
cd "D:\UIT\Cơ chế\BT\bin"
.\advanced_x64.exe test-sleep
```

Trong `10` giây đầu, vẫn di chuyển chuột ít nhất `3` lần. Sau đó `test-sleep` sẽ bật cờ giả lập sleep skipping.

Kết quả mong đợi:

- Process exit im lặng.
- Không hiện MessageBox payload.

Giải thích:

- Nếu không có `test-sleep`, code gọi `Sleep(2000)` và đo bằng `GetTickCount64`.
- Nếu thời gian thực tế `< 1500ms`, coi là sandbox có sleep skipping.

## 9. Phân Tích Tĩnh

Mục tiêu: lấy bằng chứng static cho báo cáo.

Dùng PEStudio hoặc Detect It Easy mở:

```text
D:\UIT\Cơ chế\BT\bin\advanced_x64.exe
```

Cần chụp:

- Architecture: x64.
- Subsystem: Windows GUI.
- Compiler/linker: Microsoft Visual C++.
- Import/IAT có các API:
  - `CheckRemoteDebuggerPresent`
  - `GetAdaptersInfo`
  - `GlobalMemoryStatusEx`
  - `CreateToolhelp32Snapshot`
  - `Process32FirstW`
  - `Process32NextW`
  - `GetCursorPos`
  - `Sleep`
  - `MessageBoxW`
- Strings có:
  - `G10 Group`
  - `VMware`
  - `VirtualBox`
  - `VBoxService`
  - `vmtoolsd`
  - `sandbox`
  - `LabDemo`

Lệnh strings nếu có Sysinternals strings:

```powershell
strings .\bin\advanced_x64.exe | findstr /i "G10 VMware VirtualBox VBox vmtoolsd sandbox LabDemo"
```

## 10. Phân Tích Động Bằng ProcMon

Mục tiêu: chứng minh process có registry/file/process behavior như báo cáo.

Bước làm:

1. Mở ProcMon.
2. Đặt filter:

```text
Process Name is advanced_x64.exe then Include
```

3. Chạy `advanced_x64.exe`.
4. Quan sát event.

Môi trường VM:

- Kỳ vọng thấy `RegOpenKey` vào:

```text
HKLM\SOFTWARE\VMware, Inc.\VMware Tools
HKLM\SOFTWARE\Oracle\VirtualBox Guest Additions
```

- Sau đó thấy `Process Exit`.
- Không thấy tạo marker payload.

Môi trường clean:

- Sau khi vượt check, thấy file event tạo:

```text
C:\LabDemo\infected_marker.txt
```

Ảnh cần chụp:

- ProcMon filter.
- Registry access event.
- File create event khi clean.
- Process exit event khi detect.

## 11. Kiểm Tra YARA Rule

Nếu có `yara64.exe`, chạy từ root repo:

```powershell
cd "D:\UIT\Cơ chế\BT"
yara64.exe .\rules\nt230_g10.yar .\bin\advanced_x64.exe
yara64.exe .\rules\nt230_g10.yar .\bin\basic_x64.exe
yara64.exe .\rules\nt230_g10.yar "C:\LabDemo\infected_marker.txt"
```

Kết quả mong đợi:

```text
NT230_AntiDynamic_Demo_G10 .\bin\advanced_x64.exe
NT230_AntiDynamic_Demo_G10 .\bin\basic_x64.exe
NT230_AntiDynamic_SimulatedInfection_G10 C:\LabDemo\infected_marker.txt
```

Sigma rule nằm tại:

```text
rules\nt230_g10_sigma.yml
```

Dùng rule này để trình bày detection engineering trong báo cáo, gồm:

- Process creation của sample.
- Registry access vào VM artifact.
- File event tạo marker mô phỏng.

## 12. Danh Sách Việc Cần Quay Trong Video Demo

Thứ tự để quay video ngắn:

1. Giới thiệu repo, `source/`, `bin/`, `rules/`.
2. Chạy `source\build.bat`, cho thấy 4 file PE.
3. Chạy môi trường sạch: chạy `advanced_x64.exe`, di chuột, MessageBox hiện.
4. Mở `C:\LabDemo\infected_marker.txt`.
5. Anti-debug: mở `advanced_x64.exe` bằng x64dbg, bấm `F9`, process exit im lặng.
6. Anti-VM: chạy trong VMware/VirtualBox, di chuột, không popup.
7. Anti-sandbox: chạy trên clean host, không di chuột `10s`, process exit im lặng.
8. Static analysis: PEStudio imports/strings.
9. Dynamic analysis: ProcMon registry/file/process exit.
10. YARA scan: rule match PE và marker.

## 13. Bảng Kết Quả Mong Đợi

| Trường hợp | File | Môi trường | Hành động | Kết quả |
|---|---|---|---|---|
| Clean | `advanced_x64.exe` | Máy clean | Di chuột >= 3 lần trong 10s | MessageBox + marker |
| Anti-debug | `advanced_x64.exe` | x64dbg | Load và F9 | Exit im lặng |
| Anti-VM | `advanced_x64.exe` | VMware/VirtualBox guest | Di chuột >= 3 lần trong 10s | Exit im lặng |
| Anti-sandbox | `advanced_x64.exe` | Máy clean | Không di chuột 10s | Exit im lặng |
| Sleep test | `advanced_x64.exe test-sleep` | Máy clean | Di chuột >= 3 lần trong 10s | Exit im lặng |
| YARA PE | `advanced_x64.exe` | Host có YARA | Scan rule | Match `NT230_AntiDynamic_Demo_G10` |
| YARA marker | `infected_marker.txt` | Sau clean run | Scan rule | Match `NT230_AntiDynamic_SimulatedInfection_G10` |

## 14. Lỗi Thường Gặp

| Lỗi | Nguyên nhân | Cách xử lý |
|---|---|---|
| Chạy môi trường sạch không hiện popup | Debugger/VM process đang chạy, hoặc không di chuột đủ | Đóng debugger/VM UI, di chuột >= 3 lần trong 10s |
| Advanced exit trên máy thật | Disk/RAM/CPU dưới ngưỡng, hoặc VMware/VirtualBox artifact còn tồn tại | Test bằng `basic_x64.exe`, hoặc tắt artifact/process VM |
| VM test bị nhầm sandbox | Không di chuột trong 10s đầu | Trong VM, di chuột để chỉ còn anti-VM trigger |
| Biên dịch lỗi `cl` not found | Chưa cài VS C++ hoặc PATH sai | Chạy bằng `source\build.bat` hoặc Developer Command Prompt |
| YARA không match marker | Marker chưa được tạo | Chạy clean run thành công trước |
