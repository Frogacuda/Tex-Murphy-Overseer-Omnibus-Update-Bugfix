# Puzzle timing

## v0047 timing changes

WinMan uses monotonic millisecond deadlines for all ten timer slots. Windows wakes the dispatcher, and each slot checks its own deadline. Ordinary jitter carries into the next interval. A stall that misses a full period schedules one callback and starts a new period. Focus and manual pauses retain the time left and can overlap. The original callbacks and cancellation paths remain in use.

The briefcase uses the game's 108 ms request. The brain and computer animations use 52 ms. Actual frame delivery depends on message scheduling and rendering load. The circuit countdown uses tenths of a second throughout, including the original save field. It reloads 300 tenths per stage. Reopening the panel no longer converts the saved value to and from 55 ms units.

The script clock consumes complete 100 ms intervals, retains partial intervals across updates and clears expired flags at zero. Loading a scene resets the clock baseline. Background time is excluded. These changes leave the media clocks independent.

## v0046 audit baseline

The Steam special dispatcher at 004141B0 reads 32 five-byte records from 0053A7D0. Four route to a no-op. The other 28 include several variants, a phone and a video interface. Names below use resource stems where a story name is uncertain. Addresses are preferred Steam virtual addresses in hexadecimal. Slots are decimal.

The audit compared all 32 dispatch pointers and the initialization, pointer movement and timer callbacks of all 28 active modules against the installed v0046 image. It followed the Steam code and checked the adapter redirects, including the modal and nested dispatch waits. This was static inspection and arithmetic testing. It does not establish actual wall-clock durations on Windows or cover every script, child window or save state in play.

## Findings

No additional puzzle state loop was found that advances once per unrestricted CPU iteration like the v0045 conversation prompt. Input-driven changes can still depend on the rate of incoming mouse events. Avoid throttling drag events or advancing puzzle counters on each monitor refresh.

The common dialog path drains messages and waits when idle. Two private animation loops use the same idle-aware dispatch in v0046. Their 108 and 52 ms values are **requests**, not verified delivery intervals. In both cases the timer callback advances the animation. The loop itself handles messages.

### Shared timer precision

WinMan forwards timer registrations to 004EDA63. It requests a 54 ms Windows timer and stores max(1, floor(requested_ms / 55)) for each positive interval. Callback 004ED8D0 decrements each active, unpaused counter once per delivered tick. Delayed or coalesced messages can slow it down. These are nominal periods, excluding delivery jitter and initial phase.

| Requested ms | Ticks | Nominal ms | Example |
|---:|---:|---:|---|
| 52 | 1 | 54 | Brain and computer animation |
| 55 | 1 | 54 | Circuit countdown |
| 100 | 1 | 54 | Shared one-shot cleanup |
| 108 | 1 | 54 | Briefcase animation |
| 250 | 4 | 216 | Credo blink |
| 400 | 7 | 378 | Braille and video interface |
| 500 | 9 | 486 | Shared animation |
| 1000 | 18 | 972 | Countdown and instruction checks |
| 3000 | 54 | 2916 | Brain secondary timer |

The briefcase advances one frame per timer callback at 00439B1A. The two SPECIAL.LS files BRIEFLOC.FLC and BRIEFEDG.FLC have 71 ms header speeds. The game's requested 108 ms and the files' 71 ms differ. Compare the animation against a reference before choosing a target.

### Circuit countdown

In timed mode 00475245 converts saved tenths to ticks with floor(tenths × 100 / 55). On exit 004749AC writes floor(ticks × 55 / 100). With no elapsed ticks, starting at 300 tenths gives 299, 298, 297, then stays at 297. This is an arithmetic simulation. Actual play can consume time too. Callback 00475C2F reloads 545 ticks per subsequent stage, nominally 29.43 seconds at 54 ms per tick. The remaining-time calculation at 00476613 budgets 30 seconds per subsequent stage.

Prefer preserving elapsed fractions internally and keeping the existing save unit. Check pause, resume, zero crossing and the final stage before changing the timer provider. Do not replay a burst of missed callbacks after a stall.

### Waiting without progress

The phone has synchronous status waits through 0044273C from 00423119. The plate calls that helper conditionally. Circuit exit at 004755B8 can poll status continuously too. These paths can consume CPU while waiting for a cue. They do not advance a puzzle counter per poll. Test completion, cancellation and loss of focus separately. No playback changes were made.

## Module inventory

Shared P is the puzzle callback at 00441D75. Shared J is the jigsaw callback at 00433E87. Both handle instruction status and a one-shot timer. P can also animate a control. A shared callback does not imply every timer is armed in every variant.

| Slot | Module | Entry | Timer | Timing or input path |
|---:|---|---|---|---|
| 0 | KEYA / KEYW dial | 47A6EC | P | Dial input and timed feedback |
| 1 | JIG | 447C29 | J | Piece selection and placement |
| 2 | Dominoes | 44BEB4 | J | Completion waits use the shared timed pump |
| 3 | KEYG | 478954 | P | Modal input and feedback |
| 4 | Briefcase | 439319 | 439B1A | Two animations, private dispatch at 439DC4 |
| 5 | Braille 1 / 2 | 4793F5 | 47A3D9 | 400 ms display toggle |
| 6 | Circuit | 474AF8 | 475C2F | Timed stages, saved countdown and exit wait |
| 7 | CARD / CARD2 | 47B3A2 | J | Shared piece handling |
| 8 | TEMPL | 49CC05 | J | Piece handling and timed feedback |
| 9 | Gears | 41ABED | P | Wheel and lever delays use the shared timed pump |
| 10 | Brick | 490AE1 | J | Piece handling |
| 11 | ATM | 418568 | J | Drag and drop |
| 12 | Telephone | 422C9D | P | Input, timed feedback and synchronous status waits |
| 13 | Brain | 41061C | 413B1E | 52 ms animation and 3000 ms secondary timer, pointer bounds handled separately |
| 14 | VID | 471015 | 472265 | 400 ms display toggle |
| 15 | Magnetic key | 46E4B0 | 46EB86 | Phases counted from the shared one-second timer |
| 16 | CBRICK | 416A19 | J | Flash sequence waits in 200 ms timed pump steps |
| 17 | CLEVER | 473D84 | J | Pointer tracking and placement |
| 18 | MEAN | 4923F8 | 495590 | Countdown on one-second callbacks with state gates |
| 19 | KEYAZ | 48F318 | P | Letter input and timed feedback |
| 20 | Chess | 48D329 | J | Shared piece handling |
| 21 | Computer | 4546FE | 4564E5 | 500 ms display update, one-second countdown, 52 ms private animation at 4569C0 |
| 22 | Keypad family | 4157FE | P | Variant-dependent entry, modal path gated on argument 2 |
| 23 | Unused | 41424C | — | No-op |
| 24 | Chess 2 | 409987 | J | Board steps use the shared timed pump |
| 25 | Credo | 4976B7 | 498D7F | 250 ms display toggle |
| 26 | Bible 1 / 2 | 456EF7 | P | Text input |
| 27 | Plate | 427C6E | 4288FE | Gated pointer polling and conditional cue wait |
| 28 | PASS | 45EFFD | P | Shared modal controls |
| 29–31 | Unused | 41424C | — | No-op |
