#pragma once
#include "layout.h"
#include <windows.h>
#include <mmsystem.h>
#include <mmreg.h>
#include <audioclient.h>
#include <mmdeviceapi.h>
#include <wrl/client.h>

namespace overseer
{
// The caller already initialized COM. A missing endpoint query must not
// prevent the legacy mapper (including Wine) from opening a supported rate.
inline unsigned endpointRate(unsigned &mask)
{
    mask = 0;
    using Microsoft::WRL::ComPtr;
    ComPtr<IMMDeviceEnumerator> devices;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioClient> client;
    WAVEFORMATEX *fmt = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&devices))) ||
        FAILED(devices->GetDefaultAudioEndpoint(eRender, eMultimedia, &device)) ||
        FAILED(
            device->Activate(__uuidof(IAudioClient), CLSCTX_INPROC_SERVER, nullptr, (void **)client.GetAddressOf())) ||
        FAILED(client->GetMixFormat(&fmt)) || !fmt)
        return 0;
    unsigned hz = fmt->nSamplesPerSec;
    if (fmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE && fmt->cbSize >= 22)
        mask = surroundMask(fmt->nChannels, reinterpret_cast<WAVEFORMATEXTENSIBLE *>(fmt)->dwChannelMask);
    CoTaskMemFree(fmt);
    return hz;
}
inline WAVEFORMATEXTENSIBLE waveFormat(unsigned rate, unsigned mask, bool floating = false)
{
    unsigned channels = mask ? 6 : 2;
    WAVEFORMATEXTENSIBLE format{};
    auto &fmt = format.Format;
    WORD bits = floating ? 32 : 16;
    WORD align = WORD(channels * bits / 8);
    WORD type = floating ? WAVE_FORMAT_IEEE_FLOAT : WAVE_FORMAT_PCM;
    fmt = {type, WORD(channels), rate, rate * align, align, bits, 0};
    if (mask)
    {
        fmt.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
        fmt.cbSize = 22;
        format.Samples.wValidBitsPerSample = bits;
        format.dwChannelMask = mask;
        format.SubFormat = {type, 0, 0x10, {0x80,0,0,0xaa,0,0x38,0x9b,0x71}};
    }
    return format;
}
} // namespace overseer
