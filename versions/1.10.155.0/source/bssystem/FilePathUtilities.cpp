#include <string.h>
#include "bscore/bsstring.h"

namespace { unsigned __int64 FindLastSlash(const char *apDirPath); }

namespace FilePathUtilities {

bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName) {
    bool bResult = false;
    unsigned __int64 uiIndexToLastSlash = FindLastSlash(apFilePath);
    if (uiIndexToLastSlash < 0xffffffffffffffff) {
        arsDirName.Set(apFilePath, uiIndexToLastSlash);
        if (uiIndexToLastSlash != BSstrlen(apFilePath) - 1)
            arsFileName.Set(&apFilePath[uiIndexToLastSlash + 1], 0);
        else
            arsFileName.Set("", 0);
        bResult = true;
    } else {
        arsFileName.Set(apFilePath, 0);
        arsDirName.Set("", 0);
    }
    return bResult;
}

}  // namespace FilePathUtilities
