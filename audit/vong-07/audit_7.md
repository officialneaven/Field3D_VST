# Audit vòng 7 — editor workflow and direct spatial editing

- **Ngày:** 2026-11-15
- **Người audit:** QC reviewer độc lập, chỉ đọc
- **Phạm vi:** khả năng khám phá PatchLab flow, độ khớp trạng thái UI, FX panel layout và Field3D scene interaction.
- **Bản audit ban đầu:** PatchLab `9E9B57F7F9E290991AD97FE808ED3D140136D4D79B8639291EFA4B184C4D489D`; Field3D `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.
- **Ứng viên sau sửa:** PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`; Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`. QC recheck exact-hash PASS.

## Findings

| ID | Finding | Mức | Fix đã ghi nhận |
|---|---|---:|---|
| QC-UX-01 | FX heading/instructions chồng lên sidechain toggle và hàng EQ đầu tiên, che routing copy. | P2 | Rút gọn copy và dời toggle/slider xuống các hàng riêng. |
| QC-UX-02 | Marker XYZ chỉ vẽ, không thể kéo trực tiếp theo yêu cầu pan/stereo drag. | P2 | Thêm drag marker: drag chỉnh X/depth; Shift-drag chỉnh Z; sliders vẫn là điều khiển thay thế. |
| QC-UX-03 | Stop/natural end của source preview nói MIDI phát “generated synth patch” dù patch chưa được generate. | P3 | Dùng “current synth sound” trung tính. |
| QC-UX-04 | Số layer do người dùng xác nhận hiển thị nhãn “candidate”; status khi generate gọi số đã xác nhận là “Analyzer estimated”. | P3 | Phân biệt “user-confirmed/requested” với “analyzer candidate/estimated”. |
| QC-UX-05 | Thay trim/root/layer giữ nguyên message của patch trước. | P3 | Xóa message cũ khi thay inputs; reset khi nạp reference mới. |
| QC-UX-06 | Khi selection mới thắng race, status đồng thời nói không tìm thấy cycle. | P3 | Phân nhánh status: selection mới được giữ lại hoặc không có cycle, không ghép hai nghĩa. |
| QC-UX-07 | Di chuyển root slider gửi cả root và layer vào API, đánh dấu layer analyzer untouched thành user-confirmed. | P3 | API chỉ cập nhật giá trị nào được gửi; root slider gửi `layers=-1`, layer slider gửi `root=-1`. Recheck PASS on final candidate `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`. |
| QC-UX-08 | Khi import request mới vô hiệu hóa generated table, thông báo ngụ ý bảng mới đã load dù import còn pending/fail. | P3 | Câu status đổi thành request mới superseded generation; table hiện tại không đổi. PatchLab rebuild `3D991F9…`; reviewer rechecked the final candidate and the status wording is clear. |
| QC-UX-09 | WAV drag target chỉ có trong panel ẩn; plugin chính không nhận drop cho tới khi user mở Analyze WAV. | P3 | `PluginEditor` nay nhận WAV/WAVE trên toàn editor, hiện drop affordance, mở panel, rồi gọi async load. Candidate `3D991F9…`; QC PASS: overlay nằm trên child editor, WAV/WAVE drop được route sang async analyzer. |

## Tư duy xuôi / ngược

- **Xuôi:** user mở Analyze WAV → browse/drop → run analysis → xác nhận root/layer → generate/A-B → chỉnh EQ/sidechain. Labels cần cho biết trạng thái nào là estimate, trạng thái nào do user đặt; controls cần không che routing instructions.
- **Ngược:** khi thay input, trạng thái patch cũ phải biến mất; khi import mới thắng race, message không được gọi cycle là absent; khi user kéo điểm scene, parameter thay đổi theo đúng công thức được vẽ và dùng trong DSP.
- **Tại sao vẫn chưa ổn?** UI hiển thị đủ luồng nhưng layout chồng, trạng thái có thể nói sai về patch hiện hành, và Field3D chưa cho kéo điểm 3D trực tiếp.

## Tình trạng vòng

- Main path discoverability xác nhận qua source; Field3D plot formulas đã khớp với effective pan/spread DSP.
- **Kết quả reviewer cuối:** PASS source/editor review trên PatchLab `AA9F856676C11A0B29DC6D6FBA14AC263591ACB32CCB320AA763C45112831B40` và Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- Follow-up QC-UX-09 PASS tại PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`: overlay hiển thị trên editor và drop route sang async load.
- Chưa mở host; drag và bố cục còn cần kiểm tra tương tác FL Studio.



