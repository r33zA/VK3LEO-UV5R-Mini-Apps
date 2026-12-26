# VK3LEO UV5R Mini Apps — development branch

Independent, open-source radio utilities for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

This branch contains **VK HAM REF v0.13 — review candidate**. For stable applications, including MORSE LIGHT v1.1, visit the [main repository](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps).

## VK HAM REF — Australian Radio Quick Reference

An offline, display-only reference for the Baofeng UV-5R Mini. No tuning, RF transmission, memory programming or radio settings changes are performed by the app.

| Main menu | Reference navigation | About |
| :---: | :---: | :---: |
| <img src="vk-ham-ref/images/screenshots/01-main-menu.png" width="200" alt="Main menu"> | <img src="vk-ham-ref/images/screenshots/18-airband-menu.png" width="200" alt="Airband navigation"> | <img src="vk-ham-ref/images/screenshots/03-about.png" width="200" alt="About"> |

Actual radio screens, captured 26 December 2026 (v0.11–v0.13; see the gallery for capture versions). No radio or installation is required to review the documentation.

## Review and documentation

| Page | Purpose |
| --- | --- |
| [Application overview](vk-ham-ref/) | Features, scope and validation |
| [Screenshot gallery](vk-ham-ref/SCREENSHOTS.md) | Actual application screens |
| [WIA review](vk-ham-ref/WIA-REVIEW.md) | Amateur radio reference and reuse enquiry |
| [Airservices Australia review](vk-ham-ref/AIRSERVICES-REVIEW.md) | Airband directory and reuse enquiry |
| [Illustrated user guide](vk-ham-ref/USER-GUIDE.md) | Navigation and controls |
| [Source notices](vk-ham-ref/SOURCE-NOTICES.md) | Attribution and data rights |
| [Release review](vk-ham-ref/RELEASE-REVIEW.md) | Validation and outstanding release gates |

## Status

Hardware-tested review candidate, not a stable public release. WIA and Airservices permission enquiries have been sent; no permission has been confirmed. Other source-rights and release checks remain open. This existing development branch is public; do not treat it as a stable distribution or an endorsement by any source organisation.

Minimum firmware: 1.0.26. Latest tested build: v0.13 on firmware 1.0.27.

## Development

Existing authorised development testers: see the [development testing instructions](vk-ham-ref/USER-GUIDE.md#development-testing). No installation is needed for external review.

- `main`: stable releases.
- `dev`: VK HAM REF review candidate.
- `morse-light-dev`: MORSE LIGHT development.
- Host regression tests on dev: `sh tests/run.sh`.

Original software: [MIT](LICENSE). Third-party reference content is subject to separate rights and source conditions. See [source notices](vk-ham-ref/SOURCE-NOTICES.md) and [licensing review](vk-ham-ref/LICENSING-REVIEW.md).

Developed by VK3LEO / r33zA with AI assistance. Thanks to MegaTheLEGEND and contributors. Independent project; no upstream app source is bundled or relicensed.

**73 de VK3LEO**
