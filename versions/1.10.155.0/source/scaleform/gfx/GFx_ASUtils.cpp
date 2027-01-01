#include <string.h>
#include "scaleform/gfx/gfx_asutils.local.h"
#include "scaleform/kernel/sf_string.h"

static const unsigned char GFxPOSITIVE_ZERO_Bytes[8];
extern const unsigned int mask[4];
namespace Scaleform { namespace GFx { namespace ASUtils { void EscapeWithMask(const char *, unsigned __int64, String *, const unsigned int *); } } }

namespace Scaleform { namespace GFx { namespace ASUtils {

bool IsWhiteSpace(unsigned long c) {
    return c == 32 || (c >= 9 && c <= 13) || (c >= 8192 && c <= 8203) || c == 8232 || c == 8233 || c == 8287 || c == 12288;
}

void EscapeWithMask(const char *psrc, unsigned __int64 length, Scaleform::String *pescapedStr, const unsigned int *escapeMask) {
    char buf[256];
    char *pbuf = buf;
    for (unsigned int i = 0; i < length; ++i) {
        int c = static_cast<unsigned char>(psrc[i]);
        if (&pbuf[4] >= &buf[255]) {
            *pbuf = '\0';
            pescapedStr->AppendString(buf, -1);
            pbuf = buf;
        }
        if (c < 128 && escapeMask[c / 32] & 1 << c % 32) {
            *pbuf++ = c;
        } else {
            int hi = c / 16;
            int lo = c % 16;
            *pbuf++ = '%';
            *pbuf++ = hi + (hi <= 9 ? 48 : 55);
            *pbuf++ = lo + (lo <= 9 ? 48 : 55);
        }
    }
    *pbuf = '\0';
    pescapedStr->AppendString(buf, -1);
}

void Escape(const char *apString, unsigned __int64 aiValue, String *apString2) {
    EscapeWithMask(apString, aiValue, apString2, &mask[0]);
}

void EscapePath(const char *apString, unsigned __int64 aiValue, String *apString2) {
    EscapeWithMask(apString, aiValue, apString2, &mask[0]);
}

}}}  // namespace Scaleform::GFx::ASUtils

void Scaleform::GFx::ASUtils::AS3::Formatter::WriteHexWord(unsigned short v) {
    unsigned char high = v >> 8;
    unsigned char digit = high >> 4;
    if (digit < 10)
        *pBuf = digit + 48;
    else
        *pBuf = digit + 55;
    ++pBuf;
    digit = high & 0xF;
    if (digit < 10)
        *pBuf = digit + 48;
    else
        *pBuf = digit + 55;
    ++pBuf;
    unsigned char low = v;
    digit = low >> 4;
    if (digit < 10)
        *pBuf = digit + 48;
    else
        *pBuf = digit + 55;
    ++pBuf;
    digit = low & 0xF;
    if (digit < 10)
        *pBuf = digit + 48;
    else
        *pBuf = digit + 55;
    ++pBuf;
}

unsigned short Scaleform::GFx::ASUtils::AS3::Formatter::ReadHex(const char *&pStr, const char *end, unsigned char max_chars) {
    const char *start = pStr;
    unsigned short uiValue = 0;
    for (int i = 0; i < max_chars; ++i) {
        const char *pcString = pStr;
        if (pcString >= end)
            break;
        char c = *pcString;
        if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')))
            break;
        pStr = &pcString[1];
        unsigned char digit;
        if (c >= '0' && c <= '9') {
            digit = c - 48;
        } else if (c >= 'A' && c <= 'F') {
            digit = c - 65 + 10;
        } else if (c >= 'a' && c <= 'f')
            digit = c - 97 + 10;
        else
            digit = 0;
        uiValue <<= 4;
        uiValue |= digit;
    }
    if (pStr - start < max_chars)
        pStr = start;
    return uiValue;
}

namespace Scaleform { namespace GFx { namespace ASUtils { namespace AS3 {

void Formatter::WriteHexNibble(unsigned char aucValue) {
    if (aucValue < 10)
        *pBuf = aucValue + 48;
    else
        *pBuf = aucValue + 55;
    ++pBuf;
}

}}}}  // namespace Scaleform::GFx::ASUtils::AS3

namespace Scaleform { namespace GFx { namespace NumberUtil {

double POSITIVE_ZERO() {
    double v;
    memcpy(&v, GFxPOSITIVE_ZERO_Bytes, 8);
    return v;
}

bool IsPOSITIVE_ZERO(double v) {
    return !memcmp(&v, GFxPOSITIVE_ZERO_Bytes, 8);
}

long readDigit(char acValue) {
    if (static_cast<unsigned char>(acValue - 48) <= 9)
        return acValue - 48;
    if (static_cast<unsigned char>(acValue - 97) <= 25)
        return acValue - 87;
    if (static_cast<unsigned char>(acValue - 65) <= 25)
        return acValue - 55;
    return -1;
}

}}}  // namespace Scaleform::GFx::NumberUtil
