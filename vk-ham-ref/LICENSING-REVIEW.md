# VK HAM REF — licensing review and decision path

22 December 2026. Original code remains MIT. This is a project risk assessment, not legal advice.

Australian copyright distinguishes facts from their original expression and potentially protected compilations. See [Attorney-General copyright basics](https://www.ag.gov.au/rights-and-protections/copyright/copyright-basics) and [Business Queensland copyright guidance](https://www.business.qld.gov.au/running-business/risk/ip/types/copyright/defined). Independently arranged numerical frequencies are not automatically protected as facts, but that does not conclusively resolve substantial-part copying, protected descriptions, or source access conditions. Free and open source does not itself provide an exemption.

## Permission enquiry status — 26 December 2026

| Organisation | Status |
| --- | --- |
| WIA | Enquiry reported sent by VK3LEO on 22 December 2026; office closure auto-reply received; substantive response not confirmed. |
| Airservices Australia | Enquiry reported sent by VK3LEO on 22 December 2026; substantive response not confirmed. |
| Defence / other sources | Separate rights review outstanding; no new permission confirmed. |

Reviewer overview pages: [WIA](WIA-REVIEW.md) and [Airservices Australia](AIRSERVICES-REVIEW.md). Detailed screenshots are held separately for direct review. Both original enquiry messages contain the existing `tree/dev` URL, which now links to the updated reviewer pages. No supplementary email is needed solely for this update; detailed packs have not been confirmed sent. No fee, licence grant or approval to release is recorded. Historical notes below describe status at their respective review stages, before the enquiries were sent.

## Findings

| Source | Status | Action |
| --- | --- | --- |
| ACMA website / Federal Register of Legislation | CC BY 4.0 generally, subject to exceptions | Attribution added in SOURCE-NOTICES.md; check exceptions |
| WIA 2026 plan | CC BY-NC-ND; written permission for adaptation | Ask Secretary via national office; CC TAC |
| Airservices AIP/ERSA/DAP | Restricted use terms, subject to Copyright Act | Ask whether independently arranged factual frequency extract requires permission, and whether no-fee redistribution is available |
| Defence AIS-AF | Restrictive product terms | Clarify separately or independently source affected entries |
| APRS / ARISS / AMSAT | No blanket grant established for selected material; AMSAT publishes restrictive terms | Keep factual identifiers separate from protected expression; review and seek clarification as appropriate |
| OurAirports | Public-domain declaration, no accuracy warranty | Compare coverage; do not relabel existing ERSA-derived data as open data |
| ACMA RRL | Specific derivative distribution licence | Evaluate coverage, provenance, attribution and privacy conditions |

[Source notices](SOURCE-NOTICES.md) record actual attribution and source links. Airservices' published [licensing process](https://www.airservicesaustralia.com/industry-info/aeronautical-information-management/electronic-data/copyright-licence-request-process/) lists a minimum A$355 including GST for granted licences; no fee or agreement is authorised by this review. Ask for clarification before a formal application. The request should disclose that the development repository is already accessible, that the software is free and that MIT permits commercial downstream reuse of original code; any permission must specify the permitted data distribution separately.

## Preferred no-cost path

1. Seek WIA clarification or written permission for the condensed 2m/70cm reference and downstream distribution. If restricted, separate protected content from MIT code or replace it with independently sourced lawful data; do not claim a fully MIT data licence if restrictions remain.
2. Compare the public-domain-declared OurAirports frequency dataset with the current directory, then assess ACMA RRL for gaps. Verify service types and provenance independently. Do not silently substitute outdated or incomplete rows. If sufficiently supported, rebuild the relevant data from the permitted sources, record the actual derivation, and keep previous sources only as accuracy evidence where appropriate.
3. Seek Airservices clarification on the existing factual selection and any remaining gaps; do not pay for a licence without owner approval. If terms cannot be resolved, hold the affected directory from public release rather than imply a source change cures previous distribution.
4. Resolve Defence and other source questions, then implement the v0.9 corrections and re-test. Keep main unchanged.

## Coverage preflight

From the repository root, run:

```sh
python3 tests/compare_ourairports.py
```

The helper downloads the published OurAirports frequency CSV, compares numeric MHz values for the 60 airport identifiers in the current C source and reports matches, unmatched rows, and the dataset's service types. It does not edit source, publish data or prove equivalence of service types. A local CSV can be supplied with --csv. Coverage helper successfully executed by VK3LEO on macOS on 22 December 2026; see the result below.

## Permission enquiry contacts

- WIA Secretary, via nationaloffice@wia.org.au; technical committee tac@wia.org.au ([office](https://www.wia.org.au/joinwia/wia/contact/), [TAC](https://www.wia.org.au/members/tac/consultation/)).
- Airservices Australia: data.airservices@airservicesaustralia.com ([licensing page](https://www.airservicesaustralia.com/industry-info/aeronautical-information-management/electronic-data/copyright-licence-request-process/)).
- Defence AIS-AF: [contact and terms](https://ais-af.airforce.gov.au/terms-conditions).

At this earlier review stage, no enquiries had been sent, no permission received, no fee paid, no source substituted and no stable release published. See the current status above.

## OurAirports coverage result — 22 December 2026

Source: https://davidmegginson.github.io/ourairports-data/airport-frequencies.csv

CSV SHA-256: `8e46214e41e972c0d3df9975432083c1a3c3b5477dbbe95b94010a4a26846fd6` (as printed by user-run helper).

| Measure | Result |
| --- | ---: |
| Numeric matches | 180 / 262 (68.7%) |
| Missing frequency rows | 82 (31.3%) |
| Complete numeric airport profiles | 13 / 60 |
| Partial profiles | 45 / 60 |
| Zero matching profiles | 2 / 60 |

Zero-match profiles: YSWS (8 entries) and YMTG (4 entries). Sydney YSSY matches 4/10; Cairns YBCS 3/6; Melbourne YMML 7/7. The two Kingscote rows match numerically, but this does not resolve the current official source evidence gap. Missing rows include 18 ATIS, 13 AWIS and seven CTAF labels. Matching frequencies do not establish matching service types: e.g. YBRM 126.000 has CTAF rather than the app's TOWER label in the comparison. No source replacement or removal is justified by this result alone.

Decision: OurAirports is inadequate as the sole replacement source for the current feature set. Prefer a no-fee Airservices clarification/permission enquiry and WIA clarification before investing in a large ACMA RRL extraction. RRL is a possible supplementary source; its current terms allow derivative distribution subject to conditions including required attribution and exclusion of natural-person client information. Assignments must be tied to the correct site and service; numeric matches alone are insufficient. The RRL has not been downloaded or assessed for coverage. Do not relabel existing data or assume permissions. At this preflight stage, no external enquiries had been sent and no app code had changed.
