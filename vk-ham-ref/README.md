# VK HAM REF 0.5

Offline, display-only Australian quick reference for the UV-5R Mini. Designed for system 1.0.26, with no tuning, transmission, memory programming or persistent storage in the app. The radio's ordinary PTT behavior is still controlled by firmware; this is not a TX lock.

## Controls

- UP/DOWN: choose a section or scroll one line.
- MENU: open selected section or airband submenu; in UHF CB toggle list and guide; in marine open selected channel info or confirm numeric entry. No action on ordinary reference rows.
- 1–9: open sections directly; 0 opens About. Numeric shortcuts are disabled in the CB and marine directories and airband reference pages. Airband's submenu uses 1–3 locally.
- CB list: UP/DOWN select a channel, F then UP/DOWN jump seven channels, enter two digits (01–80) to jump directly.
- Marine list: UP/DOWN select, F then UP/DOWN jump six rows, type a two- or four-digit numeric channel and press MENU to select. AIS/ASM labels are reached by scrolling. MENU without digits opens details; MENU again returns to list.
- Reference pages: UP/DOWN move the highlight; tap # (F), then UP for previous page or DOWN for next page. A plain * also moves forward a page because firmware sends the same app key code as F then DOWN. About is static.
- EXIT: back one level. Airband reference pages return to the airband menu; other sections return to the main index; EXIT from the main index leaves the app.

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

For listening, not aviation operations. Australian VHF voice uses AM; 50 kHz assignments are usual, with some 25 kHz assignments. 123.450 MHz is designated for remote/oceanic air-to-air use under the conditions described by CASA, not a general local chat channel. 126.700 MHz is used at applicable published non-controlled aerodromes; other sites have specific frequencies. Gliding may use 122.500, 122.700 and 122.900 MHz. The airport example is Melbourne YMML only, based on the ERSA effective 26 November 2026. It is illustrative, not a national airport directory or live operational data.

- [CASA non-controlled aerodrome guidance](https://www.casa.gov.au/resources-and-education/education-and-training/out-n-back/episode-7-golden-rules-radio-calls-and-operations-non-controlled-aerodromes)
- [CASA AC 91-10, section 5](https://www.casa.gov.au/index.php/operations-vicinity-non-controlled-aerodromes)
- [Airservices AIP and current ERSA](https://www.airservicesaustralia.com/aip/aip.asp)
- [YMML ERSA, 26 November 2026, p. 4](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YMML_26NOV2026.pdf)

### 0.5 — development preview
- MENU no longer returns to the main index from ordinary read-only reference pages.
- Put practical 2m/70cm activity frequencies first; group band segments, repeater offsets and regulatory notes. Muted headings and preserve important warnings.
- Split airband into common frequencies, an example airport and radio terms; correct frequency-spacing description and remote air-to-air context.
- Updated host tests; actual compilation and hardware testing pending.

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
