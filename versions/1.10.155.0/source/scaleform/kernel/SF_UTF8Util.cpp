
namespace Scaleform { namespace UTF8Util {

int GetEncodeCharSize(unsigned long aiValue) {
    if (aiValue <= 127)
        return 1;
    if (aiValue <= 2047)
        return 2;
    if (aiValue <= 0xFFFF)
        return 3;
    if (aiValue <= 0x1FFFFF)
        return 4;
    if (aiValue <= 0x3FFFFFF)
        return 5;
    int iValue = 0;
    if (aiValue <= 0x7FFFFFFF)
        iValue = 6;
    return iValue;
}

void EncodeChar(char *apString, __int64 *apValue, unsigned long aiValue) {
    if (aiValue <= 127) {
        apString[*apValue] = aiValue;
        ++*apValue;
    } else if (aiValue <= 2047) {
        apString[*apValue] = aiValue >> 6 | 0xC0;
        ++*apValue;
        apString[*apValue] = (static_cast<unsigned char>(aiValue) & 0x3F) | 0x80;
        ++*apValue;
    } else if (aiValue <= 0xFFFF) {
        apString[*apValue] = aiValue >> 12 | 0xE0;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 6) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = (static_cast<unsigned char>(aiValue) & 0x3F) | 0x80;
        ++*apValue;
    } else if (aiValue <= 0x1FFFFF) {
        apString[*apValue] = aiValue >> 18 | 0xF0;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 12) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 6) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = (static_cast<unsigned char>(aiValue) & 0x3F) | 0x80;
        ++*apValue;
    } else if (aiValue <= 0x3FFFFFF) {
        apString[*apValue] = aiValue >> 24 | 0xF8;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 18) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 12) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 6) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = (static_cast<unsigned char>(aiValue) & 0x3F) | 0x80;
        ++*apValue;
    } else if (aiValue <= 0x7FFFFFFF) {
        apString[*apValue] = aiValue >> 30 | 0xFC;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 24) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 18) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 12) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = ((aiValue >> 6) & 0x3F) | 0x80;
        ++*apValue;
        apString[*apValue] = (static_cast<unsigned char>(aiValue) & 0x3F) | 0x80;
        ++*apValue;
    }
}

}}  // namespace Scaleform::UTF8Util
