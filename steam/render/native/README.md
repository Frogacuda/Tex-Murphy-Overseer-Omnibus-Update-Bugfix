# Native DVD playback

See [Building.md](../../../Building.md) for inputs and commands. The inventory check uses six independent processes to test different clips. Open and seek prime the buffers synchronously. During playback one worker reads DVD packs, decodes both streams and filters the pictures. The presentation thread takes completed batches, owns all submitted audio headers and selects the current field. Refill targets remain 200 ms of picture and 250 ms of audio. Closing the stream stops and joins the worker before releasing decoder state. The CPU baseline remains SSE2.

## Playback

The sector reader extracts 720 by 480 MPEG-2 and 48 kHz AC-3. Numbered DVD movies start at a common origin, with timing derived from field flags and sample counts. The player presents 60 fields per second. A 24-tap filter converts 48,048 source samples to 48,000 output samples per wall second. Stereo is the default. Surround preserves the original six channels on supported endpoints.

The deblocker smooths small luma steps at 8-pixel boundaries and keeps interlaced rows in their own field. The deeper shadow treatment keeps nominal black and white fixed. Conversion uses the existing DVD matrix. The original movie scaling, compositor and user gamma control remain in effect.

Two known displaced packs are corrected in memory. Damaged picture rows use references or neighboring field lines. Bad AC-3 frames retain their original duration with a short fade. Seeking rebuilds audio history and decodes forward from a preceding intra picture. Long seeks still scan from the start. A failed seek preserves the old stream.

## Test scope

The inventory checks all 616 Steam movies against movie-fields.csv, with seven damaged audio frames and two repaired packs. The adapter tests cover compositor transitions and the final dialogue hold. ThreadTest blocks file reads for 120 ms per pass, checks buffered presentation and exercises pause, seek and shutdown. A physical surround endpoint and extended playthrough remain manual checks. Test with the supplied movie set only. This is not a general-purpose media player.

## Unattended playback test

Set OVERSEER_LONG_MOVIE_TEST=1 before building to run C26.002 in real time. IdleTest uses a muted message-only window, simulated foreground ownership and a private counter for power requests. It sends a screen-saver command to that window every minute and checks that all seven are consumed during playback. After the last picture it verifies that the same command reaches the fallback handler. No keyboard or mouse input drives the test. The runtime audit checks the linked default system-command path independently.
