#include <string.h>
#include "bscore/bsstring.h"

namespace { unsigned __int64 FindLastSlash(const char *apDirPath); }

namespace FilePathUtilities {

bool Join(const char *apDirPathStart, const char *apDirPathEnd, BSStaticStringT<260> &arsReturnPath) {
    unsigned int uiStartLength = apDirPathStart ? BSstrlen(apDirPathStart) : 0;
    BSStaticStringT<260> sdirPathEnd;
    sdirPathEnd.Set(apDirPathEnd, 0);
    bool needsLastSlash = false;
    if (apDirPathStart && uiStartLength > 1 && uiStartLength - 1 != FindLastSlash(apDirPathStart))
        needsLastSlash = true;
    arsReturnPath.Set(apDirPathStart, 0);
    if (needsLastSlash)
        arsReturnPath += "\\";
    arsReturnPath += sdirPathEnd.QString();
    return arsReturnPath.QLength() != 0;
}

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

bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension) {
    BSStaticStringT<260> sfilePath;
    sfilePath.Set(apFilePath, 0);
    unsigned __int64 uireturn = 0xffffffffffffffff;
    for (unsigned __int64 ui = static_cast<unsigned __int64>(sfilePath.QLength()) - 1; ui < 0xffffffffffffffff
        && uireturn == 0xffffffffffffffff; --ui) {
        if (sfilePath.QString()[ui] == '.')
            uireturn = ui;
    }
    if (uireturn && uireturn < 0xFFFFFFFF) {
        arsExtension.Set(&apFilePath[uireturn], 0);
        arsRootName.Set(sfilePath.QString(), uireturn);
        return true;
    }
    arsRootName.Set(sfilePath.QString(), 0);
    arsExtension.Set("", 0);
    return false;
}

}  // namespace FilePathUtilities
