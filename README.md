# Tex Murphy: Overseer — Windows update

This repo builds a replacement executable for the digital (Steam, GOG) versions of Tex Murphy Overseer in order to address a wide number of compatibility issues and bugs, and to rehabilitate the game's technical foundation. It was created by first rebuilding the original retail code from the DVD-Rom edition of the game, as well as the Steam distro through byte-matched decompilation. Once verified source code was recovered, select systems like rendering, sound, and video playback were rebuilt from scratch to leverage modern Windows configurations and performance targets. Documented bugs were addressed, and extensive community playtesting used to identify and address additional bugs, including a great many rounding bugs that occur far more frequently on faster, modern hardware than they would have on contemporary hardware. 

These replacement systems also offer some simple but meaningful quality upgrades: Rendering includes image quality enhancements, video playback preserves full framerate and resolution, sound is mixed at a higher quality with a more natural distance fall off, and pre-recorded music is supported with a sample arrangement included. 

Care has been taken not to reverse engineer third-party dependencies; the new audio system is a clean room replacement based on the game's source and public documentation. It is not an exact replica of RSX, but it offers the same core feature set with some modest improvements.

This source tree builds a side-by-side update named Overseer-Omnibus-Fix.exe for the Windows Steam edition of Overseer (app 302370, build 478885). The original installation supplies the game data, artwork, fonts, movies and music. The update replaces obsolete PC services while retaining the original scripts, puzzles, dialogue and save format.

NOTE: While this is designed as a potential replacement for OVERSEER.EXE, both Steam and GOG currently launch the title with Windows 95 compatibility mode, which creates problems. Either disable this behavior before renaming the file, or leave the distinctly named file in the game directory and launch it directly to bypass this. 

[Player guide](distribution/Overseer-Readme.txt) · [Design and maintenance](Design.md) · [Build and package](Building.md) · [Maintenance record](Maintenance.md)

## Omnibus v0058

Since v0041, exploration has an optional Modern control scheme and more precise movement along walls and around corners. Room updates follow the monitor refresh rate. Puzzle timers preserve elapsed time across updates, and the cursor stays responsive during narration.

Puzzle artwork now scales to fit the display while retaining its proportions. Subtitles follow the movie clock, including after skips and seeks. Speech overlays preserve the interface underneath them, and notebook stills use color levels matched to DVD playback.

| Area | Original behavior | Windows update |
|---|---|---|
| Startup | The Steam installation could apply Windows 95 mode and elevation to the launch path. | An embedded standard-user manifest and DPI-aware output. The new filename avoids overrides tied to the original path. |
| 3D scenes | Hardware-specific and software raster paths relied on legacy graphics interfaces. | Direct3D 11 with hardware and WARP output, full-quality animated textures, mipmaps, trilinear filtering, 8× anisotropy and up to 4× MSAA. Filtering can be disabled. |
| Display and controls | Fixed display modes and 4:3 panel coordinates constrained room views. | Native borderless presentation by default, selectable monitor and resolution, windowed and exclusive modes, Adaptive Wide or Original 4:3, and whole-frame brightness and mouse wheel pitch alongside profile keys. |
| Interface | Surface copies, saved backgrounds and color keys tied interaction graphics to the old display. | The compositor preserves interface proportions, handles alpha, anchors sliding panels to the screen edges and draws dragged items over the scene. Menus use the game's artwork and fonts. |
| Movies | Playback depended on legacy device selection and video services. | Integrated MPEG-2 and AC-3 playback with deblocking and shadow correction, authored field order, 60-field presentation, proportional bicubic scaling, synchronized sound and held frames during dialogue. |
| Sound | Positional sound required Intel RSX. | In-process mixing with distance, direction and room ambience. Stereo is the default. Optional 5.1 also preserves native movie surround. |
| Music | The original driver path could fail during room entry; compatibility mode forced players to seek aftermarket MIDI drivers. | Score markers drive optional cached FLAC recordings or a Windows MIDI output. Missing MIDI devices leave the rest of the game playable. |
| Animation | Accumulated timestamp errors could move objects back to the first key mid-cycle. | A monotonic clock samples the original keyframes directly and preserves time across loop boundaries, including Alcatraz patrols. |
| Timing and movement | Integer conversion discarded partial steps and shortened some puzzle timers. | Movement retains small steps. Timers preserve fractional intervals and resume from the remaining time after a pause. |

## Optional Modern controls

In Config > Keyboard, click the Classic or Modern button to switch layouts. OK applies changes and Cancel discards them. Defaults resets the selected layout. Classic remains the default and keeps each player's original profile keys. The selected scheme and Modern bindings are shared across profiles in Tex.ini.

In Modern, right-click or press Space (remappable as Movement Toggle) to switch between pointing at objects and looking around with the mouse. W/S move forward and back, A/D strafe, and the arrow keys duplicate these actions unless explicitly assigned elsewhere. Tap Ctrl to crouch to 30% of standing eye height or stand back up. Page Up raises the viewpoint and X restores eye level.

## Scope

The Windows x86 player ZIP contains one executable, a guide and decoder notices. The manifest is embedded. The Steam installation supplies the game data. The original Steam executable, US DVD ISO and licensed toolchain are required to build from source.

## Private reference material

- [US DVD source](archives/DVD-US-source.zip) contains the reconstructed retail code and recovery tools.
- [Sample music](archives/README.md) contains eight optional FLAC recordings, attribution and installation notes.
- [Archive provenance](archives/README.md) describes the inputs and checksum checks.

Keep the repository, samples and builds private pending owner approval. [Storefront handoff](Big-Finish-Handoff.md) covers legacy compatibility flags.
