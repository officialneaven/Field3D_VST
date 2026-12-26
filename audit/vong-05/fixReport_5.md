# Fix report vòng 5 — QC-RT-03…06

- **Nguồn:** `audit/vong-05/audit_5.md`
- **Chủ:** implementation — Codex
- **Build sau sửa:** PatchLab Release `009111A678037D1456D5C4476E6B2F42D44A4B331C093B7480DDC15EE7040DE5`; Field3D Release `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.

| Finding | Sửa | Xác minh / còn lại |
|---|---|---|
| QC-RT-03 | File size, open, chunked full-file read 256 KB/block and metadata parse now happen on worker. WAV bytes are handed through UI dialog if metadata is absent and reused for table build; no second disk read. Cap 32 MB for this wavetable import path. | PatchLab Release build thành công. Chờ source/hash recheck vòng 6. Main reference analyzer retains its own file bounds. |
| QC-RT-04 | Per-OSC request IDs invalidate earlier import on a newer import, built-in selection, increment, state restore or generated patch; request issuance is serialized by the state lock. Worker checks while reading, after table build and before commit. | PatchLab Release build thành công; chờ QC recheck. |
| QC-RT-05 | Processor teardown increments request tokens; chunk reader checks token per block. Table build is bounded by 32 MB, then verifies token before commit. | Job pool still joins active worker for lifetime safety; no host teardown timing measured. Long decode duration remains unmeasured. |
| QC-RT-06 | Async completion returns success/error to a safe UI component callback; malformed/open/size/conversion errors show an alert. | PatchLab Release build thành công. User-visible alert path chưa quan sát trong host. |

## Còn lại

- Independent QC must pin current hashes and trace stale callbacks/lifetime.
- FL Studio import dialog, audio continuity, and project save/reopen remain unverified.
- **Tại sao vẫn chưa ổn?** Mã đã build nhưng thay đổi async mới cần QC cuối và host interaction chưa thấy.
