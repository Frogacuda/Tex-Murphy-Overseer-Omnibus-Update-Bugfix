# Runtime design

## Game integration

The game retains its 32-bit calling conventions, object sizes and script identifiers. The legacy directory contains the original game routines and the build descriptions for VC++ 4.2. The Steam layer supplies the differences, including its local media organization. The two sets of inputs generate the original code section before new services are installed.

The modern code starts at [host.cpp](steam/render/host.cpp). It initializes the C++ runtime and enters the game. [link.cjs](steam/render/link.cjs) binds the game's service entry points to the new implementations. [image.cjs](steam/render/image.cjs) lays out sections, imports and relocations. The link step requires a known executable hash because the integration depends on specific addresses and data layouts. Keep the compiler target x86. Isolate any change to a game-facing structure at its adapter and check its size and offsets.

## Rendering and interaction

[game.cpp](steam/render/game.cpp) translates room drawing and interface calls into one Direct3D 11 presentation. [gpu.cpp](steam/render/gpu.cpp) owns the device, swap chain, render targets and textures. The system requests hardware rendering and supports WARP for software rendering. Performance-sensitive features depend on device capabilities. The scene's lighting is largely baked into the artwork. Preserve its colors and use filtering and antialiasing to improve edges and texture sampling.

[maps.h](steam/render/maps.h) decodes indexed images and palettes. Masked textures and sprites compare palette keys at six bits per channel. This preserves the same holes when an animation replaces a full-range MAP palette with its six-bit H2O palette. Matching texels become transparent black before filtering and mip generation. Unmasked materials retain every color. Animated materials can change indices and palette entries together. Refresh the complete texture and regenerate mipmaps after each change. Room changes release the old material cache before registering the new set.

The camera can expand horizontally. The interface uses a height-based scale with square pixels. Pointer coordinates must use the inverse of the display transform. Side panels and their hit zones move together. Full-screen menus own the background, and inventory examinations use a centered frame with a matching matte. The drag overlay is composed after the scene so a redraw cannot erase the held object.

[menus.cjs](steam/render/menus.cjs) rearranges existing controls and labels. [preferences.inl](steam/render/preferences.inl) separates pending choices from saved settings. OK applies the selection and Cancel discards edits. Monitor changes reset the resolution choice. The aspect ratio takes effect at startup. All options share `%LOCALAPPDATA%\Overseer\Tex.ini`. Presentation holds display and speaker choices. Audio holds the MIDI output name. MIDI retains its original volume and mute controls.

[Settings](steam/settings.h) imports the installation’s Sentry.ini and Tex.ini and the previous per-user Overseer-Presentation.ini when the destination is absent. It publishes a complete UTF-16 profile without replacing an existing one. The client’s startup probe checks for SYSTEM so a presentation-only profile still gets factory defaults. Default.ini and player saves stay in their original locations.

## Movie playback

[Native playback](steam/render/native/README.md) reads local DVD program streams. A worker decodes video and sound ahead of presentation. Authored field order and repeat flags control reconstruction. The decoder deblocks field rows and grades shadows. The eight notebook JPEGs retain studio levels after JPEG decoding. Their backgrounds average about three luma codes above matching DVD shots. The notebook restores DVD levels and chroma, applying the same shadow curve as playback before the shared display gamma pass. Frames held directly from playback need no second conversion.

The [DVD caption selector](steam/render/runtime.inl) uses absolute playback position before compositing each update. It applies the optional DVD delay and original movie multiplier, with reviewed rates for C14.020 and C24.000 (0.91), C11.026 and C06.008 (0.99), and C47.032 (1.287). The restaurant scene C41.000 retains its cue map. C47.032 ends on English cue 57. The five later records describe dialogue outside the DVD edit. The compositor presents the original 580-pixel wrapped text on a centered 640×480 scale, independent of interactive overlays. After a stall it selects the latest due cue. A backward seek resets the forward scan without discarding the loaded text. The dialog timer still checks for skips and completion.

The clock advances at 60 fields per second. Audio resampling follows the same speed adjustment. Buffer sizes include every channel, while timestamps and seeks count sample frames. The last presented picture stays available during a dialogue hold. A room or opaque menu replaces it. Fit movies inside the available screen without cropping. Apply brightness after compositing the complete picture.

## Focus during playback

Windows system commands request an action and may leave the game in the foreground. The window procedure passes task switching and ordinary idle requests to Windows. Application activation handles the corresponding focus changes. This also covers static item examinations and dialogue holds.

During visible foreground playback, the player consumes screen-saver requests and periodically resets the display and system idle timers as pictures advance. It makes no persistent power request. Pause, background playback and the final dialogue frame stop the resets.

## Audio and music

The game supplies mono PCM cues, source positions, orientation, sound radii and listener orientation. [mixer.cpp](steam/audio/mixer.cpp) resamples and mixes them at 44.1 or 48 kHz. Stereo uses equal-power panning, a short far-ear delay and rear damping. The room return approximates a small space without requiring geometry data. Nonpositional narration stays dry. Spatial sounds retain their authored inner radius and use 130% of the authored outer radius for attenuation. The smooth fade to silence continues for half the span between the inner and expanded outer radii. Panning and rear filtering retain the authored distances.

The refill worker reuses each PCM slot only after playback releases it. Loops restart in the free slot while the last packet plays. Finite cues and narration drain before the next cue starts. Cancelling a cue discards outstanding packets without generating refill events.

The audio worker owns device changes. It prepares the new format before draining the previous stream and preserves pending voice data. [wave_layout.h](steam/audio/wave_layout.h) identifies the front pair, center, LFE and side or rear pair. In surround mode, narration goes to center. Spatial effects pan between speakers with a low-pass effects send to LFE. Movies bypass the room mixer. A stereo movie uses front left and right only. Native 5.1 movies keep all six channels. Unsupported endpoints use stereo. Restart after changing the Windows speaker configuration.

[music.cpp](steam/midi/music.cpp) schedules the game's HMI score, branches and triggers with a monotonic clock. Device names survive changes in enumeration order. If no saved output matches, the game prefers installed [HQ recordings](Recorded-Music.md), then Microsoft GS Wavetable Synth if available. The quality of synthesis depends on the selected device.

## Scene motion

[scene_clock.inl](steam/render/scene_clock.inl) keeps the requested duration and derives a key index from elapsed time. A boundary check protects exact transitions. Authored nonuniform tracks retain their timestamps. Looping carries elapsed time across complete cycles. One-shot and chained actions keep their destination behavior. Movement remains discrete so script checks stay aligned with the original poses.

[Scene tracks](steam/scene-tracks.csv) lists track IDs, displacements and script durations. The backward-step columns describe the original clock. Use them to prioritize testing in the attic and Alcatraz. A recorded track alone does not establish that a particular script executes it.
