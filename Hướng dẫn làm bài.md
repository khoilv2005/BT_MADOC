Dưới đây là hướng dẫn làm lab theo hướng **an toàn, học thuật, không dùng ngoài lab cô lập**. File yêu cầu bạn làm bài về **anti-dynamic analysis**: anti-debugging, anti-VM, anti-sandbox; payload khi môi trường “sạch” là MessageBox chứa mã nhóm hoặc payload mô phỏng; khi phát hiện môi trường phân tích thì im lặng thoát hoặc chạy hành vi benign. 

## 1. Mục tiêu cần đạt

Bài này nên làm theo dạng **toy malware/benign PE demo**, không triển khai hành vi phá hoại thật.

Bạn cần có:

| Hạng mục          | Cần làm                                                             |
| ----------------- | ------------------------------------------------------------------- |
| Payload clean     | Hiển thị MessageBox chứa mã nhóm, ví dụ `G05 Group`                 |
| Anti-debugging    | 2 phương thức: 1 dùng Windows API, 1 low-level/manual               |
| Anti-VM           | 2 phương thức: 1 artifact-based, 1 behavior/timing/hardware-based   |
| Sandbox detection | Tìm hiểu 3 kỹ thuật, chọn 1 kỹ thuật để demo                        |
| Logic hành vi     | Clean → chạy payload; Detect → không hiện popup, exit im lặng       |
| Báo cáo           | 10–20 trang, có screenshot, phân tích static/dynamic, YARA/Sigma    |
| Nộp               | ZIP gồm report, source, PE x86/x64 basic + advanced, video ≤ 4 phút |

---

## 2. Kiến trúc chương trình nên làm

Chia code thành các module rõ ràng:

```text
main.cpp
├── payload.cpp / payload.h
├── anti_debug.cpp / anti_debug.h
├── anti_vm.cpp / anti_vm.h
├── anti_sandbox.cpp / anti_sandbox.h
└── utils.cpp / utils.h
```

Luồng xử lý:

```text
Start
  ↓
Check anti-debug
  ↓
Check anti-VM
  ↓
Check anti-sandbox
  ↓
Nếu phát hiện môi trường phân tích:
    Exit im lặng hoặc in log nội bộ nếu build DEBUG
Ngược lại:
    Hiển thị MessageBox mã nhóm
```

Nên có 2 bản:

| Bản      | Nội dung                                                            |
| -------- | ------------------------------------------------------------------- |
| Basic    | Payload + anti-debug API + anti-VM artifact                         |
| Advanced | Thêm low-level/manual check + timing/user-interaction sandbox check |

---

## 3. Phần 2.1 — Payload khi môi trường sạch

Payload đơn giản nhất là **MessageBox**:

```text
Nếu không phát hiện debugger / VM / sandbox:
    MessageBox: "Gxx Group"
```

Trong báo cáo, chụp screenshot trường hợp:

1. Chạy bình thường trên máy lab.
2. Popup hiện đúng mã nhóm.
3. Không crash.
4. Có cả bản x86 và x64 nếu yêu cầu compile đủ.

Không nên làm payload lây nhiễm thật. Nếu cần “lây nhiễm mô phỏng”, chỉ nên mô phỏng bằng hành vi vô hại như tạo file text trong thư mục lab, ví dụ:

```text
C:\LabDemo\infected_marker.txt
```

và ghi nội dung:

```text
Simulated infection by Gxx Group
```

---

## 4. Phần 2.2 — Anti-debugging

Yêu cầu: **2 phương thức khác nhau**.

Bạn có thể chọn:

### Method 1 — Windows API-based

Ví dụ mô tả trong báo cáo:

| API                            | Ý tưởng                                            |
| ------------------------------ | -------------------------------------------------- |
| `IsDebuggerPresent()`          | Kiểm tra process hiện tại có debugger attach không |
| `CheckRemoteDebuggerPresent()` | Kiểm tra debugger trên process handle              |
| `NtQueryInformationProcess()`  | Truy vấn thông tin debug port/debug flags          |

Trong báo cáo, không chỉ ghi tên API. Cần giải thích:

```text
Chương trình gọi API kiểm tra trạng thái debug.
Nếu API trả về trạng thái có debugger, biến isDebugged = true.
Khi isDebugged = true, chương trình không chạy payload.
```

### Method 2 — Low-level/manual

Có thể chọn một trong các hướng:

| Kỹ thuật                      | Ý tưởng                                                            |
| ----------------------------- | ------------------------------------------------------------------ |
| Manual PEB check              | Kiểm tra flag `BeingDebugged` trong PEB                            |
| Timing-based                  | Đo thời gian trước/sau một đoạn lệnh; debugger làm chậm bất thường |
| Exception-based               | Dựa vào cách debugger xử lý exception                              |
| Hardware breakpoint detection | Kiểm tra debug register / breakpoint phần cứng                     |

Dễ viết báo cáo nhất: **Manual PEB check** hoặc **timing-based**.

Trong báo cáo nên có bảng:

| Test case                    | x64dbg mở? | Kết quả               |
| ---------------------------- | ---------: | --------------------- |
| Run bình thường              |      Không | Popup hiện            |
| Run dưới x64dbg              |         Có | Không popup, exit     |
| Attach debugger sau khi chạy |         Có | Không popup hoặc exit |

---

## 5. Phần 2.2 — Anti-VM

Yêu cầu: **2 phương thức khác nhau**.

### Method 1 — Artifact-based

Chọn một trong các nhóm artifact:

| Nhóm            | Ví dụ kiểm tra                           |
| --------------- | ---------------------------------------- |
| Registry        | Key liên quan VMware/VirtualBox/Hyper-V  |
| File path       | Driver/tool đặc trưng của VM             |
| Process/service | VMware Tools, VirtualBox Guest Additions |
| MAC address     | Prefix OUI của VMware/VirtualBox         |
| CPUID           | Vendor string/hypervisor bit             |

Trong báo cáo, viết theo logic:

```text
Nếu tìm thấy registry key / process / file đặc trưng của VM:
    isVM = true
```

### Method 2 — Behavior/timing/hardware-based

Các hướng dễ demo:

| Kỹ thuật             | Ý tưởng                                         |
| -------------------- | ----------------------------------------------- |
| Disk size            | Sandbox/VM thường có dung lượng đĩa nhỏ         |
| RAM/CPU count        | Máy phân tích thường ít RAM/ít core             |
| Timing check         | Một số instruction hoặc sleep timing bất thường |
| Hardware fingerprint | Thiếu thông tin phần cứng thực tế               |

Khuyến nghị chọn **disk size + RAM/core check** vì dễ giải thích và dễ chụp screenshot.

Bảng test nên có:

| Môi trường                       | VM artifact | Hardware check | Payload         |
| -------------------------------- | ----------: | -------------: | --------------- |
| FLARE VM                         |          Có |      Có thể có | Không hiện      |
| Bare-metal hoặc máy sạch giả lập |       Không |          Không | Hiện MessageBox |

---

## 6. Phần 2.4 — Sandbox detection

Yêu cầu: **tìm hiểu ít nhất 3 kỹ thuật**, chọn **1 kỹ thuật để triển khai**.

Ba kỹ thuật nên đưa vào báo cáo:

| Kỹ thuật                      | Ý tưởng                                                | Ưu điểm                      | Nhược điểm                                    |
| ----------------------------- | ------------------------------------------------------ | ---------------------------- | --------------------------------------------- |
| User interaction check        | Kiểm tra chuột/phím/cửa sổ active                      | Dễ phát hiện sandbox tự động | Có thể false positive nếu user không thao tác |
| Sleep/time acceleration check | So sánh thời gian sleep thực tế với thời gian mong đợi | Bắt được sandbox skip sleep  | Sandbox hiện đại có thể mô phỏng đúng         |
| Sandbox artifact check        | Tìm process/file/registry/tool đặc trưng               | Dễ triển khai, dễ demo       | Dễ bị sandbox ẩn artifact                     |
| Network/environment check     | Kiểm tra hostname, username, domain, IP                | Có thêm tín hiệu ngữ cảnh    | Dễ gây nhầm nếu môi trường lab đặc biệt       |

Kỹ thuật dễ làm và dễ trình bày nhất: **user interaction check**.

Logic mô tả:

```text
Ghi nhận vị trí chuột ban đầu.
Đợi một khoảng thời gian ngắn.
Ghi nhận vị trí chuột sau đó.
Nếu không có di chuyển chuột / không có input / thời gian chạy quá ngắn:
    nghi ngờ sandbox
```

Trong video demo, bạn có thể test:

1. Không di chuyển chuột → chương trình không chạy payload.
2. Di chuyển chuột trước/sau khi chạy → chương trình cho phép payload.

---

## 7. Logic tổng hợp nên dùng

Nên gom tất cả detection về một hàm tổng:

```text
isAnalysisEnvironment =
    isDebuggerDetected()
    OR isVMDected()
    OR isSandboxDetected()
```

Sau đó:

```text
if isAnalysisEnvironment:
    exit silently
else:
    runPayload()
```

Trong báo cáo, vẽ sơ đồ:

```text
[Start]
   ↓
[Anti-debug checks]
   ↓
[Anti-VM checks]
   ↓
[Anti-sandbox checks]
   ↓
Detected? ── Yes ──> [Silent exit]
   │
   No
   ↓
[MessageBox payload]
```

---

## 8. Screenshot cần chụp

Nên chuẩn bị tối thiểu các ảnh sau:

| Ảnh | Nội dung                                        |
| --- | ----------------------------------------------- |
| 1   | Build source thành x86/x64                      |
| 2   | Chạy clean → MessageBox hiện mã nhóm            |
| 3   | Chạy dưới x64dbg → không hiện MessageBox        |
| 4   | VM artifact/process/registry được phát hiện     |
| 5   | Sandbox/user-interaction test                   |
| 6   | Static analysis: PE imports/IAT/strings         |
| 7   | Dynamic analysis: ProcMon hoặc Process Explorer |
| 8   | YARA/Sigma rule test match                      |

---

## 9. Phân tích static/dynamic nên viết gì

### Static analysis

Dùng PEStudio, Detect It Easy, strings, IDA/Ghidra.

Nội dung cần có:

```text
- Thông tin PE: architecture, compiler, subsystem.
- Import table: user32.dll, kernel32.dll, ntdll.dll nếu có.
- Strings đáng chú ý: mã nhóm, tên artifact VM/sandbox nếu có.
- Control flow tổng quát: check environment trước, payload sau.
```

### Dynamic analysis

Dùng ProcMon, Process Explorer, x64dbg.

Nội dung cần có:

```text
- Khi clean: process chạy và gọi payload.
- Khi debugger attach: process exit sớm.
- Khi trong VM: process không chạy payload.
- Khi sandbox condition đúng: process không chạy payload.
```

---

## 10. YARA rule mẫu cho báo cáo

Bạn có thể viết rule ở mức phát hiện **demo anti-analysis** của nhóm, không cần quá phức tạp:

```yara
rule NT230_AntiDynamic_Demo_Gxx
{
    meta:
        description = "Detects NT230 anti-dynamic analysis demo sample"
        author = "Gxx Group"
        course = "NT230"

    strings:
        $group = "Gxx Group" ascii wide
        $api1 = "IsDebuggerPresent" ascii
        $api2 = "CheckRemoteDebuggerPresent" ascii
        $vm1 = "VirtualBox" ascii wide
        $vm2 = "VMware" ascii wide
        $sandbox1 = "sandbox" ascii wide

    condition:
        uint16(0) == 0x5A4D and
        $group and
        any of ($api*) and
        any of ($vm*, $sandbox1)
}
```

Nhớ đổi `Gxx Group` thành mã nhóm thật.

---

## 11. Sigma rule mẫu cho báo cáo

Nếu nhóm có hành vi kiểm tra registry/process VM, có thể đề xuất Sigma rule dạng detection engineering:

```yaml
title: Suspicious Anti-Analysis Environment Check
id: nt230-anti-analysis-demo-gxx
status: experimental
description: Detects suspicious process behavior related to anti-debugging or VM/sandbox artifact checking
author: Gxx Group
logsource:
  product: windows
  category: process_creation
detection:
  selection:
    Image|endswith:
      - '\sample_basic.exe'
      - '\sample_advanced.exe'
  keywords:
    CommandLine|contains:
      - 'VirtualBox'
      - 'VMware'
      - 'sandbox'
      - 'debug'
  condition: selection or keywords
falsepositives:
  - Security research tools
  - Malware analysis lab exercises
level: low
```

Nếu dùng Sysmon/ProcMon để phát hiện registry access, có thể thêm rule riêng cho registry artifact access.

---

## 12. Cấu trúc báo cáo 10–20 trang

Gợi ý bố cục:

```text
1. Trang bìa
2. Thông tin nhóm
3. Mục tiêu bài lab
4. Môi trường thực hiện
   - OS
   - Compiler
   - Tools: Visual Studio, x64dbg, ProcMon, PEStudio, DIE
5. Thiết kế tổng thể chương trình
6. Payload khi môi trường sạch
7. Anti-debugging
   - Method 1: API-based
   - Method 2: manual/low-level
8. Anti-VM
   - Method 1: artifact-based
   - Method 2: behavior/hardware-based
9. Sandbox detection
   - 3 kỹ thuật đã nghiên cứu
   - Kỹ thuật đã triển khai
   - Ưu/nhược điểm
10. Test case và screenshot
11. Static analysis
12. Dynamic analysis
13. YARA/Sigma rule
14. Kết luận và bài học rút ra
15. Phụ lục: hướng dẫn build/run
```

---

## 13. Checklist nộp bài

Trước khi nén ZIP, kiểm tra:

```text
NT230_Gxx_AntiDynamic.zip
├── report/
│   └── NT230_Gxx_Report.pdf
├── source/
│   ├── main.cpp
│   ├── anti_debug.cpp
│   ├── anti_vm.cpp
│   ├── anti_sandbox.cpp
│   └── README.md
├── bin/
│   ├── basic_x86.exe
│   ├── basic_x64.exe
│   ├── advanced_x86.exe
│   └── advanced_x64.exe
├── rules/
│   ├── nt230_gxx.yar
│   └── nt230_gxx_sigma.yml
└── demo/
    └── video_link.txt
```

README nên ghi:

```text
- Cách build
- Cách chạy
- Môi trường test
- Các test case
- Lưu ý chỉ chạy trong lab isolated
```

---

## 14. Chiến lược đạt điểm cao

Ưu tiên làm đúng rubric:

| Mục               | Cách tối ưu điểm                                                 |
| ----------------- | ---------------------------------------------------------------- |
| Payload 10đ       | MessageBox hiện đúng mã nhóm trong môi trường clean              |
| Debugger + VM 30đ | Đủ 2 debugger + 2 VM, có ít nhất 1 low-level/manual              |
| Logic 20đ         | Detect là im lặng hoàn toàn, clean là chạy payload               |
| Sandbox 15đ       | Nghiên cứu 3 kỹ thuật, implement 1 kỹ thuật có test              |
| Report 15đ        | Có screenshot, code snippet, static/dynamic analysis, YARA/Sigma |
| Tổng thể 10đ      | Code gọn, comment rõ, video demo dễ hiểu                         |

Điểm bonus chỉ nên làm nếu phần chính đã chắc. Không nên cố reflective loading/environmental keying nếu chưa hoàn thiện phần cơ bản.
