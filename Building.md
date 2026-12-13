# Building the Windows update

## Inputs

Use Windows, PowerShell 7, Node.js 18 or later and the x86 Visual Studio developer prompt. Install the C++ compiler, x86 MASM and Windows SDK with fxc. The modern modules use C++17. The original code also needs the licensed Visual C++ 4.2 tools and CRT source kit.

Keep these external inputs outside Git.

- **GameDir** is a complete, unmodified Steam installation containing OVERSEER.EXE, DATA, MUSIC.LS and MUSICTBL.LS. Use a separate stock copy when testing the replacement.
- **InputRoot** contains Tex Murphy - Overseer (USA).iso, toolchains/vc42/CL.EXE, toolchains/vc42/LINK.EXE and toolchains/vc42-sources/CRT/SRC.
- **FFmpeg** uses the unmodified [7.1.6 source](https://ffmpeg.org/releases/ffmpeg-7.1.6.tar.xz). The release ZIP also supplies the archive in FFmpeg-Source. Place it in steam/render/build. Use MSYS2 bash and make from the developer environment. The build script verifies the archive checksum. Use a short path without spaces for the FFmpeg build if required by make.

## Build

From an x86 developer prompt with PowerShell 7, set the game and input paths for your machine. Run the FFmpeg step once on a new checkout. Reuse the matching FFmpeg headers, import libraries and DLLs for subsequent builds.

```powershell
$game = 'D:/SteamLibrary/steamapps/common/Overseer'
$inputs = 'D:/OverseerInputs'
Push-Location steam/render
try {
    & C:/msys64/usr/bin/bash.exe ffbuild.sh
    if ($LASTEXITCODE) { throw 'FFmpeg build failed' }
} finally { Pop-Location }
./Build.ps1 -GameDir $game -InputRoot $inputs -FullMovies
./Package.ps1
```

Build.ps1 checks the input executable before processing any game assets. The Steam code is assembled from the shared game objects, Steam-specific routines and placement tables. The linker checks the complete code range before replacing device services. The build produces steam/render/build/Overseer.Current.exe. Use -ReuseDvd only when the existing steam/work object cache matches the legacy sources and toolchain. Omit -FullMovies for the shorter test suite.

The standard suite covers scene materials, panels, settings, timing, movies, surround routing, audio queues and the original eight scores. It opens a local audio device for muted video playback. The full movie pass also checks picture counts and field flags against steam/render/movie-fields.csv.

## Package

Package.ps1 checks the tested executable and builds a new ZIP in out. Supply -Destination to choose another empty release directory. An existing archive is never overwritten. The script extracts the result and compares every file with its staging copy. It does not write into Steam. Include all files in the ZIP when distributing the update. Keep the four FFmpeg libraries replaceable and ship their source archive, build script, notices and license with the package.

For a Steam depot release, remove the old installer actions that set legacy compatibility flags or install obsolete audio and video components. Existing installations may retain per-user compatibility settings. See the [player guide](distribution/Overseer-Readme.txt). Do not ship debug logs, test saves, compiler tools or reference media.

## Release checks

Use a separate writable game folder. Check a fresh start and an existing save, transitions through a movie and a dialogue hold, inventory dragging, and a return to the room after changing focus. Check Original 4:3 and Adaptive Wide, both renderers, and a surround endpoint with a known channel layout. A successful offline decode cannot verify speaker wiring or game progression.

Optional diagnostic variables OVERSEER_RENDER_LOG, OVERSEER_AUDIO_LOG and OVERSEER_MIDI_LOG take writable file paths. Leave them unset for normal play.
