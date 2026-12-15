# Tex Murphy: Overseer — Windows update

This private source tree builds a side-by-side update named Overseer-Omnibus-Fix.exe for the Windows Steam edition of Overseer (app 302370, build 478885). The original installation supplies the game data, artwork, fonts, movies and music. The update replaces obsolete PC services while retaining the original scripts, puzzles, dialogue and save format.

[Player guide](distribution/Overseer-Readme.txt) · [Design and maintenance](Design.md) · [Build and package](Building.md) · [Maintenance record](Maintenance.md)

## Omnibus v0033

| Area | Original behavior | Windows update |
|---|---|---|
| Startup | The Steam installation could apply Windows 95 mode and elevation to the launch path. | An embedded standard-user manifest and DPI-aware output. The new filename avoids overrides tied to the original path. |
| 3D scenes | Hardware-specific and software raster paths relied on legacy graphics interfaces. | Direct3D 11 with hardware and WARP output, full-quality animated textures, mipmaps, trilinear filtering, 8× anisotropy and up to 4× MSAA. Filtering can be disabled. |
| Display and controls | Fixed display modes and 4:3 panel coordinates constrained room views. | Native borderless presentation by default, selectable monitor and resolution, windowed and exclusive modes, Adaptive Wide or Original 4:3, and whole-frame brightness and mouse wheel pitch alongside profile keys. |
| Interface | Surface copies, saved backgrounds and color keys tied interaction graphics to the old display. | The compositor preserves interface proportions, handles alpha, anchors sliding panels to the screen edges and draws dragged items over the scene. Menus use the game's artwork and fonts. |
| Movies | Playback depended on legacy device selection and video services. | Integrated MPEG-2 and AC-3 playback with deblocking and shadow correction, authored field order, 60-field presentation, proportional bicubic scaling, synchronized sound and held frames during dialogue. |
| Sound | Positional sound required Intel RSX. | In-process mixing with distance, direction and room ambience. Stereo is the default. Optional 5.1 also preserves native movie surround. |
| Music | The original driver path could fail during room entry. | Score markers drive optional cached FLAC recordings or a Windows MIDI output. Missing MIDI devices leave the rest of the game playable. |
| Animation | Accumulated timestamp errors could move objects back to the first key mid-cycle. | A monotonic clock samples the original keyframes directly and preserves time across loop boundaries, including Alcatraz patrols. |

## Optional Modern controls

In Config > Keyboard, click the Classic or Modern button to switch layouts. OK applies changes and Cancel discards them. Defaults resets the selected layout. Classic remains the default and keeps each player's original profile keys. The selected scheme and Modern bindings are shared across profiles in Tex.ini.

In Modern, right-click to switch between pointing at objects and looking around with the mouse. W/S move forward and back, A/D strafe, and the arrow keys duplicate these actions unless explicitly assigned elsewhere. Tap Ctrl to crouch or stand. Page Up raises the viewpoint and X restores eye level.

## Scope

The Windows x86 player ZIP contains one executable, a guide and decoder notices. The manifest is embedded. The Steam installation supplies the game data. The original Steam executable, US DVD ISO and licensed toolchain are required to build from source.

## Private reference material

- [US DVD source](archives/DVD-US-source.zip) contains the reconstructed retail code and recovery tools.
- [Sample music](archives/README.md) contains eight optional FLAC recordings, attribution and installation notes.
- [Archive provenance](archives/README.md) describes the inputs and checksum checks.

Keep the repository, samples and builds private pending owner approval. [Storefront handoff](Big-Finish-Handoff.md) covers legacy compatibility flags.
