# VK HAM REF — illustrated user guide

For v0.13 review candidate on Open-UV5R-Mini. All screens are genuine captures from the tested radio (v0.11–v0.13; see the [gallery](SCREENSHOTS.md) for capture versions); no installation is needed to view this guide. This is a reference utility only, not authority to transmit or operational aviation information.

## Display colours

Cyan: frequencies and information. Green: reference identifiers. White: descriptions and selected text. Yellow: warnings. Grey: secondary information. Red: invalid-entry feedback. Blue backgrounds: selected menu or directory rows.

## Main menu

| Main menu | Remaining sections |
| :---: | :---: |
| <img src="images/screenshots/01-main-menu.png" width="210" alt="Main menu"> | <img src="images/screenshots/02-main-menu-bottom.png" width="210" alt="Main menu lower rows"> |

- Press **1–9** to open a reference section; **0** opens About.
- **UP/DOWN** moves the selection in menus and directories, or scrolls a read-only page one line.
- **MENU** opens a selected menu item. It does nothing on ordinary read-only reference pages.
- Tap **F (#)**, then **UP/DOWN**, for page jumps. A plain `*` also moves forward a page because the firmware delivers the same app key code.
- **EXIT** goes back one level, preserving the parent selection, or leaves the app from its main menu.

## Amateur radio and APRS

| 2m menu | 70cm menu | APRS menu |
| :---: | :---: | :---: |
| <img src="images/screenshots/06-2m-menu.png" width="210" alt="2m menu"> | <img src="images/screenshots/11-70cm-menu.png" width="210" alt="70cm menu"> | <img src="images/screenshots/14-aprs-menu.png" width="210" alt="APRS menu"> |

Use the numbered submenu keys or select a row and press MENU. Read-only pages scroll directly without a selection bar. Short pages remain static. Detailed amateur band-plan screens are reserved for direct reviewer material while data rights remain unresolved.

## UHF CB

| Channel directory | Channel guide |
| :---: | :---: |
| <img src="images/screenshots/12-uhf-cb-directory.png" width="210" alt="UHF CB directory"> | <img src="images/screenshots/13-uhf-cb-guide.png" width="210" alt="UHF CB guide"> |

Open section **3**. Enter two digits (01–80) to jump directly, or use UP/DOWN. F then UP/DOWN jumps seven channels. MENU toggles the guide. Invalid numbers leave the selection unchanged. EXIT cancels unfinished entry before leaving. Unallocated positions are not authorised channels; consult the current class licence and use compliant equipment.

## Marine VHF

| Marine directory | Selected-channel details |
| :---: | :---: |
| <img src="images/screenshots/15-marine-directory.png" width="210" alt="Marine directory"> | <img src="images/screenshots/16-marine-channel-detail.png" width="210" alt="Marine details"> |

Open section **5**. UP/DOWN selects a row; F then UP/DOWN jumps six rows. Enter a two- or four-digit numeric channel and press MENU to select; AIS/ASM labels are reached by scrolling. MENU without pending digits opens details; MENU or EXIT returns to the list. The app does not tune the displayed carrier. Check local rules and use appropriate marine equipment.

## Airband

| Airband menu | Airport regions | Radio terminology |
| :---: | :---: | :---: |
| <img src="images/screenshots/18-airband-menu.png" width="210" alt="Airband menu"> | <img src="images/screenshots/20-airport-regions.png" width="210" alt="Airport regions"> | <img src="images/screenshots/22-airband-radio-terms.png" width="210" alt="Radio terminology"> |

Open section **7**, then the airport directory. Choose a traditional VK region using 1–8 or the selection keys. Within a region, enter the displayed two-digit airport number (01 through the region's airport count), or select an airport and press MENU. Invalid numbers do not move the selection. EXIT cancels unfinished entry first; arrows cancel entry and move the selection. Use F then UP/DOWN for longer lists. The directory is for listening only, not flight or navigation use. Detailed airport frequency screens are reserved for direct reviewer material.

## Other sections and About

| Callsign prefixes | Satellites | Phonetic alphabet |
| :---: | :---: | :---: |
| <img src="images/screenshots/17-call-prefixes.png" width="210" alt="Call prefixes"> | <img src="images/screenshots/23-satellite-menu.png" width="210" alt="Satellite menu"> | <img src="images/screenshots/24-phonetic-alphabet.png" width="210" alt="Phonetic alphabet"> |

Open sections 6, 8 or 9 from the main index. About is opened with 0 and remains static. Check current sources before relying on any reference data.

<img src="images/screenshots/03-about.png" width="210" alt="About v0.13">

## Development testing

This existing public dev branch is a review candidate; stable redistribution permissions are outstanding. These instructions are for existing development testers, not a public installation invitation.

1. Back up the radio. Use a supported Chromium browser and the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps).
2. For an existing development test source, use **Radio > App sources** in the current interface. The older interface used **Apps from other people**. The development source is this repository's `dev` branch, not `main`.
3. Connect the radio and use **Apps > Updates** when an update is offered. Repository checks are automatic in the redesigned interface (normally at intervals of at least ten minutes); the older interface had a manual Sync button.
4. Review the development warning and follow confirmation prompts. Do not proceed on build errors. Open the app via **MENU > APPS > VK HAM REF**.

Minimum firmware is 1.0.26; v0.13 was tested on 1.0.27. See [application overview](README.md), [source notices](SOURCE-NOTICES.md) and [release review](RELEASE-REVIEW.md).
