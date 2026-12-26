# Fix report vòng 6 — WAV memory and stale-result edges

- **Nguồn:** `audit/vong-06/audit_6.md`
- **Chủ:** implementation — Codex
- **Build candidate:** PatchLab Release `9E9B57F7F9E290991AD97FE808ED3D140136D4D79B8639291EFA4B184C4D489D`; Field3D Release `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.
- **QC cuối:** reviewer PASS các guard import ở hash `2536A0…`, sau đó phát hiện sample NaN/Inf/extreme. Bản `9E9B57…` với sample validation đang chờ recheck; không xem việc compile thành QC PASS.

| Finding | Sửa | Bằng chứng / còn lại |
|---|---|---|
| QC-MEM-01 | `loadUserWavetable` giới hạn tối đa 64 cycle; size chỉ được là 256/512/1024/2048. Guard chạy trước buffer cấp phát; tối đa 131.072 decoded frames ở cỡ 2048. | `PluginProcessor.cpp` giới hạn `maximumTableCount`; Release build thành công; reviewer pass hash `9E9B57…`. |
| QC-LIFE-01 | Giới hạn chu kỳ làm conversion hữu hạn, giảm tối đa công việc decode/band-limit; cancellation hiện vẫn không ngắt giữa thao tác tạo bảng. | Không đo thời lượng teardown trong host. Destructor vẫn chờ worker hoàn tất; việc bounded bằng kích thước không thay cho kiểm tra runtime. |
| QC-STALE-01 | Callback hiển thị conversion error kiểm tra lại request ID trên message thread; lựa chọn mới vô hiệu hóa alert cũ. | Source ở `Panels.h`; reviewer xác nhận ở vòng 6 final pin. |
| QC-STATE-01 | `reloadWavetables` áp 64-cycle cap cho serialized user WAV, không áp cho FLAC wavetable assets tin cậy. | Source ở `PluginProcessor.cpp`, `loadAndSwap`; reviewer xác nhận ở vòng 6 final pin. |
| QC-READ-01 | Trả lỗi nếu `AudioFormatReader::read` thất bại; không gọi table builder sau read failure. | Source ở `loadWaveTable`; reviewer xác nhận ở vòng 6 final pin. |
| QC-PARTIAL-01 | User WAV import/state restore từ chối sample count không chia hết cho cỡ cycle; alert nêu yêu cầu cycle đầy đủ. | Guard modulo trong `loadWaveTable`; reviewer xác nhận ở vòng 6 final pin. |
| QC-SAMPLE-01 | Sau khi read thành công, user WAV/state table scan từng sample và từ chối NaN/Inf hoặc `abs(sample) > 16` trước FFT/table builder. | Source guard ở `loadWaveTable`; reviewer pass hash `9E9B57…`. |

## Còn mở

- Vòng 6 passed độc lập trên PatchLab `9E9B57…` / Field3D `76B126…`.
- Worker conversion chưa thể hủy giữa table-build; teardown vẫn join worker không timeout. Cap 64 cycle làm khối lượng hữu hạn nhưng chưa có thời gian host đo.
- Không có DAW runtime: WAV drop/Browse, MIDI/A-B, state save/restore, sidechain routing, Field3D playback vẫn chưa quan sát trong FL Studio.
- **Tại sao vẫn chưa ổn?** Vòng source QC này đã PASS nhưng chưa có FL Studio runtime; conversion không hủy giữa table-build và teardown vẫn chờ worker. Fidelity vẫn dựa heuristic/cùng cycle ở hai OSC.
