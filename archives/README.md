# Private reference archives

**DVD-US-source.zip** contains 410 files from the US DVD recovery repository at 6a3ec85a4cc87e58fc1c47ee9949289eade64bdf. The code is a byte-verified reconstruction of the retail executable. It does not establish the original developers’ source text or comments. The archive includes the implementation files, recovery scripts, inventories and notes. It excludes the Steam tree, allocation spreadsheets, disc image, game data and compiler. The active build reads legacy directly.

**HQMUSIC.zip** is a separate sample pack for private listening and testing. Extract beside the game executable. It provides eight stereo 48 kHz FLAC recordings in DATA/HQMUSIC, the attribution and CC BY 4.0 text. Keep the recordings private pending rights review. No music files are needed to build the executable.

The repository stores the music ZIP in three consecutive parts of at most 40 MiB each. From the repository root run `./Join-Music.ps1` with PowerShell 7. It joins the parts in order, verifies the original SHA-256 digest and writes `archives/HQMUSIC.zip`. Extract the assembled ZIP only. The game and the normal distribution still use the same files. Test-Music.ps1 joins the parts automatically when using its default archive.

Both reference packages are available offline in a normal clone. Git ignores the assembled music ZIP. Use the adjacent .sha256 files to verify either package.
