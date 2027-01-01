#include <string.h>
#include "bsanimation/bshknontransformcontroller.h"
#include "bscore/win32/bsstring_win32.h"

namespace BSStringUtilities { bool FindStrippedEnds(const char *apString, unsigned __int64 &aruiStart, unsigned __int64 &aruiEnd); }

bool BShkNonTransformController::ConstructionInfo::SetString(char *apDest, const char *apSource, unsigned int auiCount,
    unsigned int auiSize) {
    *apDest = '\0';
    bool bres = auiCount < 127;
    if (bres) {
        char ctempA[128];
        unsigned __int64 uistart = auiCount;
        BSstrncpy(ctempA, apSource, uistart);
        ctempA[uistart] = '\0';
        unsigned __int64 uiend;
        unsigned __int64 uisrcSize;
        bres = BSStringUtilities::FindStrippedEnds(ctempA, uiend, uisrcSize);
        if (bres) {
            unsigned __int64 length = uisrcSize - uiend + 1;
            bres = length < auiSize - 1;
            if (bres) {
                BSstrncpy(apDest, &ctempA[uiend], length);
                apDest[length] = '\0';
            }
        }
    }
    return bres;
}
