
bool s_isUtf8ContinuationByte(int aiValue) {
    return (aiValue & 0xC0) == 128;
}

bool s_isUtf8LeadByte(int aiValue) {
    return (aiValue & 0xC0) == 192;
}

bool s_isPlainAscii(int aiValue) {
    return (~(static_cast<unsigned int>(aiValue) >> 7) & 1) != 0;
}
