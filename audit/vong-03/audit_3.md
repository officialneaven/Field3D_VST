# Audit vòng 3 — PatchLab pass 5 và Field3D

- **Ngày:** 2026-11-15
- **Người audit:** QC agent độc lập, chỉ đọc
- **ref:** `IMPLEMENTATION_PLAN.md` pass 4–5; `ITERATION_LOG.md`; `docs/plan/BAData/round01.md`; yêu cầu local `QUY-TRINH-AUDIT-THEO-VONG.md`.
- **Phạm vi:** chu kỳ wavetable được trích; sidechain/EQ; ghi/lưu state bảng wavetable; nhãn điều hướng; marker Field3D; hash bản nhị phân. Không mở DAW.
- **Vòng trước:** `../vong-02/audit_2.md` và `../vong-02/fixReport_2.md`.
- **Bản đã pin:** PatchLab `C6E9BF962BB6A2072F92040EECCA07EA9A777A2AC16EE23F91D3E43462EAF948`; Field3D `E5B7F02B408083B7BEAB36765821EA1B652E0BABF5182EDBE62438B65B16106E`.

## Findings (holes/gaps so với ref)

| ID | Mô tả | ref yêu cầu | Thực tế | Mức độ | Bằng chứng |
|---|---|---|---|---|---|
| QC-P5-01 | Bộ trích cycle mặc định `cycleStart=0`, `period=expectedPeriod`; nếu không tìm cặp crossing hợp lệ, guard vẫn có thể chấp nhận một đoạn không xác nhận. | Chỉ nạp nguồn wavetable khi tìm được chu kỳ ổn định. | Chưa có cờ ghi nhận cặp crossing được chọn. | Major | Đọc `ReferenceAnalyzer.cpp`; agent trỏ vùng cycle search quanh dòng 469. |
| QC-P5-02 | Giao dịch lưu bảng chưa bao hết mọi đường đổi oscillator. | Save/reload phải nhất quán khi patch hoặc chọn bảng. | Menu `Panels.h` sửa `userTable1/2` và `osc1Table/osc2Table` trực tiếp ngoài khóa state. | Major | Đọc `Panels.h` quanh dòng 155 và `PluginProcessor.cpp`. |
| QC-P5-03 | Marker không phản ánh effective pan và rendered spread. | Hình phải khớp vị trí/độ lan tỏa của tín hiệu đã xử lý. | Marker dùng X và Spread thô; DSP cộng Pan trim và nhân Width. | Major | So sánh công thức `Field3DProcessor.cpp` với `Field3DEditor.cpp`. |
| QC-P5-04 | Hai OSC nhận cùng chu kỳ trích nhưng UI không nói rõ. | Hạn chế phải nói rõ trong patch generation. | Status nói một single-cycle extraction nhưng chưa nói 2 slot bị nhân đôi. | Minor | Đọc `applyReferenceAnalysisPatch()`. |
| QC-P5-05 | Giá trị sidechain không hữu hạn có thể làm envelope detector mắc ở vô cực. | Sample không hợp lệ không được phá trạng thái realtime. | `abs(sample)` được dùng mà chưa kiểm `isfinite`; envelope không được phục hồi. | Minor | Đọc sidechain loop quanh dòng 1598. |
| QC-P5-06 | EQ 8 kHz không giới hạn theo Nyquist. | Filter coefficients phải an toàn tại sample rate hợp lệ thấp. | Ba tần số cố định vẫn dùng khi sample rate dương nhưng dưới 16 kHz. | Minor | Đọc `applyEqualizer()`. |
| QC-P5-07 | Nút điều hướng khó hiểu theo trang đang hiển thị. | Tên/nội dung trang phải khớp, không gây hiểu nhầm. | Nội dung WAV/analysis/FX dùng mode 0/1/2; button wording không nêu đó là trang sẽ mở tiếp. | Minor | Đối chiếu `viewMode` trong `ReferenceAnalysisPanel.cpp`. |

## Tư duy xuôi / ngược

- **Xuôi:** bus, detector, EQ và Field3D có code; vẫn thiếu các guard/transaction ở trên trước khi gọi build pass 5 an toàn.
- **Ngược:** để gọi patch generation/saved state hoàn tất cần một cycle được tìm thấy thật và state khôi phục đúng. Host save/reopen chưa được quan sát nên chỉ kết luận được một phần ở nguồn.
- **Tại sao vẫn chưa ổn?** Bản code đã thêm chức năng nhưng chưa bảo đảm mọi kết quả cycle và state table đều là dữ liệu đúng; display Field3D và tác động sidechain/EQ còn cần đồng bộ/kiểm chứng.

## Kết luận vòng

- **Kết quả:** FAIL
- **Findings mở:** 7
- **Chủ:** implementation — Codex. **Hẹn sửa:** vòng 4; host xác minh sau đủ sáu pass và mười vòng.
- **Ghi chú vòng sau:** kiểm từng fix, tìm writer khác và lỗi hồi quy; hash audit sau phải đúng build mới.
