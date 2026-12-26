# Fix report vòng 7 — UI consistency and scene drag

- **Nguồn:** `audit/vong-07/audit_7.md`
- **Chủ:** implementation — Codex
- **Build candidate:** PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`; Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- **QC recheck:** Previous UI/drag fixes passed on PatchLab `AA9F856676C11A0B29DC6D6FBA14AC263591ACB32CCB320AA763C45112831B40` / Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`; top-level WAV-drop and hover-overlay recheck PASS at `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`.

| Finding | Sửa | Bằng chứng / còn lại |
|---|---|---|
| QC-UX-01 | Dời sidechain toggle xuống dưới heading/copy; chuyển FX rows xuống dưới toggle. | `ReferenceAnalysisPanel.cpp`; Release build thành công. Cần FL view kiểm tra visual. |
| QC-UX-02 | Bắt mouseDown/Drag/Up trên stage; inverse-project pointer về X/depth; Shift-drag cập nhật height; parameter thay đổi qua `setValueNotifyingHost`. | `Field3DEditor.h/.cpp`; Release build thành công. Cần host drag kiểm tra. |
| QC-UX-03 | Preview stop/end nói rằng MIDI trở lại “current synth sound”, không ngụ ý patch đã generate. | `ReferenceAnalysisPanel.cpp`; Release build thành công. |
| QC-UX-04 | Analysis view gọi layer user-chọn là “Requested OSC layers (user-confirmed)”; status generation phân biệt requested và analyzer estimate. | `ReferenceAnalysisPanel.cpp`, `PluginProcessor.cpp`; Release build thành công. |
| QC-UX-05 | Clear `patchMessage` khi thay trim/root/layer hoặc nạp reference mới. | `ReferenceAnalysisPanel.cpp`; Release build thành công. |
| QC-UX-06 | Status generation chọn một lý do đúng: newer table selection won hoặc stable source cycle absent. | `PluginProcessor.cpp`; Release build thành công. |
| QC-UX-07 | Root/layer override API chỉ cập nhật trường được chỉnh; một slider không xác nhận nhầm giá trị của slider kia. | `ReferenceAnalysisPanel.cpp`, `PluginProcessor.cpp`; PatchLab Release build thành công ở hash `D259957D…`. |
| QC-UX-08 | Status newer request không còn khẳng định bảng request mới đã được load; chỉ nói generation đã bị supersede và current table không đổi. | `PluginProcessor.cpp`; PatchLab Release build thành công; status wording is covered by follow-up reviewer pass at `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`. |

| QC-UX-09 | Main editor nhận WAV/WAVE drag/drop, hiện drop cue, mở panel và gọi async load. | `PluginEditor.h/.cpp`, `ReferenceAnalysisPanel.h/.cpp`; build PatchLab `3D991F9…`; independent recheck PASS: full-editor hover cue and async drop path are present. |

## Còn mở

- QC xác nhận các fix cũ trên exact hashes; top-level drop follow-up passes at PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`.
- FL Studio chưa chạy; không có xác nhận interaction/visual.
- Round 8 has since passed; rounds 9–10 and pass 6/host acceptance remain open.
- **Tại sao vẫn chưa ổn?** Round 7 follow-up now passes exact-hash QC; FL Studio visual/direct drag remains unobserved. Visual/direct drag chưa thấy trong host; ADSR/layer/frequency còn heuristic; hai OSC vẫn dùng chung cycle; Field3D là stereo approximation.



