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
