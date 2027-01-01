#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

bool INISettingCollection::Open(bool abValue) {
    pHandle = this;
    return true;
}

bool INISettingCollection::Close() {
    pHandle = 0;
    return true;
}

void INISettingCollection::MainKey(Setting &arSetting, char *apMainKey) {
    const char *cpm = "MAIN";
    if (apMainKey) {
        if (arSetting.Key()) {
            const char *pkey = static_cast<const char *>(strchr(arSetting.Key(), 58));
            if (pkey)
                cpm = &pkey[1];
        }
        BSstrcpy(apMainKey, 64, cpm);
    }
}

void INISettingCollection::SubKey(Setting &arSetting, char *apSubKey) {
    if (apSubKey) {
        *apSubKey = '\0';
        const char *pkey = arSetting.Key();
        if (pkey) {
            const char *pcolon = static_cast<const char *>(strchr(pkey, 58));
            __int64 span = pcolon ? pcolon - pkey : BSstrlen(pkey);
            unsigned int length = span;
            BSstrncpy(apSubKey, pkey, length);
            apSubKey[length] = '\0';
        }
    } else {
        return;
    }
}
