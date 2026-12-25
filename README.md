# VK3LEO UV5R Mini Apps — MORSE LIGHT development

Independent, open-source radio utilities and applications for [Open-UV5R-Mini](https://github.com/MegaTheLEGEND/Open-UV5R-Mini).

| App | Version | Status |
| --- | --- | --- |
| [MORSE LIGHT](morse-light/) | 0.8 | Development preview; host and all 16 hardware checks passed; update erases saved data |
| [VK HAM REF](https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev/vk-ham-ref) | 0.10 | Frozen candidate on separate dev branch |

This branch is based on main, not the VK HAM REF development branch, to avoid mixing the pending reference-data release with the new app.

## Install apps

1. Save a radio backup, then open the [Web Apps Manager](https://megathelegend.github.io/Open-UV5R-Mini/remote.html#apps) in a supported Chromium browser.
2. Expand **Apps from other people**.
3. Paste the GitHub repository URL into the box and click **Add**. All discoverable apps on that branch will appear as cards.

   For stable releases, use:

   `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps`

   **Currently:** there are no stable releases on the default branch. For development testing, add the relevant branch URL instead:

   | App | Development repository URL |
   | --- | --- |
   | VK HAM REF | `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/dev` |
   | MORSE LIGHT | `https://github.com/r33zA/VK3LEO-UV5R-Mini-Apps/tree/morse-light-dev` |

4. Connect the radio, review the third-party app warning and tick **I understand** if you accept it.
5. Click **Install** on the desired app card and follow the on-screen and radio confirmation prompts. Do not proceed if the build reports errors.
6. After the radio restarts, open **MENU > APPS** and select the installed app.

## Update apps

1. Connect the radio and open the **Apps** page.
2. Expand **Apps from other people** and click **Sync** to check the repositories you have already added.
3. If a newer version is offered, click **Update** on that app's card and follow the prompts.

You only need to add each repository or branch once. **Sync checks for updates; it does not install them automatically.** No manual source download or separate Make an App step is needed for normal repository installation. The Make an App page remains an optional tool for development and manual builds.

See [MORSE LIGHT user guide](morse-light/USER-GUIDE.md), [technical documentation](morse-light/README.md) and [draft v1.0 release notes](morse-light/RELEASE-NOTES-1.0.md). The v1.0 release is not yet published. Original code MIT (LICENSE).
