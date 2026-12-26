# Audit vòng 4 — state transaction và realtime import

- **Ngày:** 2026-11-15
- **Người audit:** QC agent độc lập, chỉ đọc
- **ref:** `audit/vong-03/audit_3.md`, `audit/vong-03/fixReport_3.md`, PatchLab pass 4–5 acceptance trong `IMPLEMENTATION_PLAN.md`, yêu cầu local về audit xuôi/ngược.
- **Phạm vi:** recheck các writer/reload oscillator, thời gian giữ audio lock, drag/drop và file chooser import wavetable. Không load DAW.
- **Vòng trước:** `../vong-03/audit_3.md` và `../vong-03/fixReport_3.md`.
- **Bản đã pin trong audit:** PatchLab `469DC8875AA1EB8A2DEF7EB4C7F428625262D268CA415404D5C4AF4C82369E36`; Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.

## Findings

| ID | Mô tả | ref yêu cầu | Thực tế | Mức độ | Bằng chứng |
|---|---|---|---|---|---|
| QC-RT-01 | `loadUserWavetable()` còn tính tên file và tạo cache entry trong lúc giữ khóa state/audio. | Audio transaction nên chỉ commit dữ liệu đã chuẩn bị, không cấp phát/làm việc phụ trong vùng audio lock. | `getFileNameWithoutExtension()` và tạo entry còn thực hiện trong vùng khóa. | Minor | Source scan độc lập, `PluginProcessor.cpp` quanh vùng commit wavetable. |
| QC-RT-02 | Import wavetable từ oscillator panel còn đồng bộ trên UI thread. | File I/O và tạo bảng phải ở worker để tránh treo UI/audio interaction. | Drop và chooser gọi processor load trực tiếp; chooser `launchAsync` chỉ async hộp thoại, không async parse WAV. | Major | Trace `Panels.h` callback → `PluginProcessor::loadUserWavetable()`. |

## Tư duy xuôi / ngược

- **Xuôi:** drag/chooser vào callback → WAV read → build table → publish. Giao dịch state/audio đã được nhóm lại nhưng callback vẫn giữ công việc nặng trên UI.
- **Ngược:** để gọi WAV drop “responsive” cần callback trả về sớm, parse/build ở worker và commit an toàn; chưa đủ ở bản đã pin.
- **Tại sao vẫn chưa ổn?** Lock transaction đúng hơn nhưng UI vẫn có thể đứng khi WAV lớn; một tên/cache string còn tính trong vùng critical section.

## Kết luận vòng

- **Kết quả:** FAIL
- **Findings mở:** 2
- **Chủ:** implementation — Codex. **Hẹn sửa:** vòng 5; deadline hiện tại 19:00 +07.
- **Host:** chưa kiểm; không được suy ra runtime pass từ source/hash.
