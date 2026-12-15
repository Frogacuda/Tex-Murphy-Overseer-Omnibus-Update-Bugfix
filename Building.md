# Building Omnibus for Windows

Use PowerShell 7 in an x86 Visual Studio developer prompt. Install the C++17 compiler, x86 MASM, Windows SDK with fxc, Git and Node.js 18 or newer. The runtime targets x86 with SSE2 and Direct3D 11.

## External inputs

- GameDir points to Steam build 478885 with the original OVERSEER.EXE, DATA and music tables. The script verifies the executable hash.
- InputRoot contains Tex Murphy - Overseer (USA).iso and the licensed toolchains/vc42 compiler and linker. Keep the CRT source kit at toolchains/vc42-sources/CRT/SRC for retail recovery work.
- Check out [Ittiam libmpeg2](https://github.com/ittiam-systems/libmpeg2) at 57a679f1e252b2c1f97e32dcdea968837b68aa73 and [codec-ac3](https://github.com/pschatzmann/codec-ac3) at b0fc07e0acf674f38d3d90accd1089c6b19b5e32. The build exports these commits into a fresh directory. Local codec edits are ignored. The FLAC reader is checked in.

## Build and test

```powershell
./Build.ps1 -GameDir 'D:/Games/Overseer' -InputRoot 'D:/OverseerInputs' -Mpeg2 'D:/Code/libmpeg2' -Ac3 'D:/Code/codec-ac3'
./Test-Music.ps1
```

Build.ps1 checks the recovered DVD objects against the ISO, compares the reconstructed Steam code with the original program and builds audio, MIDI, shaders and the native player. Use -ReuseDvd only with an unchanged, verified steam/work directory. Rebuild from the ISO after editing legacy sources.

The integrated tests need the installed game data and a working Windows desktop. The movie inventory runs six workers. Test-Music.ps1 uses a private extraction of the sample ZIP and requires an audio output. Each build uses its own directory under build. Wait for the Verified build message and use that exact directory when packaging.

## Package

```powershell
./Package.ps1 -BuildDir './build/native-<guid>' -Destination 'D:/Releases/v0058'
```

The packager checks the executable imports and compares the release labels in the player guide and decoder notices. It verifies the file list and SHA-256 hashes before and after ZIP extraction. It refuses to overwrite an existing package. The executable has an embedded manifest. Ship the readme and decoder notices with it.

Run `./Join-Music.ps1` to assemble and verify the optional [sample music ZIP](archives/README.md). To make a separate copy from approved masters, run Package-Music.ps1 with -Source pointing to the eight FLACs and CC-BY-4.0.txt, and -Destination pointing to an empty output directory. See [Recorded music](Recorded-Music.md) for timing and credits.
