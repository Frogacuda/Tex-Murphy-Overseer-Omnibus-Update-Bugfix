typedef void* WindowHandle;
typedef int (__stdcall *WindowVisitor)(WindowHandle, long);
extern "C" {
__declspec(dllimport) int __stdcall EnumWindows(WindowVisitor, long);
__declspec(dllimport) WindowHandle __stdcall GetDlgItem(WindowHandle, int);
__declspec(dllimport) long __stdcall SendMessageA(WindowHandle, unsigned, unsigned, long);
__declspec(dllimport) int __stdcall IsWindow(WindowHandle);
__declspec(dllimport) int __stdcall BringWindowToTop(WindowHandle);
__declspec(dllimport) void __stdcall Sleep(unsigned);
__declspec(dllimport) int __stdcall PostMessageA(WindowHandle, unsigned, unsigned, long);
int __stdcall VisitWindow460872(WindowHandle, long);
int __stdcall VisitWindow4609BC(WindowHandle, long);

void EnumerateWindowList(long context) { EnumWindows(VisitWindow460872, context); }
void EnumerateOtherWindows(long context) { EnumWindows(VisitWindow4609BC, context); }

enum { WindowListId = 0xabe, DeleteString = 0x182, SetSelection = 0x186,
       GetSelection = 0x188, GetCount = 0x18b, GetItemData = 0x199 };

void PruneWindowList(WindowHandle dialog) {
    struct { int count; long item; WindowHandle list; } state;
    state.list = GetDlgItem(dialog, WindowListId);
    state.count = SendMessageA(state.list, GetCount, 0, 0);
    while (state.count > 0) {
        state.item = SendMessageA(state.list, GetItemData, state.count - 1, 0);
        if (state.item == -1 || !IsWindow((WindowHandle)state.item))
            SendMessageA(state.list, DeleteString, state.count - 1, 0);
        --state.count;
    }
}

void CloseSelectedWindow(WindowHandle dialog) {
    struct { WindowHandle window; int selection; WindowHandle list; } state;
    state.list = GetDlgItem(dialog, WindowListId);
    state.selection = SendMessageA(state.list, GetSelection, 0, 0);
    if (state.selection < 0) return;
    state.window = (WindowHandle)SendMessageA(state.list, GetItemData, state.selection, 0);
    BringWindowToTop(state.window);
    Sleep(100);
    PostMessageA(state.window, 0x10, 0, 0);
    SendMessageA(state.list, SetSelection, -1, 0);
}
}

extern "C" {
__declspec(dllimport) int __stdcall GetWindowTextA(WindowHandle, char*, int);
__declspec(dllimport) int __stdcall IsWindowVisible(WindowHandle);
__declspec(dllimport) int __stdcall lstrlenA(const char*);
char* strstr(const char*, const char*);
extern char excludedTitleParts[], markedTitleParts[];
extern WindowHandle windowListOwner;
extern int windowListStatus, windowListDetail;

int ContainsListedText(const char* title, const char* parts) {
    while (*parts) {
        if (strstr(title, parts)) return 1;
        parts += lstrlenA(parts) + 1;
    }
    return 0;
}

int __stdcall VisitWindow460872(WindowHandle window, long dialog) {
    struct { int item; char title[128]; WindowHandle list; } state;
    if (window != windowListOwner) {
        GetWindowTextA(window, state.title + 1, 127);
        if (state.title[1]) {
            if (ContainsListedText(state.title + 1, excludedTitleParts)) {
                return 1;
            } else {
                if (ContainsListedText(state.title + 1, markedTitleParts)) {
                    state.title[0] = 'b';
                    if (windowListStatus < 1) windowListStatus = 1;
                } else {
                    if (windowListDetail < 3 && !IsWindowVisible(window)) return 1;
                    if (windowListStatus < 0) windowListStatus = 0;
                    state.title[0] = 'o';
                }
                state.list = GetDlgItem((WindowHandle)dialog, WindowListId);
                state.item = SendMessageA(state.list, 0x180, 0, (long)state.title);
                SendMessageA(state.list, 0x19a, state.item, (long)window);
            }
        }
    }
    return 1;
}
}
