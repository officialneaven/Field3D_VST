# Audit vòng 5 — oscillator WAV import queue

- **Ngày:** 2026-11-15
- **Người audit:** QC agent độc lập, chỉ đọc
- **ref:** `audit/vong-04/audit_4.md`, `audit/vong-04/fixReport_4.md`; pass 2/4/5 requirements; local round-audit and realtime import rules.
- **Phạm vi:** full-file WAV read, table generation, request ordering, cancellation, shutdown and user-visible errors for oscillator wavetable import. Không mở DAW.
- **Vòng trước:** `../vong-04/audit_4.md` và `../vong-04/fixReport_4.md`.
- **Bản audit:** PatchLab `8648864BADAD2D3E9B7A77D22987E8F7CC54034F0D47135151DEBAFE1A18FA9E`; Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.

## Findings

| ID | Mô tả | ref yêu cầu | Thực tế | Mức độ | Bằng chứng |
|---|---|---|---|---|---|
| QC-RT-03 | `gin::getWavetableSize(file)` đọc toàn bộ WAV trên UI thread trước worker. | Drag/drop/chooser callback phải trả sớm, đọc/parse ở nền. | Toàn file được nạp trước rồi worker đọc lại. | Major | Trace `Panels.h` → `gin_riffparser.h` → worker; source review. |
| QC-RT-04 | Import queue có thể ghi đè lựa chọn mới hơn. | Kết quả async cũ không được thay lựa chọn người dùng mới. | Không có request token/check trước khi commit. | Major | So sánh enqueue/commit trong `PluginProcessor.cpp`. |
| QC-RT-05 | Đóng plugin chờ vô hạn job không có hủy trong file read. | Job nền phải có lifecycle/cancel bounded khi processor teardown. | Destructor chờ `removeAllJobs(true,-1)`; lambda không kiểm interruption. | Major | `PluginProcessor.cpp` destructor/worker. |
| QC-RT-06 | Lỗi file parse/load bị nuốt. | Lỗi import phải được hiện cho user. | Async wrapper bỏ kết quả bool; không có status/error callback. | Minor | `loadUserWavetableAsync()` trước sửa. |

## Tư duy xuôi / ngược

- **Xuôi:** panel cần metadata size → đọc file → chuyển sang thread → build table → commit. Bước metadata vẫn chạy đồng bộ, vì vậy worker chưa bao trùm toàn flow.
- **Ngược:** để import hoàn tất an toàn, cần báo lỗi, hủy request cũ, và khi đóng plugin job phải dừng/hoàn tất hữu hạn. Các điều kiện này chưa thỏa ở hash đã pin.
- **Tại sao vẫn chưa ổn?** Chỉ chuyển table build sang worker chưa đủ: metadata scan vẫn chặn UI, import cũ có thể thắng race, teardown chờ mãi, và fail không hiển thị.

## Kết luận vòng

- **Kết quả:** FAIL
- **Findings mở:** 4
- **Chủ:** implementation — Codex. **Hẹn sửa:** vòng 6; deadline 19:00 +07.
- **Host:** chưa kiểm; chỉ kết luận source/build.
