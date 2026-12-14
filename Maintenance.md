# Omnibus v0033 maintenance record

This checkpoint uses the Steam game logic and a single Windows runtime. The recovered retail routines remain build and comparison inputs. Changes to an original calling convention or object layout require fresh comparison and integration checks.

## Runtime boundaries

- The linker redirects graphics, audio, music and movie entry points. It removes obsolete device imports and embeds the standard-user manifest. The import audit requires kernel32, user32, gdi32, advapi32, winmm, ole32 and d3d11. It also checks section protections and rejects MCI calls.
- Hardware and WARP share Direct3D 11. Software rendering disables multisampling and anisotropy. Original art and interface assets remain external.
- The native DVD decoder is the only movie implementation. Original movie data stays intact. [Playback](steam/render/native/README.md) describes buffering and error handling.
- Windows MIDI and optional recorded music share score triggers. Four 20 ms buffers hold 80 ms of queued stereo PCM. The decoded score stays cached across jumps. A branch starts in the next free block and overlaps the outgoing phrase for 250 ms.
- Keyboard pitch follows the active player profile. Wheel motion adds a per-tick displacement and preserves the keyboard rate. Settings import and startup compatibility checks leave installer registry values alone.

## Automated checks

| Area | Coverage |
|---|---|
| Recovery | 3,700 verified DVD objects and a contiguous 1,216,450-byte Steam comparison before service integration |
| Display | 31 rooms, 41 animations, cutout masks, panel placement, hardware and WARP, gamma and held video |
| Game state | Settings migration, save recovery probes, scene clock, wheel and keyboard input |
| Sound | 29 game cues, narration drain, loop refills and 44.1/48 kHz stereo and surround routing |
| Music | Eight recordings, 128 marker seeks, block size and capacity, sample-level fades, rapid branching and cached restarts |
| Video | 616 movies, 398,826 pictures, 15 surround streams, two repaired packs and seven concealed audio frames. Six delayed-read trials cover pause, seek and shutdown. |

## Manual checks

Retest music under software rendering load, physical 5.1 output, long unattended playback, focus changes and full campaign progression. Verify physical sleep and wake separately from screen-saver requests. Storefront upgrade checks are in the [handoff](Big-Finish-Handoff.md).
