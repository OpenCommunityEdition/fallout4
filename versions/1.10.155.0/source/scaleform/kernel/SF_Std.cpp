#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace Scaleform {

int SFstricmp(const char *apString, const char *apString2) {
    return _stricmp(apString, apString2);
}

int SFstrnicmp(const char *apString, const char *apString2, unsigned __int64 aiValue) {
    return _strnicmp(apString, apString2, aiValue);
}

unsigned __int64 SFwcslen(const wchar_t *apValue) {
    unsigned __int64 uiValue = 0xFFFFFFFFFFFFFFFF;
    do {
        ++uiValue;
    } while (apValue[uiValue] != 0);
    return uiValue;
}

}  // namespace Scaleform
