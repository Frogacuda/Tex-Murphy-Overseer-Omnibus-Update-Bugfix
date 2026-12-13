# Windows 1.0 maintenance record

## Scope

The release review covers the modern runtime, the boundaries with the original game, the build inputs and the drop-in package. The legacy game code is retained for compatibility. It was rebuilt and checked as a unit. The review does not claim a line-by-line inspection of every original routine.

## Changes from the source baseline

- Room teardown releases each material separately. Texture decoding uses a bounded heap workspace. The decoder checks dictionary references and reads bit positions with a wide counter.
- Texture registration, replacement and GPU upload check slot, pointer and image limits. Tests exercise invalid streams and repeated teardown.
- The mixer selects its initial sample rate in place. Failed audio startup releases a prepared stream and reuses event handles on retry. The output drain timeout uses a 64-bit clock.
- Movie buffers are unprepared only when a device exists. Allocation failures are checked before decoder access.
- Build tools isolate generated score and audio fixtures. The executable audit now covers the shared animation entry points. The release packager includes only named payloads and verifies the extracted archive.

## Release evidence

| Check | Result |
|---|---|
| Shared and Steam game code | 1,216,450 bytes matched before service integration |
| Modern C++ static analysis | No project diagnostics after cleanup. The Windows SDK reports four annotation warnings in the waveOutOpen and midiOutOpen declarations. |
| Rendering | 31 rooms, 3,575 material slots and 10,629 image records decoded. Panel and movie framing checks passed at 4:3, 16:9 and 21:9. |
| Sound and music | 29 game cues and eight HMI scores parsed. Both mixer rates and stereo fallback passed. |
| Movies | 616 clips and 398,826 pictures matched. All 15 surround soundtracks passed the six-channel and downmix checks. Some original MPEG and AC-3 packets produce decoder warnings. |
| Startup | The extracted program reached the title screen in an isolated installation. A test copy bypassing the resume prompt loaded a saved room and played audio. The bypass is absent from the package. |

Physical 5.1 playback, a full campaign and Steam client installation over existing compatibility flags remain manual checks. The player ZIP is a private release candidate.

## Identification

- Original integration commit in the recovery repository — 6a3ec85a4cc87e58fc1c47ee9949289eade64bdf
- Reference source tag — baseline-v0018
- Original numbered baseline executable SHA-256 — E10098648A1BC240A7501A9468928C63FA7C4491B91E8E6D29154FB0BEC13BBF
- Clean release executable SHA-256 — 19482BB37A2C4A86752EC82447CF83DC322568438E3C9B798B7D672C95D81E87

The two executables differ. The original is the rollback point. The release contains the maintenance changes above.
