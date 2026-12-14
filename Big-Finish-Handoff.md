# Big Finish Games | Overseer Omnibus v0033 Steam handoff

**Release action for Big Finish** — Set the storefront launch target to Overseer-Omnibus-Fix.exe. The executable contains its own manifest. Remove legacy compatibility actions from the installer.

## Clean installs

In the installed Steam build 478885, overseer_installscript_one.vdf lines 55–61 write the following value under HKEY_CURRENT_USER\Software\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Layers for the full path to %INSTALLDIR%\OVERSEER.EXE.

    WIN95 DISABLETHEMES DISABLECICERO DISABLETHEMES RUNASADMIN

Remove this action from the shipping configuration. Review both overseer_installscript_one.vdf and overseer_installscript_two.vdf for obsolete RSX and audio installation, registration and shared-library steps. Ship the replacement executable, its readme and all decoder notices. Retain the original game data. Keep HQMUSIC separate pending approval of the recordings and their credits. Neither the private source archive nor the recovery tools belong in the player package.

## Existing installations

Keep OVERSEER.EXE and its compatibility settings intact. The new program uses a separate path. The tester ZIP leaves registry entries and storefront shortcuts unchanged. Testers should launch Overseer-Omnibus-Fix.exe directly.

## Acceptance checks

- Launch from Steam on a clean standard-user account with no legacy components installed.
- Upgrade an existing installation with the original compatibility value and an existing save. Confirm the game launches without elevation, plays the opening movie, loads the save and can save again.
- Relaunch after Steam file verification. Confirm the new launch target has no legacy flags and any custom settings on other paths remain unchanged.
