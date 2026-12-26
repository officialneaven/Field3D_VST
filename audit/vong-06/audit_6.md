# Audit vòng 6 — WAV decode bounds, cancellation and result ordering

- **Ngày:** 2026-11-15
- **Người audit:** QC reviewer độc lập, chỉ đọc
- **Phạm vi:** oscillator WAV import, decoded wavetable memory, saved-state reload, cancel/lifetime, read failures and stale UI feedback.
- **Quy trình:** local mirror `E:/Work Hold/.instruction/instructions-main/instructions-main`, read 2026-11-15; continuation of `audit/vong-05/audit_5.md`.
- **Bản đầu được kiểm:** PatchLab `25E36771D970A284221A8EAED055B380C5E2EF80D7CD65710E7B79E8AD483457`; Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.
- **Recheck trung gian:** PatchLab `A7F289E12915AD24E3324700A4578FF88C8EDE692D99ECD7EB3269ADB93B5FC9`; reviewer xác nhận guard 64 chu kỳ và stale-error token, rồi phát hiện thêm đọc-reader và chu kỳ dư.
- **Ứng viên sau sửa cuối:** PatchLab `9E9B57F7F9E290991AD97FE808ED3D140136D4D79B8639291EFA4B184C4D489D`; Field3D giữ nguyên hash trên. Yêu cầu QC xác nhận chính ứng viên này đang chờ.

## Findings trên bản ban đầu

| ID | Finding | Mức | Bằng chứng / ảnh hưởng |
|---|---|---:|---|
| QC-MEM-01 | Cap 32 MiB cho byte đầu vào không giới hạn số cycle sau giải mã. `loadWaveTable` cấp buffer theo `reader->lengthInSamples`; GIN sinh band-limited lookup tables cho từng cycle. WAV nén trong cap vẫn có thể tạo allocation rất lớn. | P1 | Source trace `PluginProcessor.cpp` → `gin_wtoscillators.cpp` → `gin_bandlimitedlookuptable.cpp`; chưa cần chạy host để thấy giới hạn thiếu. |
| QC-LIFE-01 | Hủy chỉ kiểm tra khi đọc file và sau khi build; `loadWavetables` không nhận cancellation. Destructor chờ job với timeout vô hạn. | P2 | Conversion có thể tiếp tục khi teardown đang chờ. Trước cap cycle, thời lượng không bị giới hạn bởi 32 MiB decoded. |
| QC-STALE-01 | Kết quả lỗi conversion được xếp vào message queue; lựa chọn mới hơn có thể đến trước khi alert mở. Callback UI cuối không kiểm tra request ID. | P3 | Cảnh báo lỗi cũ có thể xuất hiện sau khi người dùng đã chọn wavetable khác. |
| QC-STATE-01 | Restore serialized user WAV dùng cùng `loadWaveTable` nhưng không nhận cap import, nên state đã lưu vẫn có thể khởi tạo số cycle không giới hạn. | P1 | Luồng `stateUpdated` → `reloadWavetables` → `loadAndSwap`. |
| QC-READ-01 | `AudioFormatReader::read` return value bị bỏ qua trước khi dựng bảng. | P2 | Lỗi decode có thể đưa dữ liệu không hoàn chỉnh vào bảng. |
| QC-PARTIAL-01 | WAV có phần dư nhỏ hơn một cycle bị cắt lặng lẽ bởi phép chia nguyên. | P3 | UI không báo dữ liệu cuối đã bị bỏ; input không còn round-trip rõ nghĩa. |
| QC-SAMPLE-01 | Candidate hash `2536A0…` vẫn cho phép decoded WAV float NaN/Inf hoặc magnitude cực lớn vào `loadWavetables` và FFT. | P2 | Reviewer recheck source đã yêu cầu reject nonfinite/extreme sample values trước table creation. |

## Tư duy xuôi / ngược

- **Xuôi:** file byte được cap → worker giải mã sample → bảng band-limited tạo theo từng cycle → commit vào oscillator → serialize → reload trong state restore. Chỉ cap file bytes không chặn expansion; restore là một đường vào độc lập cần được kiểm tra.
- **Ngược:** từ table được nạp cần xác nhận cycle count và size hợp lệ, dữ liệu đọc thành công, request còn mới ở thời điểm báo lỗi, và persisted WAV chịu cùng giới hạn như import trực tiếp.
- **Tại sao vẫn chưa ổn?** WAV đầu vào có giới hạn kích thước nhưng chưa có giới hạn RAM sau giải mã; state restore bỏ qua cap; các mép read lỗi/partial-cycle và stale alert còn thiếu.

## Trạng thái

- Reviewer xác nhận ở hash trung gian `A7F289…` rằng import giới hạn 64 cycles và stale alert kiểm tra request ID; reviewer nêu thêm `QC-READ-01` và `QC-PARTIAL-01`. Hash `2536A0…` được QC pass phần này, nhưng phát hiện `QC-SAMPLE-01`.
- Implementation đã thêm cap khi restore, xác nhận WAV reader đọc thành công, từ chối partial cycle, từ chối sample không hữu hạn hoặc `abs(sample)>16`, và giữ giới hạn trên user WAV state.
- Build mới nhất: Release PatchLab hash `9E9B57F7F9E290991AD97FE808ED3D140136D4D79B8639291EFA4B184C4D489D`; Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.
- **Kết luận audit:** **PASS** trên PatchLab `9E9B57F7F9E290991AD97FE808ED3D140136D4D79B8639291EFA4B184C4D489D` và Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`. Reviewer xác nhận sample validation mới đã đóng `QC-SAMPLE-01`. Còn lại là giới hạn teardown/cancel ghi ở fix report, và không có host run trong vòng này.
