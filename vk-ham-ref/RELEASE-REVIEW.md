# VK HAM REF — v1.0 release review

Opened 22 December 2026 against v0.8, commit `37c5fae15a05ca3d574e9ceceed9eabd36ceb142`.

Current status: v0.13 hardware validation complete; data permissions and stable release gates remain open. See the [latest validation record](#v013-review-candidate--26-december-2026) and [permission enquiry status](LICENSING-REVIEW.md#permission-enquiry-status--26-december-2026). Earlier entries are historical.

## Scope and status

- Hardware: VK3LEO reported the seven-item v0.8 checklist successful on the NRFB Mini. This is a user-reported result, not an independent lab certification.
- Feature freeze: no new sections planned for v0.9; only verified data corrections, bugs, documentation and release checks.
- Code: initial review of navigation and display routines and existing host regression harness completed. Host C regression suite compiled and passed on Leo’s Mac on 22 December 2026 using `sh tests/run.sh`. Actual vendor build size still needs recording. Host tests use a stub API and cannot establish firmware ABI compatibility.
- Repository: already publicly accessible, including dev. Do not promote as stable or advertise broadly until source permissions and data accuracy have been addressed. Review current visibility with the owner separately.

## First data review

| Area | Result | Remaining |
| --- | --- | --- |
| 2m and 70cm | Compared v0.8 activity frequencies, segment boundaries and common shifts against WIA February 2026 pages 18–21, including rendered pages. No numerical discrepancies identified in this pass. | Review wording, priority, bandwidth and shared-use caveats. Confirm reuse permission. |
| UHF CB | Independently compared all 77 authorised channel/frequency pairs with Schedule 1 items 5 and 6 of the 25 July 2026 compilation; zero mismatches. Positions 61–63 correctly excluded from authorisation. Core repeater, emergency, telemetry and voice power labels reviewed. | Improve emergency monitoring warning, distinguish nominal guard centres and explicitly label repeater shift from the user perspective in v0.9. |
| APRS | All 16 SSIDs (including grouped -1 to -4), eight displayed symbol codes and Australian mobile/fixed path examples reviewed; no code or numerical discrepancies in those items. | Clarify powerboat symbol, regional path caveat and RF vs internet SSID scope; frequency review relies on previous WIA comparison. Confirm reuse/attribution. |
| Satellites | Rechecked all five displayed satellite profiles against ARISS and AMSAT list dated 17 December 2026; frequency pairs, tones and SO-50 timer match. | Keep dated status warning; recheck near release and review permissions. |
| Marine | All 74 rows independently compared with ACMA HTML allocation table; zero discrepancies in channel IDs, ship/coast frequencies (including blank directions), and allocation categories. ASM1/ASM2 years match. | Improve selected descriptions and digital/direction labels; statutory cross-check, attribution and final hardware tests remain. |
| Callsigns and phonetic alphabet | Traditional VK0–VK9 regions, five-year reconfirmation and 12-month assignments verified; all 26 phonetic words checked against ACMA and ICAO spelling guidance. | Clarify VK9 islands and visitor context; document spelling convention. |
| Airband | All 60 profiles / 262 selected rows match recorded official current-cycle references; Kingscote's final two rows visually confirmed using the maintainer-supplied DAP chart. | Screenshot limitations elsewhere, terminology caveats and source permissions. See [airport audit](AIRPORT-AUDIT.md). |

## Data rights — release gate

See [SOURCE-NOTICES.md](SOURCE-NOTICES.md) and [LICENSING-REVIEW.md](LICENSING-REVIEW.md) for attribution, decision path and an open-data coverage comparison helper. No third-party permission has been obtained.

Original software is MIT licensed. That does not automatically license third-party content.

- [WIA February 2026 plan](https://www.wia.org.au/members/bandplans/data/documents/WIA%20Australian%20Band%20Plan%202026.pdf): the document is CC BY-NC-ND 4.0 unless otherwise noted. It asks for permission for adaptation and specified attribution to the WIA Technical Advisory Committee. Clarify whether the condensed band tables and wording may be redistributed in an open-source app. Individual factual frequencies are distinct from protected selection, arrangement or text.
- [Airservices AIP conditions](https://www.airservicesaustralia.com/aip/aip.asp) and [copyright licensing process](https://www.airservicesaustralia.com/industry-info/aeronautical-information-management/electronic-data/copyright-licence-request-process/): seek clarification about redistribution of the selected ERSA data; published licensing process lists a minimum A$355 fee where a licence is granted. Do not assume permission or incur costs without owner approval. A free listening-only project is not automatically exempt.
- [ACMA copyright notice](https://www.acma.gov.au/copyright-notice): generally CC BY 4.0 with exceptions. Add the requested attribution and identify third-party exceptions.
- Potential alternatives for airband: [OurAirports](https://ourairports.com/data/) states its data is public domain but gives no accuracy assurance; [ACMA RRL download terms](https://www.acma.gov.au/radiocomms-licence-data) permit certain adaptations and distribution subject to conditions. Assess coverage, provenance and terms before independently rebuilding any data. Neither has been adopted.
- Review Defence and remaining APRS/satellite source terms.

No permissions have been obtained. This tracker is an engineering review, not legal advice or a conclusion about infringement.

## Acceptance criteria

- [x] Feature-complete v0.8 and user-reported hardware checks.
- [x] Complete selected airport frequency primary-source audit (60 profiles / 262 rows; Kingscote closed).
- [ ] Resolve remaining reference wording/statutory caveats documented in the audit.
- [x] Static code and memory efficiency review ([report](CODE-REVIEW.md)); target image, RAM and stack measurement remain open.
- [ ] Resolve source reuse/attribution and current public dev exposure.
- [x] Run host tests and record actual compiler results (v0.8, v0.9 and v0.10, macOS).
- [x] Build and install v0.9 on the maintainer's radio (user-reported).
- [x] Record v0.10 builder-reported transfer size: 33,032 bytes; compare with documented 48 KiB big-slot capacity.
- [ ] Confirm exact firmware/layout and hardware details; raw image breakdown and RAM/stack use not measured; broader compatibility untested.
- [x] Complete focused v0.10 hardware UI checklist (12/12 maintainer-reported passes).
- [ ] Final README, licence/attribution and genuine hardware photos approved (v0.11 materials prepared; final approval pending).
- [x] v0.9 release candidate tested on hardware (22/22 user-reported passes).
- [ ] Owner approval to merge dev into main and publish v1.0.

No app code or version change in this review.

## v0.8 host regression result — 22 December 2026

User-provided Terminal output following a fresh dev clone and `sh tests/run.sh`:

```
PASS: nested menus, 60 airports and two-digit shortcuts, all leaf screens, 80 CB positions, 74 marine rows, navigation and display bounds
```

The compiler completed with the script's C11, Wall, Wextra, Werror and pedantic options. Compiler version and vendor binary size were not reported. These tests validate code behaviour against the stub API, not the legal correctness of the embedded reference data.

## UHF CB audit — 22 December 2026

Sources: [Class licence compilation, 25 July 2026](https://www.legislation.gov.au/F2025L01088/2026-07-25/2026-07-25/text/original/epub/OEBPS/document_1/document_1.html), Schedule 1 items 5 and 6, sections 6–8; [ACMA guidance](https://www.acma.gov.au/licences/citizen-band-radio-stations-class-licence); [July variation](https://www.acma.gov.au/consultations/2026-04/variation-cb-class-licence).

Compared a separate transcription of 77 official frequency/channel pairs against the source raster formula, with zero mismatches. The three nominal guard centres 61–63 are not allocated CB channels; the app correctly marks no TX. All 16 repeater pairs have a 750 kHz separation; inputs are higher than outputs. 5/35 are reserved for emergency purposes; initiating audio tones are prohibited. 22/23 are telemetry/telecommand only with separate technical limits. Channel 11 is a customary calling channel after the July variation, not a mandatory designation. The app's 5 W voice summary agrees with the schedule. Road and convoy uses are conventions, not exclusive allocations.

Proposed v0.9 refinements: add a clear emergency-services-not-monitoring warning, use explicit nominal/unallocated wording for guard positions and clarify duplex shift labels. Consider mentioning the separate data limits (5 W transmitter, 8.3 W EIRP, duty cycle 1/360) and narrowband voice requirements as space permits. No code changes yet. This is a reference review, not equipment compliance certification.


## Independent reference audit — 22 December 2026 (pass 2)

### Marine VHF

Source: [ACMA VHF maritime mobile band allocations](https://www.acma.gov.au/vhf-maritime-mobile-band-channel-allocations), including direction-specific blanks and footnotes; [ACMA operating guidance](https://www.acma.gov.au/marine-radio-protocols-and-procedures).

Independent transcription of the published channel IDs, ship and coast carrier frequencies and categories was compared programmatically with the v0.8 C table. All 74 rows match. The result includes the split four-digit channels, AIS and the two future ASM entries (2027 and 2028). It does not establish radio compliance or permission to transmit. Ship-only voice rows can be monitored at the ship carrier; blank digital directions should remain explicitly unlisted rather than implying a voice simplex channel.

Proposed wording fixes for v0.9:
- Channel 70: identify DSC as including distress and safety, and retain no-voice warning.
- Channel 67: describe its supplementary role rather than implying it is only a backup.
- Channels 75/76: use navigation-related communications, max 1 W, rather than a voice-only description.
- In one-direction and paired digital rows, clarify that the displayed carriers are allocation references, not available voice channels. Retain ASM dates and avoid implying the future modes are already authorised in 2026.

### APRS / packet

Sources: [APRS SSID recommendations](https://www.aprs.org/aprs11/SSIDs.txt), [APRS symbol reference](https://www.aprs.org/symbols/symbolsX.txt), [South Australian APRS network guidance](https://www.scarc.org.au/articles/south-australian-aprs-network-settings.html).

All 16 RF SSID values, represented by 13 rows including the grouped 1–4 range, correspond to the recommendations. All eight displayed symbol identifiers match the reference (including the R overlay on the alternate gateway symbol for an RX-only iGate). The two-hop mobile and one-hop fixed path examples agree with Australian guidance; regional recommendations may differ. The /s label could be more specific (powered boat). Clarify that RF SSIDs 0–15 are conventions, not mandatory station classifications or symbol selectors. No path or symbol values need changing. Prior WIA frequency review remains the frequency evidence.

### Satellites

Sources: [ARISS frequency reference](https://www.ariss.org/contact-the-iss.html), [AMSAT FM satellite list](https://www.amsat.org/live-fm-satellites/) updated 17 December 2026.

ISS crew, cross-band repeater, VHF/UHF packet and SSTV references agree, including the Australian ITU Region 3 voice uplink. SO-50, AO-123, CAS-3H and AO-91 pairs match; listed access tones, SO-50 timer and eclipse caveat match. This is a dated frequency review, not a claim that each satellite is currently usable. No numeric corrections identified.

### Callsigns and phonetics

Sources: [ACMA call sign assignment](https://www.acma.gov.au/amateur-radio-call-signs), [ACMA visitors](https://www.acma.gov.au/overseas-amateurs-visiting-australia), [traditional VK region table](https://vkradioamateurs.org/whats-in-a-callsign/), [ACMA operating procedures](https://www.acma.gov.au/amateur-radio-operating-procedures), [ICAO spelling alphabet history](https://www.icao.int/sites/default/files/postalhistory/annex_10_aeronautical_telecommunications.htm).

VK region and assignment-period summaries agree. The traditional region is not proof of the operator's physical location. VK9 also covers eligible Australian islands, not only external territories; add wording and retain the ACMA visitor reference. Compared all 26 codewords with ACMA's table: the only textual difference was JULIETT versus ACMA's JULIET. ICAO explicitly uses JULIETT; retain that spelling, along with ALFA. WHISKY follows the Australian ACMA table; some international references use WHISKEY. No phonetic codeword change is required for this Australian amateur-radio reference.

### Airport audit — first eight profiles

All displayed frequencies and their main service labels in these profiles matched the ERSA effective 26 November 2026. This checks the selected entries only, not every available service, operating hour, sector, or NOTAM.

| Airport | Rows | Source page | Visual check |
| --- | ---: | --- | --- |
| YMML | 7 | [FAC 4](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YMML_26NOV2026.pdf) | Text only; screenshot failed |
| YSSY | 10 | [FAC 4](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YSSY_26NOV2026.pdf) | Text only; screenshot failed |
| YBBN | 12 | [FAC 3](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YBBN_26NOV2026.pdf) | Rendered and checked |
| YPPH | 8 | [FAC 3](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YPPH_26NOV2026.pdf) | Text only; screenshot failed |
| YPAD | 7 | [FAC 2](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YPAD_26NOV2026.pdf) | Text only; screenshot failed |
| YSCB | 5 | [FAC 5](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YSCB_26NOV2026.pdf) | Rendered and checked |
| YMHB | 4 | [FAC 2](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YMHB_26NOV2026.pdf) | Text only; screenshot failed |
| YBWW | 3 | [FAC 2](https://www.airservicesaustralia.com/aip/current/ersa/FAC_YBWW_26NOV2026.pdf) | Rendered and checked |

Total: 56 selected rows across eight profiles, zero discrepancies. YPPD document fetch failed and was not counted. Remaining 52 profiles still require this independent pass; no NOTAM review has been performed. Airport entries are listening references, not a navigation or flight guide.

No application code changed; wording changes are staged as review findings for a later release-candidate commit. Source rights remain unresolved.


## Audit pass 3 and final static code review — 22 December 2026

- [Airport audit](AIRPORT-AUDIT.md): remaining 52 airport profiles, 206 rows reviewed. All 60 profiles and 262 displayed rows now compared; no numeric corrections identified. Kingscote remains corroborated rather than independently confirmed from the November official frequency cells. Port Hedland verified using its official DAP chart; Darwin using Defence TERMA 2612. Some PDF screenshots failed, as documented.
- [Code and memory review](CODE-REVIEW.md): static inspection complete; no critical defects identified. All 830 reference strings fit the 20-character design limit. Small defensive fixes and expanded tests recommended; no compression rewrite justified without measured target size. Existing user-run host test and hardware evidence retained. Actual target binary, stack and RAM measurement still required.
- No code/version changes. Source rights and final wording review remain release gates before publication.

## Licensing review — 22 December 2026

Added source notices, licensing decision path, and a read-only OurAirports numeric coverage helper. ACMA and legislative attribution recorded; WIA, aviation, Defence and remaining third-party source issues stay open. Live dataset retrieval failed in the execution environment; no coverage result or source substitution is claimed. No permission enquiries sent, no payment or visibility change authorised, and v0.8 code remains unchanged.

## OurAirports coverage preflight — 22 December 2026

User executed the read-only comparison helper successfully on macOS. 180 of 262 numeric rows matched (68.7%); 82 missing. 13 complete numeric profiles, 45 partial and two zero-match profiles (YSWS and YMTG). OurAirports alone would materially reduce coverage, and numeric matches do not establish service equivalence or provenance. See [licensing review](LICENSING-REVIEW.md) for dataset hash and findings. Recommend seeking source permissions before undertaking a more complex ACMA RRL coverage assessment. No permissions obtained, no enquiries sent, no app code changed.

## v0.9 development release candidate — 22 December 2026

Implemented consolidated wording and defensive input refinements. All 262 airport numeric frequencies, 74 marine allocation rows and CB raster retained; no alternative source substituted. New host tests include compile-time count checks, invalid CB entry, partial-entry cancellation, marine direction checks and 20,000 deterministic mixed key events. Static source comparisons and reference text lengths checked; new suite and target build not yet executed. No permission enquiries sent or licence granted. Do not merge to main or promote as stable until release gates are resolved.

## v0.9 host regression result — 22 December 2026

Maintainer-provided Terminal output after fast-forwarding to `b6fe40edc016bb4362536c1fe566583d92ef937a` and running `sh tests/run.sh`:

```
PASS: nested menus, 60 airports and two-digit shortcuts, all leaf screens, 80 CB positions, 74 marine rows, navigation, display bounds and 20000 mixed keys
```

Strict C11 host compilation and the expanded suite passed. This is a user-run host test against the API stub, not a new firmware build or sanitizer run. Next gate: official builder compilation, hardware regression checklist and target image size recording. Source permissions and other documented release gates remain open. No application files modified by this documentation update.

## v0.9 hardware regression result — 22 December 2026

Maintainer reported **22/22 passed** on the v0.9 development release candidate (application code at `b6fe40edc016bb4362536c1fe566583d92ef937a`).

| Check | Result |
| --- | --- |
| Build and install v0.9 | PASS |
| About displays v0.9 | PASS |
| App opens and exits normally | PASS |
| 2M and 70CM | PASS |
| UHF CB | PASS |
| APRS / Packet | PASS |
| Marine VHF | PASS |
| VK callsign regions | PASS |
| Airband and airport directory | PASS |
| Satellites | PASS |
| Phonetic alphabet | PASS |
| CB 99 displays INVALID CHANNEL | PASS |
| CB single-digit entry then EXIT cancels | PASS |
| Marine single-digit entry then EXIT cancels | PASS |
| CB guide MENU returns to channel list | PASS |
| Marine CH70 updated DSC description | PASS |
| Queensland airport 13 direct entry | PASS |
| Port Hedland updated AFIS/CTAF description | PASS |
| Rapid scrolling and page jumps | PASS |
| Repeated section entry and exit | PASS |
| No text clipping or display corruption | PASS |
| Normal radio operation after exiting | PASS |

This records the maintainer's hardware report, not an independently observed test or a guarantee of compatibility with other variants. Actual compiled size and peak memory use were not supplied. No application code, data, manifest or release version changed. Data permissions, Kingscote current-cycle primary-source confirmation, documentation/photos and approval to publish remain open. Do not merge to main or publish a stable release yet.

## v0.10 read-only UI refinement — 22 December 2026

Hardware photographs provided by VK3LEO show the v0.9 CB guide selection highlight obscuring warning text, the About page confirming 0.9, and the firmware app menu reporting +32K for VK HAM REF. The displayed value is rounded and is not a RAM or peak stack measurement. Exact target binary size remains open.

Implemented direct viewport scrolling across read-only pages, removed their selection state, preserved highlights on actionable lists, retained warning colours and original data. Upstream app compiler uses two-component version encoding, so incremented minor version to 0.10 instead of 0.9.1 (see [version parser](https://github.com/MegaTheLEGEND/Open-UV5R-Mini/blob/main/web/lib/userapp.js)). Static comparison confirms all reference data and menu tables unchanged except the About version display. Expanded host tests check row highlights, direct scrolling and no redraw at boundaries. New host and hardware checks pending; v0.9 passes remain historical. No photos uploaded in this commit, no change to main, and permissions remain open.

## v0.10 Clang build correction

Maintainer's macOS host compile at `2767175ceb77af9102769778df91dd6fdf675f87` stopped at the About array with `-Werror,-Wstring-concatenation`. The adjacent string literals were intentional; parentheses around the concatenation make that explicit without changing the displayed version or any runtime behavior. A standalone reproduction of the corrected expression compiled and ran successfully using Clang 17 with C11, -Wall, -Wextra, -Werror, -pedantic and -Wstring-concatenation. The complete application suite could not be rerun in the assistant environment (GitHub DNS unavailable) and remains pending on the maintainer's Mac. Kept version 0.10 because the maintainer has not yet installed this candidate. No reference data, tests or warning flags changed.

## v0.10 host regression result

Maintainer reported a successful `sh tests/run.sh` after fast-forwarding to `0ee822cfddddd5443fc400bf3110de222355816f`:

```
PASS: nested menus, 60 airports and two-digit shortcuts, all leaf screens, 80 CB positions, 74 marine rows, navigation, direct reference scrolling, highlight rules, display bounds and 20000 mixed keys
```

Strict C11 compilation and the full host suite passed, including the new direct-scrolling and highlight checks. The earlier Clang diagnostic is resolved. Target build and focused v0.10 hardware regression remain pending; v0.9 hardware results remain historical. No application code, version or reference data changed by this documentation update. Data permissions and other release gates remain open.

## v0.10 build and transfer-size evidence — 22 December 2026

On 22 December 2026, the maintainer supplied a v0.10 Web Apps Manager completion screenshot reading "Done. The radio restarts." and "Sending VK HAM REF: 33032 bytes". This establishes a successful reported transfer of 33,032 bytes (32.26 KiB), consistent with the earlier rounded +32K indicator. Compared with the documented 48 KiB big-slot capacity (49,152 bytes), that transfer length represents 67.20%, leaving a nominal difference of 16,120 bytes (15.74 KiB). This is a transfer-size measurement, not a linker section breakdown or an independent measurement of raw executable size, RAM, peak stack, flash allocation overhead or all available radio storage. The exact firmware/layout identification and wider hardware compatibility remain to be confirmed. The screenshot is not evidence of the remaining focused UI checks.

No application code, manifest or version changed. Screenshot not uploaded to the repository; source permissions and stable release gates remain open.

## v0.10 focused hardware regression result

The maintainer reported **12/12 passed** following the successful v0.10 installation. Application source includes the Clang correction at `0ee822cfddddd5443fc400bf3110de222355816f`.

| Check | Result |
| --- | --- |
| Successfully installs v0.10 | PASS |
| About displays v0.10 | PASS |
| CB Guide has no highlight bar | PASS |
| UP/DOWN immediately scrolls one line | PASS |
| F + UP/DOWN jumps a page | PASS |
| Warning colours remain clearly visible | PASS |
| Short reference pages remain static | PASS |
| Other read-only pages have no highlight | PASS |
| Selectable menus retain highlights | PASS |
| CB and marine directories retain highlights | PASS |
| MENU and EXIT behave correctly | PASS |
| Normal radio operation after exiting | PASS |

The focused regression complements the 22/22 v0.9 hardware report and passing v0.10 host suite. It confirms the reported UI behavior on the maintainer's radio, not independent testing or compatibility across all variants. Freeze v0.10 as the validated development baseline; avoid further functional changes unless a defect or data-rights issue requires them. Remaining gates include source permissions, Kingscote current-cycle primary-source evidence, genuine hardware photos and final documentation, firmware/layout confirmation and owner approval to publish. Exact runtime RAM/stack consumption remains unmeasured. No app code, manifest, version, data or main branch changed.

## Kingscote primary-source closeout — 22 December 2026

The maintainer supplied `KSCGN02-180_26NOV2026.pdf` (SHA-256 `4edf83ce6634c266f178ab9e332beb3ae25b99db2fdbabe22e4d0b79967efad0`). The communication boxes at the top of page 1 were rendered locally and visually checked. The official [DAP 189 index](https://www.airservicesaustralia.com/aip/pending/dap/dap_26NOV2026.htm) lists the [RNP RWY 01 chart](https://www.airservicesaustralia.com/aip/pending/dap/KSCGN02-180_26NOV2026.pdf) as amendment 180, dated 5 September 2024, retained in the 26 November 2026 cycle. The online PDF text omits frequency cells and online screenshot retrieval failed; the local attachment supplies the visual evidence. The two app rows (126.000 CTAF and 123.050 ML CENTRE) match the chart's CTAF+AFRU and FIA Melbourne Centre respectively. The chart also lists weather and lighting frequencies not included in the intentionally selected listening reference. No expansion or code change required. This closes the outstanding Kingscote primary-source check; it is not a NOTAM, service-hours or redistribution-permission review. The PDF itself is not committed.

## v0.11 review candidate — 26 December 2026

Source and manifest commit `38dce60c784d00af02ecde5fb2d6a35a501626f9`. About screen and metadata refined; all reference data and navigation unchanged. Strict host regression suite passed, including 20,000 mixed-key events. Maintainer reported 11/12 focused hardware checks on firmware 1.0.27; the remaining About-screen check was subsequently confirmed from the actual screenshot (all nine rows visible, no clipping). Final result: **12/12 PASS**.

| Evidence | Result |
| --- | --- |
| Build and installation | PASS |
| Web Apps Manager title, placeholder and development warning | PASS |
| About version and nine rows | PASS |
| Main menu, 2m/70cm, CB/marine, airband and scrolling | PASS |
| Normal radio operation after exit | PASS |
| Builder-reported transfer | 33,064 bytes (32 bytes larger than v0.10) |

Nominal 48 KiB slot comparison: 67.3%, 16,088 bytes remaining. This is a transfer-size comparison, not a measurement of allocated flash, RAM or stack. Other hardware variants remain unverified. Actual screenshots are in the [public gallery](SCREENSHOTS.md); detailed WIA and aviation examples are held separately for reviewer use. Visual UI review found no clipping in the supplied captures. Optional cosmetic findings: inconsistent positive/negative repeater-offset colour and ambiguous `DUPLEX / COAST RX` wording. No functional or reference data changes proposed for this documentation pass.

Reviewer pages and user guide are prepared. WIA and Airservices enquiries were reported sent 22 December; see [licensing review](LICENSING-REVIEW.md). No permission is confirmed. Stable release, other source-rights checks, final data/statutory review and owner approval remain open. `main` is unchanged.

## v0.12 visual refinement — 26 December 2026

Source and manifest commit `18996fc6eeaad1385ae1a11b16188a4ad1cc4020`. Full host regression suite and 16 targeted UI colour checks passed. Maintainer reported **17/17 hardware checks passed** on firmware 1.0.27: installation, About readability, signed offsets, source colours, marine wording and missing-frequency colours, three invalid-entry messages, airband terms and safety notes, phonetic letters, selection contrast, read-only scrolling and normal operation after exit. Builder-reported transfer: **33,536 bytes**. Supplied screenshots support the visual changes; no clipping was observed in those captures. Reference data and navigation unchanged.

## v0.13 review candidate — 26 December 2026

Source and manifest commit `6bc58763615531543cbf086119be95a73d5328be`. Full host regression suite passed, including 20,000 mixed-key events, display bounds and 31 targeted colour checks. Maintainer reported **12/12 hardware checks passed** on firmware 1.0.27.

| Hardware check | Result |
| --- | --- |
| Build and install v0.13 | PASS |
| About displays v0.13 | PASS |
| Callsign prefixes green | PASS |
| Airport region identifiers green | PASS |
| Airport directory ICAO codes green | PASS |
| Individual airport profile ICAO codes green | PASS |
| EME/WSPR frequency ranges cyan | PASS |
| Selected airport rows white on blue | PASS |
| No text clipping or alignment issues | PASS |
| Previous v0.12 colours retained | PASS |
| Navigation and scrolling | PASS |
| Normal radio operation after exit | PASS |

The supplied About, callsign, regional and airport directory, Moorabbin profile and operating-note screenshots corroborate the reported visual checks. The successful transfer screenshot reports **33,952 bytes** (416 more than v0.12; 69.1% of a nominal 48 KiB slot, with 15,200 bytes remaining in that comparison). Transfer size is not an allocated-flash, runtime RAM or stack measurement. The host test uses a stub API; other hardware variants are not independently validated.

No reference frequency, allocation, navigation or radio-control changes in v0.12/v0.13. The public gallery has been refreshed with genuine captures, with versions identified; detailed WIA and aviation content screenshots remain separate for direct reviewer use. Original enquiry URLs point to the unchanged dev homepage and reach the updated review pages. No additional correspondence is required solely for this documentation update.

Freeze v0.13 as the pre-v1.0 review candidate, not a stable public release. Permissions, other source-rights questions, final data/statutory review, remaining release gates and owner approval are unresolved. The existing public dev branch does not constitute permission. No change to `main`, MORSE LIGHT or source licensing.
