# Fix report vòng 8 — WAV state recovery

- **Nguồn:** `audit_8.md`
- **Build candidate:** PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`; Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- **Build:** `cmake --build engine/Builds-VSTSynthReplix --config Release --target PatchLab_VST3 --parallel 4` — thành công.
- **Independent QC:** PASS on the exact PatchLab hash above; Round 7 drop follow-up also passes on the same hash.

| Finding | Thay đổi | Bằng chứng / phần còn lại |
|---|---|---|
| QC-STATE-01 | Giới hạn encoded length trước Base64 decode; xác minh kết quả decode và kích thước sau decode; reset dữ liệu lỗi và hiển thị warning. | `PluginProcessor.cpp::stateUpdated`; exact-hash QC PASS. |
| QC-STATE-02 | Khi bảng thiếu/không hợp lệ, thay bằng factory fallback dưới DSP lock hoặc clear oscillator; cập nhật cache và warning. | `PluginProcessor.cpp::reloadWavetables`; exact-hash QC PASS. |
| QC-DROP-01 | Main editor nhận WAV/WAVE, hiện hover cue trên child components, mở analysis panel và gọi async load. | `PluginEditor.cpp` / `ReferenceAnalysisPanel.cpp`; exact-hash QC PASS. |

## Còn mở

- FL Studio save/reopen, MIDI/A-B, sidechain routing and live UI behavior remain unobserved.
- Rounds 9–10 and pass 6 remain open.
