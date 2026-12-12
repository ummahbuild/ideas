# Quran-only reader • P0 portrait bench
12 December 2026 | Proposed independent hardware experiment in the ideas repository. No separate reader codebase identified. Excluded from the public idea catalog and build inputs by directory choice. No purchase or manufacturing release.

## Experience and scope

One approved Arabic edition, offline, no sign-in, radio services, general file browser, audio, translation, advertising, touch or frontlight. Preserve original line breaks and marks. Left advances in reading order, right returns, center toggles one bookmark, center held 1.5 s recalls it. Hold both arrows for a surah index, use arrows to select and center to confirm. No wrap at boundaries. An idle screen retains the page. State clearly on packaging that sleep leaves text visible. Power-on restores the last confirmed location.

## BOM and display decision • one per bench

| Component | Choice and engineering consequence |
|---|---|
| [Waveshare 7.5 inch B/W V2 panel specification](https://files.waveshare.com/upload/6/60/7.5inch_e-Paper_V2_Specification.pdf) and [HAT manual](https://www.waveshare.com/wiki/7.5inch_e-Paper_HAT_Manual) | Start with matched driver HAT and flex. 800 × 480, 170.2 × 111.2 × 1.18 mm raw glass. Portrait 480 × 800, 48,000 bytes per 1-bit frame. Reference only until label and drawing match. |
| [Waveshare 7.5 inch HD monochrome](https://www.waveshare.com/wiki/7.5inch_HD_e-Paper_HAT) | 880 × 528, 58,080 bytes, 21% more pixels but only 10% more linear detail. Treat controller, waveform, FPC and bezel as different. Reject color and V1 substitutions. |
| [Espressif ESP32-S3-WROOM-1-N16R8](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf) on DevKitC | 8 MB PSRAM, 16 MB flash. Disable radios. Add internal 3.3 V SPI microSD adapter and ≥1 GB card. A hypothetical 604-page pack alone needs 28,992,000 bytes at V2 or 35,080,320 at HD. Two banks plus metadata easily fit. No assumed edition page count. |
| Inputs and power | Three normally open tactile switches to ground, external 10 kΩ pull-ups, status LED with resistor, USB-powered development board. Meter HAT and MCU separately. Future dedicated board needs low-leakage switched display and SD rails, protected 2 Ah pack and reviewed USB-C charger. No battery work in P0. |

Proposed DevKitC GPIO map, verify against actual board and HAT before connecting. 3.3 V logic and shared ground. SPI SCLK 12, MOSI 11, MISO 13 from card only, EPD CS 10, D/C 9, RESET 8, BUSY 7, SD CS 14, left/center/right 4/5/6, status 15. Keep both CS high at boot. Use one bus mutex with per-device settings. Start panel writes at 2 MHz mode 0 subject to revision confirmation. At that rate V2 payload alone takes 192 ms. Follow matched driver power-enable, reset, BUSY polarity and minimum refresh interval. Never infer completion from a single idle sample.

## Content and firmware contract

1. Offline builder accepts only rights-cleared page masters. Record edition, publisher, permission, review IDs, crop, source hash and page-to-surah/ayah ranges. Scale proportionally with white padding, no stretching. Compare bilevel output against masters at 1:1. If dense lines lose marks, test two overlapping numbered viewports at line boundaries or move to higher resolution. Block release pending review of every final page by two qualified readers.
2. Store numbered fixed-size frames, row-major MSB first, 1 white. Portrait pixel (x,y) maps to panel (799−y,x) for V2. Verify corners using synthetic labels before text. Index contains dimensions, count, ordered page hashes, boundaries, surah starts and edition ID. Sign canonical index offline with Ed25519. Pin public key in firmware. Verify signature, bounds, lengths, selected frame digest and edition before display. Only service mode can stage inactive bank. Verify entire bank before atomic activation. Roll back on failure.
3. Wake GPIO → 30 ms debounce → input queue → navigation → storage verifier → panel worker → commit. Suppress duplicate presses until release. During refresh ignore presses and illuminate indicator. Defer next transaction until vendor interval expires. Use full refresh at P0. Wait for qualified BUSY cycle then sleep panel per manual. On timeout stop writes and signal fault. A retained old image is possible even on integrity failure.
4. [core.cpp](core.cpp) implements the page transaction only. Resolve candidate and verify its exact bytes before request, hold immutable until transfer ends. request(0,...) starts boot refresh. Persist only after poll returns true. Alternate two NVS records with sequence, edition hash, page, bookmark and CRC. On reboot choose highest valid sequence for that edition and redraw. Neither valid means page one. Index jumps and bookmark recall should reuse the boot transaction with a verified destination. Never persist menu frames.

## Power model • assumptions for measurement

At pack terminals assume 2 Ah × 3.7 V × 80% usable = 5.92 Wh. Budget 0.45 W controller/card + 0.15 W HAT for 4 s per turn at 85% conversion, 0.10 mA pack sleep. For 100 turns/day, 100 × 4 × 0.60 / (3600 × 0.85) + (24 − 400/3600) × 0.00037 = 0.0873 Wh/day, roughly 68 days before other activity. At 1 mA sleep this falls to about 35 days. A 30-day target allows 0.197 Wh/day including index use and leakage. No claim for dev-board sleep. Measure integrated energy and peak current, with status LED, card and regulators included.

## Enclosure and fit

[shell.scad](shell.scad) prints two loose study pieces. 128 × 204 × 22 mm assembled, 2 mm walls and back, 0.4 mm per side lid clearance. Origin lower left looking at face. Window x14–114 y28–194. Center portrait glass nominally at (64,111) giving x8.4–119.6 and y25.9–196.1. Align to actual active-area offset before release. Three 9 mm apertures at y14. Use a removable flat carrier with perimeter-only compliant support outside active region. No point loads or adhesive on flex. Reserve rear for driver and lower edge for USB. Flip bezel onto tray. Verify FPC exit, bend radius, connector height, button travel, support flatness and pack clearance against supplier STEP before adding fasteners or printing a working assembly. This is a window gauge only.

## Acceptance

Run `g++ -std=c++17 -Wall -Wextra -Werror -DSELF_TEST core.cpp -o /tmp/qr && /tmp/qr` and `openscad -o /tmp/qr.stl shell.scad`. Host assertions and CGAL simple geometry passed. Following tests remain pending. Record board, panel lot, driver commit, edition hash, ambient temperature, input time, BUSY edges, observed frame, energy and result per run.

| Gate | Method and threshold |
|---|---|
| Readability | At 35 cm, 300 lux, compare 20 densest pages and all corner markers. Two reviewers, zero missing dots, diacritics, cropped lines or reversed order. Escalate on any failure. |
| Navigation | 100 accepted turns each direction at permitted cadence, 20 held keys, simultaneous keys, both endpoints, recall and index. Zero skips, duplicates or invalid pages. At 25 °C target p95 ≤4 s from accepted press to stable page, timeout at 6 s. Requalify timing for each revision. |
| Residual image | Alternate checkerboard and white for 20 full cycles at permitted intervals. Fixed light/exposure. Prior dark vs light regions on white must differ by ≤5% of black-white span. |
| Recovery | Interrupt power at read, transfer, BUSY and NVS commit five times each. Restore last valid record or intact new record, never partial. Inject bad signature, truncated frame, stuck BUSY and missing card. No new invalid pixels sent, no false commit, visible fault indicator. |
| Energy | Integrate 24 h with 100 turns and ten index visits. ≤0.197 Wh at pack, ≤100 µA sleep design goal, no reset on inrush. Repeat on three assemblies before runtime claims. |

## Supplier message • display and mechanical stack

Hello, we are assessing a portrait Quran-only reader. Please identify your exact 7.5-inch monochrome 800×480 V2 and 880×528 alternatives with matching SPI boards. Send revision-controlled datasheets, active-area offsets, glass and FPC drawings, STEP, minimum bend radius, BUSY polarity, 3.3 V compatibility, sample driver and waveform usage terms. Please provide full refresh time, minimum interval, energy per refresh, peak and deep sleep current at 10/25/35 °C, ghosting evidence and pixel defect policy. Quote sample, 100 and 1,000 sets separately with MOQ, lead time, tooling, warranty and revision notice. No substitutions, orders, shipment or charges authorized.

您好！我们正在评估一款竖屏、仅用于阅读《古兰经》的电子阅读器。请分别提供 7.5 英寸黑白 800×480 V2 和 880×528 方案的准确型号及配套 SPI 驱动板型号。请提供带版本号的规格书、有效显示区偏移尺寸、玻璃及排线图、STEP 文件、排线最小弯曲半径、BUSY 极性、3.3 V 兼容性、示例驱动代码及波形文件授权条件。请提供在 10、25、35 摄氏度下的全刷时间、最短刷新间隔、单次刷新能耗、峰值电流及深睡电流，以及残影测试资料和坏点标准。请分别报样品、100 套和 1000 套的价格，并说明起订量、交期、开模费、质保及版本变更通知政策。未经授权不得替换型号、下单、发货或产生费用。
