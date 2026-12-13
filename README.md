# Tex Murphy: Overseer — Windows update

This private source tree builds a drop-in update for the Windows Steam edition of Overseer (app 302370, build 478885). The original installation supplies the game data, artwork, fonts, movies and music. The update replaces obsolete PC services while retaining the original scripts, puzzles, dialogue and save format.

[Player guide](distribution/Overseer-Readme.txt) · [Design and maintenance](Design.md) · [Build and package](Building.md) · [Maintenance record](Maintenance.md)

## Changes in 1.0

| Area | Original behavior | Windows update |
|---|---|---|
| Startup | The Steam installation could apply Windows 95 mode and elevation to the launch path. | A standard-user manifest and DPI-aware output. Existing per-path Windows overrides may still need clearing. |
| 3D scenes | Hardware-specific and software raster paths relied on legacy graphics interfaces. | Direct3D 11 with hardware and WARP output, full-quality animated textures, mipmaps, trilinear filtering, 8× anisotropy and up to 4× MSAA. Filtering can be disabled. |
| Display and controls | Fixed display modes and 4:3 panel coordinates constrained room views. | Native borderless presentation by default, selectable monitor and resolution, windowed and exclusive modes, Adaptive Wide or Original 4:3, and whole-frame brightness. |
| Interface | Surface copies, saved backgrounds and color keys tied interaction graphics to the old display. | The compositor preserves interface proportions, handles alpha, anchors sliding panels to the screen edges and draws dragged items over the scene. Menus use the game's artwork and fonts. |
| Movies | Playback depended on legacy device selection and video services. | Local MPEG-2 playback, authored field order, 60-field presentation, proportional bicubic scaling, synchronized sound and held frames during dialogue. |
| Sound | Positional sound required Intel RSX. | In-process mixing with distance, direction and room ambience. Stereo is the default. Optional 5.1 also preserves native movie surround. |
| Music | The original driver path could fail during room entry. | The original score runs through a selectable Windows MIDI output. Missing MIDI devices leave the rest of the game playable. |
| Animation | Accumulated timestamp errors could move objects back to the first key mid-cycle. | A monotonic clock samples the original keyframes directly and preserves time across loop boundaries, including Alcatraz patrols. |

## Scope

This is a Windows x86 build. The package contains the program, matching libraries, notices and FFmpeg source materials. It excludes the game's DATA directory, saves and developer tools. The original Steam executable is a required build input. The DVD remains a reference for the shared game code. No new art, music or remastered video is included.

The local repository has no publishing step. Keep the source, build products and game data private until the owner authorizes distribution.
