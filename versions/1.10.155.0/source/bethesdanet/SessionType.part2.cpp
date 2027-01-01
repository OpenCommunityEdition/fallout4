#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de650
// ?AccountScopeStringToEnum@SessionType@bnet@@YA?AW4AccountScope@12@PEBD@Z
namespace f4m_1426de660 {
extern "C" int impl_StringUtil_AsciiCaseCompare(void* self, const char* name);

extern "C" const char DAT_1430591f8[];
extern "C" const char DAT_143059238[];
extern "C" const char DAT_143079358[];
extern "C" const char DAT_1430711d8[];
extern "C" const char DAT_143071200[];
extern "C" const char DAT_143079370[];
extern "C" const char DAT_143079380[];
extern "C" const char DAT_143059210[];

extern "C" int bnet_SessionType_AccountScopeStringToEnum(void* self)
{
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_1430591f8) == 0) {
        return 0;
    }
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_143059238) == 0) {
        return 1;
    }
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_143079358) == 0) {
        return 2;
    }
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_1430711d8) == 0) {
        return 2;
    }
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_143071200) == 0) {
        return 4;
    }
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_143079370) == 0) {
        return 5;
    }
    if (impl_StringUtil_AsciiCaseCompare(self, DAT_143079380) == 0) {
        return 6;
    }
    int r = impl_StringUtil_AsciiCaseCompare(self, DAT_143059210) != 0;
    return r + 7;
}
}   // namespace f4m_1426de660
