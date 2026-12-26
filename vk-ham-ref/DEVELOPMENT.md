# VK HAM REF — development history

Historical v0.10 documentation retained for audit context. For current operation and status, see the [application overview](README.md) and [user guide](USER-GUIDE.md).

Offline, display-only Australian quick reference for the UV-5R Mini. Designed for system 1.0.26, with no tuning, transmission, memory programming or persistent storage in the app. The radio's ordinary PTT behavior is still controlled by firmware; this is not a TX lock.

## Installation and updates

Follow the [current development testing instructions](USER-GUIDE.md#development-testing). For this development candidate, use the `dev` branch URL. Once installed, connect the radio and click **Sync** under **Apps from other people**, then select **Update** if offered.

## Controls

- UP/DOWN: choose a section or scroll one line.
- MENU: open a highlighted menu entry; no action on read-only reference rows. CB toggles its guide; marine opens details or confirms channel entry.
- Main index: 1–9 opens sections; 0 opens About. Within a submenu, numeric keys select local entries. Airport directory: 1–8 opens VK regions; within each region enter the displayed two-digit airport number (01 through the region's airport count) to open that airport directly. The footer displays the valid range or pending first digit. Invalid numbers leave the selection unchanged. EXIT cancels an unfinished number before going back; arrows cancel entry and move the selection, MENU opens the highlighted airport. F then UP/DOWN pages through long region lists. Leaf reference pages ignore digits. CB and marine keep their channel entry shortcuts.
- CB list: UP/DOWN select a channel, F then UP/DOWN jump seven channels, enter two digits (01–80) to jump directly. Invalid numbers display an error and leave selection unchanged.
- Marine list: UP/DOWN select, F then UP/DOWN jump six rows, type a two- or four-digit numeric channel and press MENU to select. AIS/ASM labels are reached by scrolling. MENU without digits opens details; MENU again returns to list.
- Reference pages: UP/DOWN scroll the viewport directly by one row; no selection highlight is shown. Short pages stay static; tap # (F), then UP for previous page or DOWN for next page. A plain * also moves forward a page because firmware sends the same app key code as F then DOWN. About is static.
- EXIT: cancel unfinished numeric entry in airport, CB or marine directory; otherwise back one level, preserving the parent selection. From the main index, exit the app. CB guide and marine details return to their directory.

## Reference scope

Main 2m/70cm band-plan segments and activity frequencies, commonly used repeater shifts, all 80 CB channel positions and usage labels, APRS/AX.25, 74 marine allocation rows (72 current entries and two future ASM entries) usual VK callsign regions, APRS SSIDs/paths/symbols, airband, satellite examples and phonetic alphabet. Band segments are summarised; priority, shared allocations, special conditions, bandwidths and individual licence conditions require the original WIA plan and ACMA rules. This is not a complete regulatory reference, repeater directory or authority to transmit. The marine directory covers all rows in the ACMA allocation table, not local operating permissions. Offsets are from the operator's perspective (TX minus RX), and individual repeaters can differ. The actual frequency segments are not all exclusive; consult the WIA notes. A callsign prefix is not proof of current location.

CB channel data checked 22 December 2026 against the class licence as compiled 25 July 2026. Channel 11 is a traditional calling convention, not a mandatory calling channel. Channels 61–63 show nominal raster centres only and are not authorised for CB transmission. Road and convoy labels are customary, not exclusive allocations.

- [Current CB class licence, Schedule 1 and section 7](https://www.legislation.gov.au/F2025L01088/2026-07-25/text)
- [ACMA July 2026 variation outcome](https://www.acma.gov.au/consultations/2026-04/variation-cb-class-licence)
- [Radio Rescue channel table](https://radiorescue.org.au/cb-radio/cb-channels/)

## Marine data

[ACMA VHF maritime channel allocations](https://www.acma.gov.au/vhf-maritime-mobile-band-channel-allocations), last updated 17 February 2026, checked 22 December 2026. List frequency is ship TX where specified, otherwise coast TX. The selected row always shows ship TX and ship RX separately. Ship RX means coast TX when listed, or ship-to-ship receive on the ship TX frequency for voice-only ship entries (06, 08, 72, 77). A dash means not specified in that direction. Digital allocations are reference only, not a decoder. Channel 75/76 also allow navigation-related communications up to 1 W subject to applicable rules. ASM1 and ASM2 are future allocations for 2027 and 2028 respectively. See the [ship station class licence](https://www.acma.gov.au/licences/maritime-ship-station-class-licence) for conditions, including repeater use. No frequencies are tuned by the app.

Additional sources checked 22 December 2026:

- [APRS SSID recommendations](https://www.aprs.org/aprs11/SSIDs.txt)
- [APRS symbol reference](https://www.aprs.org/symbols/symbolsX.txt)
- [Australian APRS path examples](https://lyonscomputer.com.au/APRS/APRS/APRS.html)
- [CASA airband guidance](https://www.casa.gov.au/resources-and-education/education-and-training/out-n-back/episode-7-golden-rules-radio-calls-and-operations-non-controlled-aerodromes)
- [Airservices AIP](https://www.airservicesaustralia.com/aip/aip.asp)
- [ARISS frequencies](https://www.ariss.org/contact-the-iss.html)
- [AMSAT FM satellites](https://www.amsat.org/live-fm-satellites/) (examples, not live availability)
- [ACMA operating procedures](https://www.acma.gov.au/amateur-radio-operating-procedures)
- [Current CB compilation](https://www.legislation.gov.au/F2025L01088/2026-07-25/2026-07-25/text/original/epub/OEBPS/document_1/document_1.html)

Further reference sources:

- [WIA Australian Amateur Radio Band Plan, February 2026, pp. 18–21](https://www.wia.org.au/members/bandplans/data/)
- [ACMA CB class licence guidance](https://www.acma.gov.au/licences/citizen-band-radio-stations-class-licence)
- [CREST Victoria CB channel conventions](https://www.crestvic.org.au/cb-channel-usage.html)
- [AMSA maritime safety information](https://www.amsa.gov.au/radio-watchkeeping-domestic-commercial-vessels)
- [ACMA marine channel allocations](https://www.acma.gov.au/vhf-maritime-mobile-band-channel-allocations)
- [AMSA NATSAR Manual 2026](https://www.amsa.gov.au/sites/default/files/2026-03/natsar-manual-2026.pdf), marine emergency and safety channels
- [ACMA amateur callsign policy](https://www.acma.gov.au/amateur-radio-call-signs)

The card artwork is an illustrative mock-up, not a photograph or hardware screenshot.

## Changelog

## Airband reference

For listening, not aviation operations. Australian VHF voice uses AM; 50 kHz assignments are usual, with some 25 kHz assignments. 123.450 MHz is designated for remote/oceanic air-to-air use under the conditions described by CASA, not a general local chat channel. 126.700 MHz is used at applicable published non-controlled aerodromes; other sites have specific frequencies. Gliding may use 122.500, 122.700 and 122.900 MHz. The airport directory now contains 60 Australian airports, grouped by traditional VK1–VK8 regions (capital first, then alphabetical). See [airport sources and coverage](AIRPORTS.md). Frequencies are selected VHF AM listening references, not comprehensive or live. Centre/FIA entries may serve a wider area; service hours and sector assignments vary. AWIS may require an activation method, not supported by this reference. The eight previous capital entries are retained. New entries were checked against the text of the ERSA effective 26 November 2026. PDF screenshot checks were not successful; no live NOTAM check is implied.

- [CASA non-controlled aerodrome guidance](https://www.casa.gov.au/resources-and-education/education-and-training/out-n-back/episode-7-golden-rules-radio-calls-and-operations-non-controlled-aerodromes)
- [CASA AC 91-10, section 5](https://www.casa.gov.au/index.php/operations-vicinity-non-controlled-aerodromes)
- [Airservices AIP and current ERSA](https://www.airservicesaustralia.com/aip/aip.asp)
- [YMML ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YMML_26NOV2026.pdf)
- [YSSY ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YSSY_26NOV2026.pdf)
- [YBBN ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YBBN_26NOV2026.pdf)
- [YPPH ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YPPH_26NOV2026.pdf)
- [YPAD ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YPAD_26NOV2026.pdf)
- [YSCB ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YSCB_26NOV2026.pdf)
- [YMHB ERSA, 26 November 2026](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YMHB_26NOV2026.pdf)
- [ADF TERMA, cycle 2612, Darwin chart](https://ais-af.airforce.gov.au/sites/default/files/current-cycle-products/2612%20TERMA%20%28effective%2026%20NOV%2026%29.pdf)

## Release review
See [source notices](SOURCE-NOTICES.md) and [licensing review](LICENSING-REVIEW.md) for attribution and outstanding third-party data permissions.

See [release review tracker](RELEASE-REVIEW.md) for current findings and acceptance criteria.

WIA Technical Advisory Committee band plan, February 2026 pp. 18–21 checked against displayed band facts. The WIA document is CC BY-NC-ND; original code licence does not grant rights to third-party material. Confirm data reuse/attribution with WIA and aviation data providers before stable public release. This build retains condensed factual band summaries rather than distributing source charts. Full independent line-by-line regulatory and data audit remains open; CB/Marine tables retained, with clearer CB telemetry/telecommand and visitor call sign wording. Satellite examples checked against ARISS and AMSAT (17 Dec 2026); no live availability.

### 0.10 — development release candidate
- Read-only reference pages (including CB guide) no longer highlight any row. UP/DOWN move the viewport immediately by one line; F+UP/DOWN moves by a page. Short pages remain static and scrolling at a boundary does not redraw.
- Selectable menus, channel and airport directories retain their highlights; warning colours, frequency colours, parent selection, MENU/EXIT actions and reference data unchanged.
- CB guide footer indicates F+UP/DN and MENU/EXIT.
- Host suite expanded for viewport bounds, highlight rendering and idle redraw checks. The expanded host suite passed on the maintainer's Mac after the Clang About-version correction; all 12 focused v0.10 hardware checks were subsequently reported passed by the maintainer. The builder reported a successful 33,032-byte transfer.
- Version 0.10 uses the firmware's two-component major/minor version format (rather than 0.9.1).

### 0.9 — development release candidate
- Refine CB, marine, APRS, callsign, and airband wording based on the recorded audit; all numeric frequency values retained.
- Consistent cancellation of unfinished CB and marine numeric entry, CB invalid-number feedback and CB guide state reset.
- Add count assertions to the host suite, invalid-input/direction checks and a deterministic 20,000-key mixed navigation test.
- No new sections or source substitutions. At the v0.9 validation stage, source permissions, current-cycle Kingscote evidence and target size measurement remained outstanding; the subsequent v0.10 transfer and Kingscote source check are now recorded in the release tracker. All 22 hardware checklist items, including successful build and installation, were reported passed by the maintainer on 22 December 2026. The v0.9 host suite passed on the maintainer's Mac, including all 20,000 mixed key events.

### 0.8 — development preview
- All 60 airport entries numbered consistently from 01 within each VK region.
- Two-digit entry opens any airport, including 10–13; the footer shows the valid range and pending entry.
- Invalid numbers do not change selection; EXIT cancels incomplete entry, and navigation remains available.
- Shortened three directory labels to fit the display; airport names on frequency pages and all frequency data remain unchanged.
- Extended host regression tests to cover every airport shortcut, invalid numbers and cancellation. Installation and hardware checklist reported successful on 22 December 2026; the host C regression suite compiled and passed on Leo’s Mac on 22 December 2026.

### 0.7 — development preview
- 60 airports in VK1–VK8 region order; capital first, then alphabetical.
- Scrollable airport lists, numeric shortcuts, page scrolling, EXIT restores parent selection.
- Selected VHF AM frequencies checked against current ERSA for 52 additions; retained eight capital entries.
- Host tests extended to visit all airports; installation and directory operation reported working on hardware. Inconsistent numbering identified.

### 0.6 — development preview
- Four submenus each for 2m, 70cm and APRS; individual ISS, SO-50, AO-123, CAS-3H and AO-91 pages.
- Eight capital-city airport references; short headers and local numeric shortcuts.
- EXIT backs out one level, including CB guide and marine details. MENU on leaf pages stays inert.
- Expanded display and navigation tests. Firmware/hardware validation pending.

### 0.5 — development preview
- MENU no longer returns to the main index from ordinary read-only reference pages.
- Put practical 2m/70cm activity frequencies first; group band segments, repeater offsets and regulatory notes. Muted headings and preserve important warnings.
- Split airband into common frequencies, an example airport and radio terms; correct frequency-spacing description and remote air-to-air context.
- Hardware rendering and MENU/F+UP/DOWN behavior confirmed 22 December 2026.

### 0.4 — development preview
- Highlighted reference rows and scrollable ten-section index; 0 opens About.
- F then UP/DOWN page direction corrected to match native firmware dispatch; plain * moves forward.
- Expanded WIA band segment summaries, APRS conventions, call areas, airband, satellite and phonetic references.
- Marine paired digital wording, brighter footer and no scroll hints on static pages. CB and marine tables retained after source review.
- Host tests updated; compilation and hardware validation pending.

### 0.3 — development preview
- Marine directory: all 74 allocation rows, separate ship TX/RX, selected-channel details, numeric jump, future ASM labels.
- Frequency-only cyan, consistent warnings, shorter CB guide, page scrolling, footer spacing and simplified About.
- Host tests expanded; browser compilation and basic hardware rendering confirmed. F-key page shortcut issue found; full device tests not complete.

### 0.2 — development preview
- Blue selection bar, shorter footer, vertical scrollbar, colour-coded text and EXIT-to-index navigation.
- Full UHF CB directory with exact four-decimal MHz, use labels, selected-channel details, guide and direct keypad entry.
- Browser compilation, update, displayed directory, EXIT and direct CB entry (04 and 40) confirmed by VK3LEO on 22 December 2026.

### 0.1 — development preview
- Seven sections, compact 21-character rows, scroll indicator and direct keypad navigation.
- Host navigation and text bounds tests; browser build and basic hardware rendering confirmed by VK3LEO on 22 December 2026; full validation not completed.

### 0.11 — review candidate

- About and Web Apps Manager presentation refined; data and functionality unchanged.
- Host tests and 12/12 focused hardware checks passed on firmware 1.0.27. Transfer: 33,064 bytes.
- See the [v0.11 validation record](RELEASE-REVIEW.md#v011-review-candidate--26-december-2026).

### 0.12 — visual polish

- Consistent positive/negative offset colours; green phonetic and aviation abbreviations; muted source dates and missing marine frequencies; yellow safety notes and red invalid-entry feedback. Clarified marine duplex wording without changing allocations.
- 16 targeted colour checks and full host regression suite passed. Maintainer hardware checks: 17/17 on firmware 1.0.27. Transfer: 33,536 bytes.

### 0.13 — final pre-v1.0 review candidate

- Green VK prefixes, airport-region and ICAO identifiers; white-on-blue selected rows; cyan EME/WSPR frequency ranges; muted call-area heading. No frequency, allocation or navigation changes.
- 31 targeted colour checks and full host regression suite passed. Maintainer hardware checks: 12/12 on firmware 1.0.27. Transfer: 33,952 bytes.
- Feature freeze pending data permissions, remaining review gates and owner approval. See the [v0.13 validation record](RELEASE-REVIEW.md#v013-review-candidate--26-december-2026).
