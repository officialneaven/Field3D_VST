# Fix report 1 — QC audit 1

- **Input:** `audit/vong-01/audit_1.md`
- **Owner:** PatchLab implementation owner; Field3D DSP assigned to pass 5.

## Fixes made

| Finding | Change | Verification | State |
|---|---|---|---|
| QC-P2-01 | Added block-based waveform scan, 128-point preview, trim start/end, silence/clipping percentages, peak level and scan progress. | PatchLab Release rebuilt from final path; build compiled `PluginProcessor.cpp` and `ReferenceAnalysisPanel.cpp`. | Source/build closed; Browse/drop still host-unverified. |
| QC-P2-02 | UI timer now compares `fullPath` as well as filename and metadata. | Source review and successful PatchLab build. | Source/build closed; same-name runtime scenario remains host-unverified. |
| QC-P2-03 | Added `std::isfinite(sampleRate)` validation. Sample scan also rejects non-finite samples. | Source review and successful PatchLab build. | Source/build closed; malformed-file runtime remains host-unverified. |
| QC-P2-04 | Added a Cancel scan button. It increments the request ID under the reference-info lock; the worker checks the request ID during scanning and stops publishing stale state. | Source review and successful PatchLab rebuild. Independent QC recheck confirmed the source/build-level fix; it did not run FL Studio. | Source/build closed; host interaction remains unverified. |
| QC-PROD-01 | No change in pass 2. | `IMPLEMENTATION_PLAN.md` assigns Field3D DSP to pass 5. | Open, scheduled pass 5. |
| QC-PROD-02 | No change in pass 2. | Current processor status message explicitly says deep pitch/spectrum analysis follows. | Open, scheduled pass 3. |

## Remaining / handoff

- QC must inspect the newest post-cancel build and later validate import behavior in FL Studio 21.
- Do not mark the entire pass 2 `Done` until drag, Browse, cancel, invalid input, UI refresh and playback responsiveness are observed in host.
- Continue with pass 3; Field3D and deeper synthesis findings remain open by design.
