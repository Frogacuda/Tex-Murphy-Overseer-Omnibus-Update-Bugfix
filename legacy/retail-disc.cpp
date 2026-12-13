// Retail DVD drive and volume selection. These routines preserve the original Win32 calls.
extern "C" {
    __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char* root);
    __declspec(dllimport) unsigned int __stdcall SetErrorMode(unsigned int mode);
    __declspec(dllimport) int __stdcall GetVolumeInformationA(
        const char* root, char* label, unsigned long labelLength, unsigned long* serial,
        unsigned long* maximumComponent, unsigned long* flags, char* filesystem, unsigned long filesystemLength);

    char* __cdecl strcpy(char* destination, const char* source);
    int __cdecl strcmp(const char* left, const char* right);
}
#pragma intrinsic(strcpy, strcmp)

enum DriveType { FixedDrive = 3, RemoteDrive = 4, OpticalDrive = 5 };
enum ErrorMode { SuppressCriticalErrorDialog = 1 };

int __cdecl ReadOpticalLabel(char letter, char* destination)
{
    struct {
        unsigned int errorMode;
        unsigned long flags;
        char filesystem[64];
        int read;
        unsigned long maximumComponent;
        char label[64];
        unsigned long serial;
        char root[4];
        unsigned long unused;
    } volume;
    volume.read = 0;
    volume.root[0] = letter;
    volume.root[1] = ':';
    volume.root[2] = '\\';
    volume.root[3] = 0;
    if (GetDriveTypeA(volume.root) == OpticalDrive) {
        volume.errorMode = SetErrorMode(SuppressCriticalErrorDialog);
        volume.read = GetVolumeInformationA(volume.root, volume.label, sizeof(volume.label), &volume.serial,
            &volume.maximumComponent, &volume.flags, volume.filesystem, sizeof(volume.filesystem));
        SetErrorMode(volume.errorMode);
        if (volume.read) {
            strcpy(destination, volume.label);
        }
    }
    return volume.read;
}

int __cdecl IsFixedDrive(char letter)
{
    char root[4];
    root[0] = letter;
    root[1] = ':';
    root[2] = '\\';
    root[3] = 0;
    if (GetDriveTypeA(root) == FixedDrive) {
        return 1;
    }
    return 0;
}

int __cdecl IsRemoteDrive(char letter)
{
    char root[4];
    root[0] = letter;
    root[1] = ':';
    root[2] = '\\';
    root[3] = 0;
    if (GetDriveTypeA(root) == RemoteDrive) {
        return 1;
    }
    return 0;
}

int __cdecl IsOpticalDrive(char letter)
{
    char root[4];
    root[0] = letter;
    root[1] = ':';
    root[2] = '\\';
    root[3] = 0;
    if (GetDriveTypeA(root) == OpticalDrive) {
        return 1;
    }
    return 0;
}

int __cdecl ListOpticalDrives(char* letters)
{
    struct {
        int count;
        char root[4];
        int index;
    } volume;
    volume.count = 0;
    volume.root[0] = 'C';
    volume.root[1] = ':';
    volume.root[2] = '\\';
    volume.root[3] = 0;
    for (volume.index = 0; volume.index < 24; ++volume.index) {
        if (GetDriveTypeA(volume.root) == OpticalDrive) {
            letters[volume.count] = volume.root[0];
            ++volume.count;
            letters[volume.count] = 0;
        }
        ++volume.root[0];
    }
    return volume.count;
}

char __cdecl FindOpticalDisc(const char* label)
{
    struct {
        unsigned int errorMode;
        unsigned long flags;
        char filesystem[64];
        int read;
        unsigned long maximumComponent;
        char root[4];
        unsigned char unknown4C[4];
        int index;
        char label[64];
        unsigned long serial;
    } volume;
    volume.root[0] = 'C';
    volume.root[1] = ':';
    volume.root[2] = '\\';
    volume.root[3] = 0;
    for (volume.index = 0; volume.index < 24; ++volume.index) {
        if (GetDriveTypeA(volume.root) == OpticalDrive) {
            volume.errorMode = SetErrorMode(SuppressCriticalErrorDialog);
            volume.read = GetVolumeInformationA(volume.root, volume.label, sizeof(volume.label), &volume.serial,
                &volume.maximumComponent, &volume.flags, volume.filesystem, sizeof(volume.filesystem));
            SetErrorMode(volume.errorMode);
            if (volume.read && !strcmp(volume.label, label)) {
                return volume.root[0];
            }
        }
        ++volume.root[0];
    }
    return 0;
}
