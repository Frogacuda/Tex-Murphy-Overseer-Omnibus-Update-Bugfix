struct WaveHeader {
    int riff, fileSize, wave, fmt, formatSize;
    unsigned short encoding, channels;
    int sampleRate, byteRate;
    unsigned short align, bits;
    int data, dataSize;
};
extern "C" int ReadSceneWaveHeader(void* bytes,WaveHeader* out) {
    struct { unsigned char* base; WaveHeader defaults; WaveHeader* header; int offset, limit; } local;
    local.offset = 0;
    local.header = (WaveHeader*)bytes;
    local.defaults.riff = 'FFIR';
    local.defaults.fileSize = 0;
    local.defaults.wave = 'EVAW';
    local.defaults.fmt = ' tmf';
    local.defaults.formatSize = 16;
    local.defaults.encoding = 1;
    local.defaults.channels = 1;
    local.defaults.sampleRate = 22050;
    local.defaults.byteRate = 44100;
    local.defaults.align = 2;
    local.defaults.bits = 16;
    local.defaults.data = 'atad';
    local.defaults.dataSize = 0;
    *out = local.defaults;
    if (local.header->wave == 'EVAW') {
        local.limit = local.header->fileSize;
        local.base = (unsigned char*)local.header;
        while (((WaveHeader*)(local.base+local.offset))->fmt != ' tmf' && local.offset < local.limit)
            local.offset = ((WaveHeader*)(local.base+local.offset))->formatSize + (unsigned)local.offset + 8;
        if (local.offset > local.limit) return 0;
        local.header = (WaveHeader*)(local.base+local.offset);
        out->channels = local.header->channels;
        out->sampleRate = local.header->sampleRate;
        out->byteRate = local.header->byteRate;
        out->align = local.header->align;
        out->bits = local.header->bits;
        local.offset = ((WaveHeader*)(local.base+local.offset))->formatSize - 16 + (unsigned)local.offset;
        while (((WaveHeader*)(local.base+local.offset))->data != 'atad' && local.offset < local.limit)
            local.offset = ((WaveHeader*)(local.base+local.offset))->dataSize + (unsigned)local.offset + 8;
        if (local.offset > local.limit) return 0;
        out->dataSize = ((WaveHeader*)(local.base+local.offset))->dataSize;
        out->fileSize = local.limit;
        return local.offset + sizeof(WaveHeader);
    }
    return 0;
}
