// Retail US DVD recovery probe. This is a partial layout for a compiler test.
// OVERSEER.EXE SHA-256:
// DDCD4A2E907B976A14232F9DD9B63B8EBF5D6A836C8C58DD2D0DFD6C2C2F5D71
// Export 49: ?Bottom@Window@@QAEHXZ, RVA 0x16C0, file offset 0xAC0.
// Retail body (33 bytes):
// 55 8B EC 83 EC 04 53 56 57 89 4D FC E9 00 00 00 00
// 8B 45 FC 8B 40 20 E9 00 00 00 00 5F 5E 5B C9 C3
//
// Modern x86 MSVC 14.51, cl /c /Od /GS- /Zl window-bottom.cpp,
// produces the same decorated symbol and field load in a 17-byte body.
// The next compiler candidate is Visual C++ 4.2 (x86 compiler 10.20).
class Window {
    unsigned char unknownPrefix[0x20];
    int bottom;

public:
    int Bottom();
};

int Window::Bottom()
{
    return bottom;
}
