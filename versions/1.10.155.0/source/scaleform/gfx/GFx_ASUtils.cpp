#include "scaleform/gfx/gfx_asutils.local.h"

extern const unsigned int mask[4];
namespace Scaleform { namespace GFx { namespace ASUtils { void EscapeWithMask(const char *, unsigned __int64, String *, const unsigned int *); } } }

namespace Scaleform { namespace GFx { namespace ASUtils {

void Escape(const char *apString, unsigned __int64 aiValue, String *apString2) {
    EscapeWithMask(apString, aiValue, apString2, &mask[0]);
}

void EscapePath(const char *apString, unsigned __int64 aiValue, String *apString2) {
    EscapeWithMask(apString, aiValue, apString2, &mask[0]);
}

}}}  // namespace Scaleform::GFx::ASUtils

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
