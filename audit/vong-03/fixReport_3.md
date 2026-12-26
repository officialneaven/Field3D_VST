# Fix report vòng 3 — QC-P5-01…07

- **Nguồn:** `audit/vong-03/audit_3.md`
- **Chủ:** implementation — Codex
- **Builds sau sửa:** PatchLab `704B74FEAA2E1293A99BC1D6E73E50BBC09AACBFA9ABCB4EA9870F127EE4A234`; final PatchLab after table-cache invalidation and off-lock byte copies `469DC8875AA1EB8A2DEF7EB4C7F428625262D268CA415404D5C4AF4C82369E36`; Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.

| Finding | Nguyên nhân | Sửa | Xác minh / còn lại |
|---|---|---|---|
| QC-P5-01 | Giá trị mặc định trông như một cycle hợp lệ. | Thêm `foundCyclePair`; chỉ công bố cycle nếu đã tìm cặp crossing trong sai số chu kỳ, nếu không PatchLab giữ wavetable hiện tại và nêu rõ. | PatchLab Release build; QC nguồn recheck ở vòng 4. Chưa có nghe A/B. |
| QC-P5-02 | Menu oscillator bỏ qua API có khóa và các nhánh thay state dùng nhiều giao dịch. | Thêm `selectWavetable`; gộp đổi name/reset bytes/cache vào một khóa; nạp user table vào biến tạm, sau đó commit DSP và state dưới thứ tự khóa state→audio. Chuẩn bị serialized bytes ngoài khóa rồi swap trong giao dịch; `stateUpdated()` xóa cache trước khi reload. | PatchLab Release build `469DC8875AA1EB8A2DEF7EB4C7F428625262D268CA415404D5C4AF4C82369E36`; independent final pin đang chờ. Save/reopen runtime vẫn mở. |
| QC-P5-03 | Hình dùng tham số thô thay vì công thức DSP. | Marker dùng `clamp(X + Pan)`; vòng spread dùng `Width × (0.5 + Spread)`, hiện thêm con số effective. | Field3D Release build; QC nguồn đã xác nhận công thức trước thay đổi label cuối; xác nhận cuối ở vòng 4. |
| QC-P5-04 | Status chỉ nói một bảng trích. | Status nêu rõ mỗi OSC đang active nhận cùng single-cycle table. | PatchLab Release build; kiểm nguồn trong audit tiếp theo. |
| QC-P5-05 | Detector giả định mọi sample hữu hạn. | Bỏ qua detector sample không hữu hạn và reset envelope nếu state không hữu hạn/âm. | PatchLab Release build; source recheck xác nhận. Host malformed-input chưa chạy. |
| QC-P5-06 | Không giới hạn band 8 kHz ở sample rate thấp. | Clamp mỗi band tới `0.45 * sampleRate`. | PatchLab Release build; source recheck xác nhận. |
| QC-P5-07 | Nhãn nút có thể bị hiểu là tên trang hiện tại. | Đổi thành hành động tường minh `Open analysis`, `Open FX`, `Open WAV`; title/subtitle theo mode. | PatchLab Release build; source recheck xác nhận. |

## Kết luận

- Sáu finding đã được sửa ở mã nguồn và có build evidence; QC vòng 4 phải xác nhận build cuối.
- **Còn mở:** project save/reopen, bus routing, nghe A/B, UI/runtime trong FL Studio. Đây là bằng chứng host chứ không thể đóng bằng source review.
- **Tại sao vẫn chưa ổn?** Các fix cần independent check trên hash cuối, và chưa quan sát plug-in trong FL Studio. Không đưa ra release approval.
