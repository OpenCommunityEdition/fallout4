#include "bsmain/setting.h"
#include "bsmain/xregsetting.h"

unsigned int RegSettingCollection::GetType(Setting &arSetting) {
    Setting::SETTING_TYPE eDataType = Setting::DataType(arSetting.pKey);
    if (eDataType != Setting::ST_BINARY) {
        unsigned int uiValue = 1;
        if (eDataType != Setting::ST_STRING)
            uiValue = 4;
        return uiValue;
    }
    return 3;
}
