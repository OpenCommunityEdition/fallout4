
bool s_isUtf8ContinuationByte(int aiValue) {
    return (aiValue & 0xC0) == 128;
}

bool s_isUtf8LeadByte(int aiValue) {
    return (aiValue & 0xC0) == 192;
}

bool s_isPlainAscii(int aiValue) {
    return (~(static_cast<unsigned int>(aiValue) >> 7) & 1) != 0;
}

namespace hkUtf8 {

int strLen(const char *str) {
    int count = 0;
    char c = *str;
    while (c) {
        if ((c & 0xC0) != 128)
            ++count;
        ++str;
        c = *str;
    }
    return count;
}

}  // namespace hkUtf8
