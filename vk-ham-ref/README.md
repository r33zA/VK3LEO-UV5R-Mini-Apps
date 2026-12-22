# VK HAM REF 0.2

Offline, display-only Australian quick reference for the UV-5R Mini. Designed for system 1.0.26, with no tuning, transmission, memory programming or persistent storage in the app. The radio's ordinary PTT behavior is still controlled by firmware; this is not a TX lock.

## Controls

- UP/DOWN: choose a section or scroll one line.
- MENU: open selected section; in UHF CB toggle the channel list and guide.
- 1–7: open a section directly, except in the CB list.
- CB list: UP/DOWN select a channel, * / # jump seven channels, enter two digits (01–80) to jump directly.
- EXIT: return from any section to the index; EXIT again leaves the app.

## Reference scope

Selected 2m/70cm band segments and calling frequencies, commonly used repeater shifts, all 80 CB channel positions and usage labels, APRS/AX.25, selected marine channels and usual VK callsign regions. This is not a complete band plan, repeater directory, marine table or authority to transmit. Offsets are from the operator's perspective (TX minus RX), and individual repeaters can differ. The actual frequency segments are not all exclusive; consult the WIA notes. A callsign prefix is not proof of current location.

CB channel data checked 22 December 2026 against the class licence as compiled 25 July 2026. Channel 11 is a traditional calling convention, not a mandatory calling channel. Channels 61–63 show nominal raster centres only and are not authorised for CB transmission. Road and convoy labels are customary, not exclusive allocations.

- [Current CB class licence, Schedule 1 and section 7](https://www.legislation.gov.au/F2025L01088/2026-07-25/text)
- [ACMA July 2026 variation outcome](https://www.acma.gov.au/consultations/2026-04/variation-cb-class-licence)
- [Radio Rescue channel table](https://radiorescue.org.au/cb-radio/cb-channels/)

Other reference sources (unchanged content from 0.1; further review pending):

- [WIA Australian Amateur Radio Band Plan, February 2026, pp. 18–21](https://www.wia.org.au/members/bandplans/data/)
- [ACMA CB class licence guidance](https://www.acma.gov.au/licences/citizen-band-radio-stations-class-licence)
- [CREST Victoria CB channel conventions](https://www.crestvic.org.au/cb-channel-usage.html)
- [AMSA maritime safety information](https://www.amsa.gov.au/radio-watchkeeping-domestic-commercial-vessels)
- [ACMA marine channel allocations](https://www.acma.gov.au/vhf-maritime-mobile-band-channel-allocations)
- [AMSA NATSAR Manual 2026](https://www.amsa.gov.au/sites/default/files/2026-03/natsar-manual-2026.pdf), marine emergency and safety channels
- [ACMA amateur callsign policy](https://www.acma.gov.au/amateur-radio-call-signs)

The card artwork is an illustrative mock-up, not a photograph or hardware screenshot.

## Changelog

### 0.2 — development preview
- Blue selection bar, shorter footer, vertical scrollbar, colour-coded text and EXIT-to-index navigation.
- Full UHF CB directory with exact four-decimal MHz, use labels, selected-channel details, guide and direct keypad entry.
- Updated host tests; browser build and hardware validation pending.

### 0.1 — development preview
- Seven sections, compact 21-character rows, scroll indicator and direct keypad navigation.
- Host navigation and text bounds tests; browser build and basic hardware rendering confirmed by VK3LEO on 22 December 2026; full validation not completed.
