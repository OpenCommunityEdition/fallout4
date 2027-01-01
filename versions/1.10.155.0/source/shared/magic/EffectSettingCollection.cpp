#include <string.h>
#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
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

EffectSettingCollection::~EffectSettingCollection() {
    ClearData();
}

void EffectSettingCollection::ClearKnownEffects() {
    EffectSettingCollection *node = &Instance;
    do {
        if (!node->m_item)
            break;
        node->m_item->SetKnownFlag(false);
        node = static_cast<EffectSettingCollection *>(node->GetNext());
    } while (node);
}

EffectSetting *EffectSettingCollection::GetEffectSetting(const char *apEffectID) {
    EffectSettingCollection *node = &Instance;
    do {
        EffectSetting *psetting = node->m_item;
        if (!psetting)
            break;
        if (!BSstrcmp(psetting->GetFormEditorID(), apEffectID))
            return psetting;
        node = static_cast<EffectSettingCollection *>(node->GetNext());
    } while (node);
    return 0;
}

void EffectSettingCollection::DisableEffect(const char *apEffectID) {
    EffectSetting *peffect = GetEffectSetting(apEffectID);
    if (peffect)
        peffect->Disable();
}

void EffectSettingCollection::EnableEffect(const char *apEffectID) {
    EffectSetting *peffect = GetEffectSetting(apEffectID);
    if (peffect)
        peffect->Enable();
}

int EffectSettingCollection::SortByName(EffectSetting *apEffect1, EffectSetting *apEffect2) {
    const char *right = apEffect2->GetFullName();
    const char *left = apEffect1->GetFullName();
    return BSstrcmp(left, right);
}

void EffectSettingCollection::Reset() {
    Instance.ClearData();
}

void EffectSettingCollection::InitItems() {
    EffectSettingCollection *node = &Instance;
    do {
        if (!node->m_item)
            break;
        node->m_item->InitItemImpl();
        node = static_cast<EffectSettingCollection *>(node->GetNext());
    } while (node);
}
