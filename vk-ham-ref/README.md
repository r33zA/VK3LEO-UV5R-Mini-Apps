# VK HAM REF v0.13

### Australian Radio Quick Reference

<p align="center">
  <img src="vk-ham-ref.png" width="140" alt="VK HAM REF illustrative application artwork">
</p>

**Development review candidate — 26 December 2026.** VK HAM REF is a free-to-use, offline reference utility for the Baofeng UV-5R Mini running Open-UV5R-Mini. It displays information only; it does not tune the radio, make RF transmit calls, program memories, change settings or use persistent app storage. Ordinary physical PTT remains under firmware control.

| Main menu | UHF CB directory | Airport regions |
| :---: | :---: | :---: |
| <img src="images/screenshots/01-main-menu.png" width="210" alt="Main menu"> | <img src="images/screenshots/12-uhf-cb-directory.png" width="210" alt="UHF CB directory"> | <img src="images/screenshots/20-airport-regions.png" width="210" alt="Airport regions"> |

Actual application screenshots from v0.11–v0.13 (versions identified in the gallery); the icon above is illustrative artwork, not a hardware photograph. See the [complete public screenshot gallery](SCREENSHOTS.md).

## Review without a radio

| Organisation | Review material |
| --- | --- |
| Wireless Institute of Australia | [WIA review overview](WIA-REVIEW.md) |
| Airservices Australia | [Airservices review overview](AIRSERVICES-REVIEW.md) |

Both pages describe the intended use, navigation, source attribution and specific review questions. Detailed screenshots of the respective reference content are available separately for direct review; they are not included in the public gallery while reuse remains unresolved.

## Reference sections

| Section | Coverage |
| --- | --- |
| 2m and 70cm | Selected activity frequencies, band-plan summaries, repeater offsets and operating notes |
| UHF CB | 80 numbered positions, including three unallocated positions; usage guide and numeric entry |
| APRS / packet | Frequencies, SSIDs, paths and symbols |
| Marine VHF | 74 allocation rows, including two future ASM entries; ship TX/RX details |
| Callsign prefixes | Traditional Australian call areas and notes |
| Airband | 60 airport profiles, 262 selected frequency rows, common frequencies and radio terms |
| Satellites | Selected amateur satellite and ISS reference information |
| Phonetic alphabet | 26 codewords |

| Amateur radio | Marine details | Airband |
| :---: | :---: | :---: |
| <img src="images/screenshots/06-2m-menu.png" width="210" alt="2m menu"> | <img src="images/screenshots/16-marine-channel-detail.png" width="210" alt="Marine details"> | <img src="images/screenshots/18-airband-menu.png" width="210" alt="Airband menu"> |

## Operation

Use the radio keypad to open sections, scroll through reference pages and jump directly to channel or airport entries. No internet connection is needed after installation. See the [illustrated user guide](USER-GUIDE.md) and [development testing instructions](USER-GUIDE.md#development-testing).

## Compatibility and validation

| Item | Result |
| --- | --- |
| Version | 0.13 review candidate |
| Minimum firmware | 1.0.26 |
| Tested firmware for v0.13 | 1.0.27 |
| Host regression suite | PASS, including 20,000 mixed-key events and 31 targeted UI colour checks |
| Focused hardware checks | 12/12 PASS (v0.13); 17/17 PASS (v0.12) |
| Builder-reported transfer | 33,952 bytes |
| Reference data | Unchanged from v0.10 |

Hardware checks are maintainer-reported on the tested Mini, not independent certification. Transfer size is not runtime RAM or stack usage. Other variants remain unverified. See [release review](RELEASE-REVIEW.md) and [development history](DEVELOPMENT.md).

## Visual conventions

Cyan marks frequencies and informational headings; green identifies reference codes; white is general text and selected text; yellow marks warnings, grey marks secondary information, and red marks invalid entries. Blue backgrounds identify selected menu and directory rows. Read-only pages scroll without a selection bar.

## Reference limitations and data rights

This is a selected, offline quick reference, not a complete regulatory guide, authority to transmit, live satellite list or operational flight information. Check current official sources, individual licence conditions and applicable equipment requirements. Airband information is for listening only, not aviation operations; no live updates or NOTAM checks are provided.

Original software is MIT licensed. WIA, Airservices and other third-party material have separate source conditions. Permission enquiries were sent to WIA and Airservices on 22 December 2026; permission has not been confirmed. No endorsement is claimed. Stable release remains on hold pending rights and release review.

## Technical documentation

- [Source notices](SOURCE-NOTICES.md) and [licensing review](LICENSING-REVIEW.md)
- [Release review and acceptance criteria](RELEASE-REVIEW.md)
- [Airport coverage and sources](AIRPORTS.md) and [airport audit](AIRPORT-AUDIT.md)
- [Code review](CODE-REVIEW.md) and [development history](DEVELOPMENT.md)

Developed by VK3LEO / r33zA with AI assistance. Thanks to MegaTheLEGEND and the Open-UV5R-Mini contributors.
