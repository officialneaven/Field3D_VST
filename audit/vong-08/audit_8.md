# Audit vòng 8 — state restore and recovery paths

- **Ngày:** 2026-11-15
- **Phạm vi:** serialized wavetable input, bounds/error checks, failed table restore, DSP fallback and user-visible recovery status.
- **PatchLab reviewed:** `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`
- **Field3D unchanged:** `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`
- **Reviewer:** QC độc lập, read-only.

## Findings trước sửa

| ID | Finding | Mức | Kết quả |
|---|---|---:|---|
| QC-STATE-01 | State restore decoded Base64 before limiting size, risking an oversized allocation from a malformed project. | P2 | **Closed.** Encoded length is capped before decode; result and decoded size are checked; invalid data is cleared and reported. |
| QC-STATE-02 | Failed table restore could silently leave the prior DSP table active under new saved metadata. | P2 | **Closed.** Restore attempts the factory table and swaps it under the DSP lock; if unavailable, the oscillator table is cleared. A warning is exposed to the editor. |
| QC-DROP-01 | Round 7 had not rechecked the main-window drop target on the final candidate. | P3 | **Closed.** The overlay paints above child editors and WAV/WAVE drops route to asynchronous analysis. |

## Kết quả

**PASS — source/build review** at PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`. QC verified predecode size guard, decode result/raw-size checks, per-OSC fallback or clear behavior, and the editor warning path. Existing table-import validation still limits table sizes/cycles, checks WAV reads, and rejects nonfinite/out-of-range samples. No actionable regression was found in state-to-audio lock ordering.

Reviewer did not run host interaction, build, or tests. FL Studio acceptance remains open.
