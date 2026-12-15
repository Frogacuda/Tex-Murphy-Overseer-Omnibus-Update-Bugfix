# Omnibus v0058 maintenance record

This checkpoint uses the Steam game logic and a single Windows runtime. The recovered retail routines remain build and comparison inputs. Changes to an original calling convention or object layout require fresh comparison and integration checks.

## Runtime boundaries

- The linker redirects graphics, audio, music and movie entry points. It removes obsolete device imports and embeds the standard-user manifest. The import audit requires kernel32, user32, gdi32, advapi32, winmm, ole32 and d3d11. It also checks section protections and rejects MCI calls.
- Hardware and WARP share Direct3D 11. Software rendering disables multisampling and anisotropy. Original art and interface assets remain external.
- The native DVD decoder is the only movie implementation. Original movie data stays intact. [Playback](steam/render/native/README.md) describes buffering and error handling.
- Windows MIDI and optional recorded music share score triggers. Four 20 ms buffers hold 80 ms of queued stereo PCM. The decoded score stays cached across jumps. A branch starts in the next free block and overlaps the outgoing phrase for 250 ms.
- Wheel pitch approaches a target at keyboard speed. A pitch key takes control immediately and clears any outstanding wheel movement. Settings import and startup compatibility checks leave installer registry values alone.

## Input and presentation

- [Modern controls](steam/render/controls.inl) track mouse look and crouch separately from Classic input. Keep right-click and Movement Toggle on the same transition. Check held keys across menu entry and focus changes.
- [Room pacing](steam/render/pacing.inl) follows the active monitor. Cursor updates and movie playback have independent deadlines. [Window timers](steam/render/window_clock.inl) preserve the remaining interval across overlapping pauses. See the [puzzle inventory](Puzzle-Timing.md) for callback ownership.
- The movie clock selects subtitle cues. Keep speech and captions separate from panel artwork so clearing text reveals the underlying layer. Check travel narration, nested menus, notebook stills and a backward seek.
- Check small movements along walls and into corners at several refresh rates. Test both control schemes with the same save.

## Automated checks

| Area | Coverage |
|---|---|
| Recovery | Reused verified DVD inputs and a contiguous 1,216,450-byte Steam comparison before service integration |
| Display | 31 rooms, 41 animations, cutout masks, panel placement, hardware and WARP, gamma and held video |
| Game state | Settings migration, save recovery probes, scene and window clocks, collision response, Classic and Modern input |
| Sound | 29 game cues, narration drain, loop refills and 44.1/48 kHz stereo and surround routing |
| Music | Eight recordings, 128 marker seeks, block size and capacity, sample-level fades, rapid branching and cached restarts |
| Video | 616 movies, 398,826 pictures, 15 surround streams, two repaired packs and seven concealed audio frames. Six delayed-read trials cover pause, seek and shutdown. |

## Puzzle pointer mapping

Steam uses one Windows cursor writer, ten reads and three clipping calls. The renderer redirects all fourteen through SetPoint, GetPoint and Confine. Keep message coordinates and polling on the same Display transform. A warp must return to the requested logical cell when the display can represent it. Round the leading edge upward before moving the pointer. At smaller sizes, repeated warps must stabilize on a representable cell.

PathWindow::Drag and AvoidArea::Adjust correct blocked movement. DragPanel::Turn recenters after rotation. KeyDialog and LetterDialog read and reposition the pointer for keyboard navigation. Preserve their gameplay calculations. PlayWindow, FlashBoard, the drag constraint at Steam 0x432D5A and PuzzleDragPanel share temporary confinement. FlashBoard uses equal endpoints to pin the cursor. WinMan restores its cached screen rectangle on activation, so the adapter retains the active dialog bounds until normal release.

Run AdapterTest after changing the transform or focus handling. Compare blocked drags and keyboard navigation at the same selected resolution in borderless and exclusive modes. Check Alt+Tab during capture and access to menus after release.

## Manual checks

Retest music under software rendering load, physical 5.1 output, long unattended playback, focus changes and full campaign progression. Verify physical sleep and wake separately from screen-saver requests. Storefront upgrade checks are in the [handoff](Big-Finish-Handoff.md).
