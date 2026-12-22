# VK3LEO UV5R Mini Apps

Independent Australian-focused apps for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

| App | Version | Status |
| --- | --- | --- |
| [VK HAM REF](vk-ham-ref/) | 0.10 | Development release candidate; host and focused hardware checks passed; release gates open |

No stable app release yet. The [dev branch](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev) contains the current development build.

## First build

1. Open [Make an App](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#make) in a supported Chromium browser.
2. Choose **Open files** and select the dev branch's `vk-ham-ref/manifest.json` and `vk-ham-ref/vk-ham-ref.c` together.
3. Click **Build**. Verify the name and version. Do not install if compilation reports errors.
4. After a successful build, connect the Mini normally, approve **Build and install** and confirm with MENU on the handset.
5. Open MENU > APPS > VK HAM REF. Test all ten sections, scroll limits, shortcuts, exit and normal radio operation.

Alternatively, try adding the [dev branch URL](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev) to the Web Apps Manager's third-party repositories. Repository discovery and installation were confirmed on the 0.1 development build.

This app does not request a fixed module ID. It uses the public UI API, makes no RF or settings calls, and does not replace the upstream HAM REF app. No firmware flash is intended. Save a radio backup first. Versions 0.1 and 0.2 were installed and opened on an NRFB Mini. Version 0.2 EXIT and CB numeric entry were confirmed. Version 0.3 installed and rendered on the NRFB Mini; feedback identified the F-key shortcut issue. Version 0.4 hardware checklist was completed; feedback identified unwanted MENU navigation and cluttered reference pages. Version 0.5 rendered on hardware; MENU and F+UP/DOWN confirmed on 22 December 2026. Version 0.6 was displayed on hardware; comprehensive validation remains open. Version 0.7 installed and the airport directory was reported working on hardware on 22 December 2026; inconsistent numbering identified. Version 0.8 installation and hardware checklist were reported successful by VK3LEO on 22 December 2026. The host C regression suite also compiled and passed on Leo’s Mac on 22 December 2026. Actual vendor build size and release review remain open. Version 0.9 implements audit wording refinements and defensive keypad fixes; the strict C11 host suite, including 20,000 mixed keys, passed on the maintainer's Mac. The maintainer also reported all 22 v0.9 hardware checks passed, including the actual app build and installation. The radio's app list displays +32K for 0.9 (rounded size indicator; exact image and RAM usage remain unmeasured). Version 0.10 removes the selection highlight from read-only reference pages. Its strict C11 host regression suite passed on the maintainer's Mac after the Clang About-version correction; the Web Apps Manager subsequently reported a successful 33,032-byte transfer and restart. All 12 focused v0.10 hardware checks were subsequently reported passed by the maintainer. Data permissions and other release gates remain open.

## Development

- `main`: tested releases.
- `dev`: development previews, including 0.10 until release review succeeds.
- Use an app folder containing its source and manifest, following the [upstream app repository format](https://github.com/MegaTheLEGEND/UV-5R-Mini-Apps).
- No separate root apps.json is required.
- Host tests on dev: `sh tests/run.sh` (requires a C compiler). This tests UI navigation with an API stub, not the actual radio ABI or vendor compiler.

See [release review](vk-ham-ref/RELEASE-REVIEW.md) for the v1.0 acceptance criteria and outstanding data permissions.

## Licence and acknowledgement

Original project code: MIT (see LICENSE). Third-party reference data is subject to separate rights and source conditions; see [source notices](vk-ham-ref/SOURCE-NOTICES.md) and the [licensing review](vk-ham-ref/LICENSING-REVIEW.md). Developed with AI assistance. Uses the documented Open-UV5R-Mini API; thanks to MegaTheLEGEND and contributors. No upstream app source is bundled or relicensed. The project is independent of upstream.
