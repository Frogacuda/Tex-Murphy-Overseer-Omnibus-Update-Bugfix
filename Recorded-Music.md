# Recorded music

For a source checkout, run `./Join-Music.ps1` first. Extract HQMUSIC.zip beside the executable to populate DATA\HQMUSIC. Select HQ Remastered in the Audio device list or choose a named Windows MIDI port. A saved port preference takes precedence. With no saved choice the player prefers recordings when at least one recognized track is installed. Removing the folder restores MIDI. The master and music sliders and mute settings still apply.

The eight files are ALCATRAZ, ANASAZI, BAKSRCH, GIDEON, LABSRCH, LAWORDER, PITHEME1 and PITHEME2 with the .flac extension. Encode the approved full-dynamics WAVs as stereo 48 kHz, 16-bit FLAC with high-pass triangular dither. Keep the exact start and two seconds of release audio after the final score tick. Do not trim silence, normalize sections separately or add lead-in. The recordings remain separate from the base package.

The original HMI sequences determine triggers, section IDs and duration. A background task decodes the current score into one stereo PCM allocation (19.8 to 71.1 MB) and closes the file. The cache survives pauses, jumps and restarts. Selecting a different score or shutting down the driver releases it. Missing or invalid recordings and device failures fall back to MIDI, or silent timing without a MIDI port.

The music worker queues four 20 ms buffers (80 ms total) and dispatches events from completed audio frames. Each tick spans 400 stereo frames. Jumps keep submitted audio intact. The first free sample starts the destination marker. For 250 ms (12,000 stereo frames) the outgoing phrase continues with a complementary smoothstep fade. A second jump during that interval fades from the mix already in progress. The new phrase advances at normal speed throughout.

Run Test-Music.ps1 after Build.ps1 to check all eight recordings against the score markers, queue duration, crossfades, cached restarts and playback callbacks. Tests use a private copy of the music archive.

## Private audition credits

Original Overseer music rendered offline from the game scores using Windows General MIDI sounds, with selected acoustic percussion, revised balances and shared studio reflections. Acoustic strikes adapted from Wilkinson Audio, Naked Drums (trimmed, resampled, dynamically layered and mixed), https://github.com/sfzinstruments/WilkinsonAudio.NakedDrums at 407732a548606ac715ad8f3fbac63d9f4df77c0d, CC BY 4.0 https://creativecommons.org/licenses/by/4.0/. Keep these credits with the recordings. Review the rights to the source music and instrument renders before external distribution.

The embedded dr_flac decoder is by David Reid, MIT-0. See steam/midi/dr_flac.h. No player-installed music codec or synthesizer is needed for the recorded option.
