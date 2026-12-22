# VK HAM REF — v1.0 release review

Opened 22 December 2026 against v0.8, commit `37c5fae15a05ca3d574e9ceceed9eabd36ceb142`.

## Scope and status

- Hardware: VK3LEO reported the seven-item v0.8 checklist successful on the NRFB Mini. This is a user-reported result, not an independent lab certification.
- Feature freeze: no new sections planned for v0.9; only verified data corrections, bugs, documentation and release checks.
- Code: initial review of navigation and display routines and existing host regression harness completed. No independent execution result yet. Run `sh tests/run.sh` in a checkout with a C compiler and verify actual firmware build and app size. Host tests use a stub API and cannot establish firmware ABI compatibility.
- Repository: already publicly accessible, including dev. Do not promote as stable or advertise broadly until source permissions and data accuracy have been addressed. Review current visibility with the owner separately.

## First data review

| Area | Result | Remaining |
| --- | --- | --- |
| 2m and 70cm | Compared v0.8 activity frequencies, segment boundaries and common shifts against WIA February 2026 pages 18–21, including rendered pages. No numerical discrepancies identified in this pass. | Review wording, priority, bandwidth and shared-use caveats. Confirm reuse permission. |
| UHF CB | Reviewed channel raster formula and restrictions against ACMA guidance. | Independent exhaustive comparison with current legislative schedule, including nominal guard positions and power conditions. |
| APRS | SSID conventions compared against the APRS recommendations; selected gateway symbol convention checked. | Check all symbols and path guidance, and attribution/reuse. |
| Satellites | Listed ISS and FM satellite frequencies compared with ARISS and AMSAT, updated 17 December 2026. | Recheck near release; distinguish reference frequencies from live availability. |
| Marine | Source and table structure identified. | Independently compare all 74 rows, future ASM dates and direction-specific labels. |
| Callsigns and phonetic alphabet | Callsign policy source identified. | Verify every entry and official spelling. |
| Airband | 60-airport directory and source cycle recorded in AIRPORTS.md. | Independently recheck every frequency and service label, permissions and update policy. |

## Data rights — release gate

Original software is MIT licensed. That does not automatically license third-party content.

- [WIA February 2026 plan](https://www.wia.org.au/members/bandplans/data/documents/WIA%20Australian%20Band%20Plan%202026.pdf): the document is CC BY-NC-ND 4.0 unless otherwise noted. It asks for permission for adaptation and specified attribution to the WIA Technical Advisory Committee. Clarify whether the condensed band tables and wording may be redistributed in an open-source app. Individual factual frequencies are distinct from protected selection, arrangement or text.
- [Airservices AIP conditions](https://www.airservicesaustralia.com/aip/aip.asp) and [copyright licensing process](https://www.airservicesaustralia.com/industry-info/aeronautical-information-management/electronic-data/copyright-licence-request-process/): seek clarification about redistribution of the selected ERSA data; published licensing process lists a minimum A$355 fee where a licence is granted. Do not assume permission or incur costs without owner approval. A free listening-only project is not automatically exempt.
- [ACMA copyright notice](https://www.acma.gov.au/copyright-notice): generally CC BY 4.0 with exceptions. Add the requested attribution and identify third-party exceptions.
- Potential alternatives for airband: [OurAirports](https://ourairports.com/data/) states its data is public domain but gives no accuracy assurance; [ACMA RRL download terms](https://www.acma.gov.au/radiocomms-licence-data) permit certain adaptations and distribution subject to conditions. Assess coverage, provenance and terms before independently rebuilding any data. Neither has been adopted.
- Review Defence and remaining APRS/satellite source terms.

No permissions have been obtained. This tracker is an engineering review, not legal advice or a conclusion about infringement.

## Acceptance criteria

- [x] Feature-complete v0.8 and user-reported hardware checks.
- [ ] Full independently documented reference data audit.
- [ ] Resolve source reuse/attribution and current public dev exposure.
- [ ] Run host tests and record actual compiler results.
- [ ] Check firmware build, app size and compatible hardware.
- [ ] Final README, licence/attribution and genuine hardware photos approved.
- [ ] v0.9 release candidate tested on hardware.
- [ ] Owner approval to merge dev into main and publish v1.0.

No app code or version change in this review.
