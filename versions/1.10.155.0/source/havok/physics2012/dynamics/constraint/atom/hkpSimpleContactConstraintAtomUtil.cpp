
int atomSizeRoundUp(int aiValue) {
    if (aiValue <= 16)
        return 16;
    if (aiValue <= 32)
        return 32;
    if (aiValue <= 48)
        return 48;
    if (aiValue <= 64)
        return 64;
    if (aiValue <= 96)
        return 96;
    if (aiValue <= 128)
        return 128;
    if (aiValue <= 160)
        return 160;
    if (aiValue <= 192)
        return 192;
    if (aiValue <= 256)
        return 256;
    if (aiValue <= 320)
        return 320;
    if (aiValue <= 512)
        return 512;
    if (aiValue <= 640)
        return 640;
    if (aiValue <= 1024)
        return 1024;
    if (aiValue <= 2048)
        return 2048;
    if (aiValue <= 0x1000)
        return 0x1000;
    return aiValue <= 0x2000 ? 0x2000 : aiValue;
}
