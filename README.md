# NT230.Q21.ANTT - Group 10

## Thông Tin Nhóm

**Tên nhóm:** Group 10  
**Môn học:** Cơ chế hoạt động của mã độc  
**Mã môn học:** NT230.Q21.ANTT  
**Học kì:** II - Năm học 2025-2026  
**Đề tài:** Kỹ thuật chống phân tích động của mã độc

## Danh Sách Thành Viên

| STT | Họ và tên | MSSV | Email |
|---:|---|---|---|
| 1 | Nguyễn Nhất Dương | 23520353 | 23520353@gm.uit.edu.vn |
| 2 | Lê Văn Khôi | 23520770 | 23520770@gm.uit.edu.vn |
| 3 | Đặng Minh Quân | 23521251 | 23521251@gm.uit.edu.vn |
| 4 | Nguyễn Đức Trung | 23521678 | 23521678@gm.uit.edu.vn |

## Giới Thiệu

Repo này là bài tập học phần lý thuyết môn NT230, triển khai demo các kỹ thuật chống phân tích động:

- Anti-debugging: `IsDebuggerPresent`, `CheckRemoteDebuggerPresent`, manual PEB check, timing check.
- Anti-VM: registry, process, MAC OUI, disk size, RAM, CPU cores.
- Anti-sandbox: mouse movement check, sleep acceleration check.
- Payload an toàn: hiện MessageBox `G10 Group` và tạo marker mô phỏng `C:\LabDemo\infected_marker.txt`.

Nếu chương trình phát hiện môi trường phân tích, process sẽ exit im lặng và không chạy payload. Nếu môi trường sạch, payload demo sẽ được thực thi.

> Chỉ chạy trong môi trường lab isolated. Đây là demo học thuật, không dùng ngoài mục đích nghiên cứu.

## Cấu Trúc Thư Mục

```text
.
├── source/                         # Source C++ Windows
│   ├── main.cpp                     # Entry point và luồng xử lý chính
│   ├── payload.cpp/.h               # MessageBox và simulated infection marker
│   ├── anti_debug.cpp/.h            # Anti-debugging checks
│   ├── anti_vm.cpp/.h               # Anti-VM checks
│   ├── anti_sandbox.cpp/.h          # Anti-sandbox checks
│   ├── utils.cpp/.h                 # Debug logging và helper
│   ├── build.bat                    # Build script MSVC
│   └── CMakeLists.txt               # Build bằng CMake
├── bin/                             # File PE và object đã build
├── rules/                           # YARA và Sigma rules
├── TESTING_GUIDE.md                 # Hướng dẫn test chi tiết
├── DEMO_REPRODUCTION_GUIDE.md       # Hướng dẫn tái hiện demo
├── Đề bài.md                        # Đề bài gốc
└── [NT230.Q21.ANTT]_BTLT_GROUP10.docx
```

## Biên Dịch

Yêu cầu:

- Windows 10/11.
- Visual Studio 2022 có workload `Desktop development with C++`.

Chạy:

```powershell
cd "D:\UIT\Cơ chế\BT\source"
.\build.bat
```

Kết quả mong đợi trong `bin/`:

```text
advanced_x64.exe
advanced_x86.exe
basic_x64.exe
basic_x86.exe
```

## Chạy Thử Nhanh

Chạy trong môi trường sạch:

```powershell
cd "D:\UIT\Cơ chế\BT\bin"
.\advanced_x64.exe
```

Trong `10` giây đầu, di chuyển chuột ít nhất `3` lần để vượt anti-sandbox mouse check. Nếu không có debugger/VM/sandbox trigger, MessageBox `G10 Group - Payload` sẽ hiện và marker được tạo tại:

```text
C:\LabDemo\infected_marker.txt
```

Kiểm tra anti-debug:

```text
Mở advanced_x64.exe bằng x64dbg -> bấm F9 -> process exit im lặng
```

Kiểm tra anti-VM:

```text
Chạy advanced_x64.exe trong VMware/VirtualBox guest có guest tools -> process exit im lặng
```

Kiểm tra anti-sandbox:

```text
Chạy advanced_x64.exe và không di chuyển chuột trong 10 giây đầu -> process exit im lặng
```

## Quy Tắc Phát Hiện

YARA:

```powershell
yara64.exe .\rules\nt230_g10.yar .\bin\advanced_x64.exe
yara64.exe .\rules\nt230_g10.yar "C:\LabDemo\infected_marker.txt"
```

Sigma:

```text
rules\nt230_g10_sigma.yml
```

## Tài Liệu Hướng Dẫn

- `DEMO_REPRODUCTION_GUIDE.md`: các bước tái hiện demo đầy đủ.
- `TESTING_GUIDE.md`: test case, screenshot cần chụp, troubleshoot.
- `source/README.md`: mô tả source code và build trong thư mục source.
