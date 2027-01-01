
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

}}  // namespace Scaleform::UTF8Util
