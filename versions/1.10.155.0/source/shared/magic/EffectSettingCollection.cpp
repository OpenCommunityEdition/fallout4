#include "bscore/bssimplelist.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/effectsettingcollection.h"

extern EffectSetting *pUsageMonitorEffectSetting;

EffectSetting *EffectSettingCollection::GetUsageMonitorEffectSetting() {
    return pUsageMonitorEffectSetting;
}

EffectSettingCollection::EffectSettingCollection() {
    m_item = 0;
    m_pkNext = 0;
}
