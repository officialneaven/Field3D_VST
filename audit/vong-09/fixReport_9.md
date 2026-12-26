# Fix report vòng 9 — preserve in-flight wavetable imports

- **Nguồn:** `audit_9.md`
- **Finding ban đầu:** P2 at PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`; generation canceled current oscillator import requests before proving that an extracted wavetable could be committed.
- **Fix candidate:** PatchLab `1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC`; Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- **Build:** Release `PatchLab_VST3` succeeded after changing request sequencing.
- **Independent QC:** PASS on PatchLab `1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC` and Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.

| Thay đổi | Hành vi mong đợi | Còn phải xác nhận |
|---|---|---|
| Snapshot current OSC request IDs at generation start without incrementing them. | A failed/no-cycle generation leaves current import request IDs intact. | Reviewer checked exact PatchLab candidate `1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC`. |
| Increment both IDs only under the state lock when both generated tables are ready and the snapshot still matches. | A successful generated patch can supersede prior imports atomically; a newer user import still wins. | Independent QC confirms callback/request sequencing and race behavior. |

QC confirmed that failed/no-cycle generation no longer invalidates imports and that a newer import started during generation wins. No host interaction or tests were run. Round 10 and FL Studio validation remain open.


