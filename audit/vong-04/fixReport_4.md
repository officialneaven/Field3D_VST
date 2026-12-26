# Fix report vòng 4 — QC-RT-01…02

- **Nguồn:** `audit/vong-04/audit_4.md`
- **Chủ:** implementation — Codex
- **Build sau sửa:** PatchLab Release `8648864BADAD2D3E9B7A77D22987E8F7CC54034F0D47135151DEBAFE1A18FA9E`; Field3D Release `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.

| Finding | Sửa | Xác minh / còn lại |
|---|---|---|
| QC-RT-01 | Tính `tableName` và `CurTable` trước khi khóa; phần commit chỉ đổi reference/state đã chuẩn bị. WAV bytes được copy ngoài khóa và `swapWith()` trong giao dịch. | Build PatchLab Release thành công. QC vòng 5 cần xác nhận source/hash mới. |
| QC-RT-02 | Thêm `loadUserWavetableAsync()` trên worker queue dùng chung với reference jobs; file drop/file chooser gọi API async. Processor destructor chờ dọn job; table được tạo ngoài khóa rồi commit theo thứ tự state→audio. | Build PatchLab Release thành công. Chưa đo responsive UI hoặc observe Value listener trong FL Studio. |

## Còn lại

- Source/build closure phải được QC độc lập kiểm trên hash `8648864B…`.
- Còn host save/reopen, sidechain routing, import feedback/error state, MIDI/A-B similarity và Field3D processing.
- **Tại sao vẫn chưa ổn?** Sửa code và compile xong nhưng chưa có bản QC cuối trên hash mới và chưa thấy tương tác thật trong FL Studio.
