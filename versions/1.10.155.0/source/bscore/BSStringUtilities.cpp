#include <string.h>
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"

namespace BSStringUtilities {

bool IsWhitespace(char acTestChar) {
    switch (acTestChar) {
    case '\t':
    case '\n':
    case '\r':
    case ' ':
        return true;
    default:
        return false;
    }
}

bool IsWhitespaceString(const char *apcTestString) {
    bool bonlyWS = true;
    while (bonlyWS) {
        if (!apcTestString || !*apcTestString)
            break;
        char c = *apcTestString;
        bonlyWS = c == ' ' || c == '\t' || c == '\n' || c == '\r';
        ++apcTestString;
    }
    return bonlyWS;
}

bool IsNumericString(const char *apTestString) {
    bool bfirstChar = true;
    bool bfoundPeriod = false;
    bool bonlyNumeric = true;
    while (bfirstChar) {
        if (!apTestString || !*apTestString)
            break;
        char ctest = *apTestString;
        if (ctest == '.') {
            bfirstChar = !bfoundPeriod;
            bfoundPeriod = true;
        } else {
            bfirstChar = (ctest >= '0' && ctest <= '9') || (bonlyNumeric && ctest == '-');
        }
        ++apTestString;
        bonlyNumeric = false;
    }
    return bfirstChar;
}

char *Rstrip(char *apString) {
    unsigned __int64 ilength = BSstrlen(apString);
    while (ilength >= 1) {
        char c = apString[ilength - 1];
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r')
            break;
        --ilength;
    }
    apString[ilength] = '\0';
    return apString;
}

bool FindStrippedEnds(const char *apString, unsigned __int64 &aruiStart, unsigned __int64 &aruiEnd) {
    bool found = false;
    if (apString) {
        unsigned __int64 uistart = BSstrlen(apString);
        unsigned __int64 uistrLen = 0;
        unsigned __int64 uiend = uistart;
        for (unsigned __int64 uipos = 0; uipos < uistart; ++uipos) {
            switch (apString[uipos]) {
            case '\t':
            case '\n':
            case '\r':
            case ' ':
                break;
            default:
                uiend = BSMIN(uiend, uipos);
                uistrLen = BSMAX(uistrLen, uipos);
                break;
            }
        }
        if (uiend <= uistrLen && uiend < uistart) {
            aruiStart = uiend;
            aruiEnd = uistrLen;
            found = true;
        }
    }
    return found;
}

}  // namespace BSStringUtilities
