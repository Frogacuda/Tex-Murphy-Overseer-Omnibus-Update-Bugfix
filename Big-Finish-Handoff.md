# Big Finish Games | Overseer Windows 1.0 Steam handoff

**Release action for Big Finish** — Update the Steam install scripts and migrate the old per-user compatibility settings before the first launch of the replacement OVERSEER.EXE. The goal is for players to launch normally from Steam without editing Windows settings.

## Clean installs

In the installed Steam build 478885, overseer_installscript_one.vdf lines 55–61 write the following value under HKEY_CURRENT_USER\Software\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Layers for the full path to %INSTALLDIR%\OVERSEER.EXE.

    WIN95 DISABLETHEMES DISABLECICERO DISABLETHEMES RUNASADMIN

Remove this action from the shipping configuration. Review both overseer_installscript_one.vdf and overseer_installscript_two.vdf for obsolete RSX and audio installation, registration and shared-library steps. Ship the replacement executable, its manifest, the four bundled FFmpeg libraries and accompanying materials. Retain the original game data.

## Existing installations

Replacing the executable at the same path can leave the old compatibility settings in effect. Run the migration in the affected Windows user's context before starting the game. Resolve the actual Steam library path. Limit automatic cleanup to the matching executable path and known installer-created value above. Preserve customized settings and unrelated entries. Avoid removing shared system components that other software may use.

The player ZIP contains no registry migration. Its readme describes the manual fallback. Keep that guidance available for customized installations.

## Acceptance checks

- Launch from Steam on a clean standard-user account with no legacy components installed.
- Upgrade an existing installation with the original compatibility value and an existing save. Confirm the game launches without elevation, plays the opening movie, loads the save and can save again.
- Relaunch after Steam file verification. Confirm the old flags stay cleared and any custom settings on other paths remain unchanged.
