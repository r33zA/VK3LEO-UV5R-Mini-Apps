# VK HAM REF — licensing review and decision path

22 December 2026. Original code remains MIT. This is a project risk assessment, not legal advice.

Australian copyright distinguishes facts from their original expression and potentially protected compilations. See [Attorney-General copyright basics](https://www.ag.gov.au/rights-and-protections/copyright/copyright-basics) and [Business Queensland copyright guidance](https://www.business.qld.gov.au/running-business/risk/ip/types/copyright/defined). Independently arranged numerical frequencies are not automatically protected as facts, but that does not conclusively resolve substantial-part copying, protected descriptions, or source access conditions. Free and open source does not itself provide an exemption.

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

The helper downloads the published OurAirports frequency CSV, compares numeric MHz values for the 60 airport identifiers in the current C source and reports matches, unmatched rows, and the dataset's service types. It does not edit source, publish data or prove equivalence of service types. A local CSV can be supplied with --csv. No live coverage result yet: the execution environment could not resolve the data download host; the helper itself has not been executed in this environment.

## Permission enquiry contacts

- WIA Secretary, via nationaloffice@wia.org.au; technical committee tac@wia.org.au ([office](https://www.wia.org.au/joinwia/wia/contact/), [TAC](https://www.wia.org.au/members/tac/consultation/)).
- Airservices Australia: data.airservices@airservicesaustralia.com ([licensing page](https://www.airservicesaustralia.com/industry-info/aeronautical-information-management/electronic-data/copyright-licence-request-process/)).
- Defence AIS-AF: [contact and terms](https://ais-af.airforce.gov.au/terms-conditions).

No enquiries sent, permission received, fee paid, source substituted, version changed or stable release published. The existing v0.8 hardware-tested baseline is preserved.
