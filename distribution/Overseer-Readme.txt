TEX MURPHY — OVERSEER
Windows update 1.0 • Steam edition

This update uses your installed Steam game and its original artwork, movies,
music and save files. It includes the video decoder. You do not need to
install a codec pack, Intel RSX, a Glide wrapper or a separate MIDI driver.

INSTALL

1. Close Overseer. In Steam, open the game's Manage menu and choose Browse
   local files. Back up your saves and the original OVERSEER.EXE outside
   the game folder. Keep a copy of any pre-existing files with matching names.
2. Extract the entire ZIP into the folder containing OVERSEER.EXE. Allow
   Windows to replace the executable. Leave the four included DLL files
   beside it. Keep the original DATA folder and all other game files.
3. Right-click OVERSEER.EXE, choose Properties and open Compatibility.
   The Steam installer may have enabled Windows 95 compatibility and
   Run this program as an administrator. Note the old settings, clear those
   two options and any legacy display overrides for this game, then Apply.
   Launch from Steam or open OVERSEER.EXE directly.

The game still needs write access to its save and configuration folders.
Use a writable Steam library. If Steam repairs or updates the game, it may
restore the original program or compatibility settings.

DISPLAY

The default is a borderless window at desktop resolution. Adaptive Wide
expands the room view and keeps interface proportions. Choose Original 4:3
for the classic frame. Restart the game after changing the aspect ratio.
Movies retain their shape and fit without cropping. Brightness affects
the whole picture. The midpoint restores the original level.

Advanced Preferences offers a hardware renderer and a software fallback.
Turn off Trilinear for sharp, unfiltered textures. Anisotropy requires
filtering. Turn off antialiasing if performance is low.

SOUND

Stereo is the default. For a surround system, configure the speakers in
Windows before launching, then choose 5.1 Surround in Advanced Preferences
and press OK. Positional sounds follow the camera. Narration stays centered.
Movies use their original surround mix when available. Stereo movies play
through the front pair. Unsupported devices fall back to stereo.

Select a MIDI device in Audio for music. If Windows exposes no MIDI output,
music is unavailable. Voices, effects and movies still work.

RESTORE

Close the game and restore the files you backed up, or use Steam's Verify
integrity of game files. Steam may leave additional files behind. Remove
only the extras supplied by this update that were absent before installation.
Restore your prior Compatibility options if needed. Keep your saves.
For a fresh set of display and audio preferences, close the game and rename
%LOCALAPPDATA%\Overseer-Presentation.ini.

THIRD-PARTY SOFTWARE

This update uses replaceable FFmpeg 7.1.6 libraries under the GNU Lesser
General Public License version 2.1 or later. See OVPlay-FFmpeg.txt and
OVPlay-LGPL.txt. FFmpeg-Source contains the source archive and build script.
