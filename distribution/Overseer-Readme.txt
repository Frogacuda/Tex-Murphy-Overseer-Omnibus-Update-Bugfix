TEX MURPHY - OVERSEER
Omnibus Fix v0058 for Windows

This update uses your installed game data. The program is based on the
Steam edition. It includes the video decoder and requires no codec pack,
Intel RSX, Glide wrapper or separate MIDI driver.

INSTALL

1. Close Overseer and open the game folder containing OVERSEER.EXE.
   Back up your saves and any files that share names with the ZIP contents.
2. Extract the entire ZIP into that folder. Keep OVERSEER.EXE in place.
3. Run Overseer-Omnibus-Fix.exe directly or create a shortcut to it.
   Existing Steam and GOG shortcuts may still launch the original program.

Keep the new filename to avoid Windows 95 compatibility settings tied to
the original program path. The game needs write access to its save folder.

DISPLAY

The default is a borderless window at desktop resolution. Adaptive Wide
expands the room view and keeps interface proportions. Choose Original 4:3
for the classic frame. Restart the game after changing the aspect ratio.
Movies retain their shape and fit without cropping. Brightness affects
the whole picture. The midpoint restores the original level.

Advanced Preferences offers a hardware renderer and a software fallback.
Turn off Trilinear for sharp, unfiltered textures. Anisotropy requires
filtering. Software rendering disables anisotropy and multisampling.

CONTROLS

Choose Classic or Modern in Config > Keyboard and press OK. Classic is
the default. Each layout keeps its own bindings. The Modern layout and
the selected scheme are shared across player profiles.

In Modern, press the right mouse button or Space to switch between
pointing and mouse look. You can reassign Movement Toggle. W/S move
forward and back, A/D strafe, and the arrow keys do the same unless
assigned elsewhere. Tap Ctrl to crouch or stand.

During exploration, scroll the wheel to look up or down. The keyboard
uses the active player's pitch bindings, which may vary by profile.

SOUND

Stereo is the default. For a surround system, configure the speakers in
Windows before launching, then choose 5.1 Surround in Advanced Preferences
and press OK. Positional sounds follow the camera. Narration stays centered.
Movies use their original surround mix when available. Stereo movies play
through the front pair. Unsupported devices fall back to stereo.

Music works with the available Windows MIDI devices. The optional music
pack adds HQ Remastered at the top of the Audio device list and works
without a MIDI device. Extract the pack once into the game folder so its
FLAC files are in DATA\HQMUSIC. Leave that folder in place for updates.

RESTORE

Launch the original OVERSEER.EXE to use the previous version. To uninstall
the fix, close the game, remove only files added by this package and restore
any files you backed up. Keep your saves.

SETTINGS

Your settings are in %LOCALAPPDATA%\Overseer\Tex.ini. On first launch the
update imports Tex.ini and Sentry.ini from the game folder and the previous
%LOCALAPPDATA%\Overseer-Presentation.ini. These files stay intact. Saved
games stay in their existing folders.

To repeat the import, close the game and rename the new Tex.ini as a backup.
To reset only display, speaker layout and MIDI output, back up the new file
and remove its [Presentation] and [Audio] sections while the game is closed.

THIRD-PARTY SOFTWARE

The program includes MPEG-2, AC-3 and FLAC decoding. Keep Changes.txt,
MPEG2-LICENSE.txt, MPEG2-NOTICE.txt and AC3-LICENSE.txt with the program.
The FLAC reader is dr_flac by David Reid (MIT-0).
