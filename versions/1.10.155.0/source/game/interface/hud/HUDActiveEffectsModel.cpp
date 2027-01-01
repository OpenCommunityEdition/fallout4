#include <string.h>
#include "bscore/bscoremath.inl"
#include "bscore/bscoremessage.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/hud/hudactiveeffectsmodel.local.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/pipboyinventorydata.h"
#include "game/magic/activeeffect.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

namespace nsHUDActiveEffects { extern SettingT<INIPrefSettingCollection> uHUDActiveEffectWidget; }
extern BGSDefaultObject HardcoreIconColorKeywordOrange_DO;
extern BGSDefaultObject HardcoreIconColorKeywordRed_DO;
extern BGSDefaultObject HardcoreIconColorKeywordYellow_DO;
namespace nsPipboyStatsData { bool ShouldStoreEffectData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &, PipboyInventoryData::ITEM_ICON_ID); }
namespace PlayerActiveEffectChanged { void UnregisterSink(BSTEventSink<Event> *); }
namespace nsPipboyStatsData { PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &); }
namespace nsHUDActiveEffects { EffectIconColor CalculateIconColor(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &); }
namespace nsPipboyStatsData { bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect> &arspEffect, float afDuration); }
const unsigned int PlayerActiveEffectIcons::NumBytesInArray = EIC_COUNT * sizeof(BitFieldType);

namespace nsHUDActiveEffects {

unsigned int GetDefaultSetting() {
    return 2;
}

SettingT<INIPrefSettingCollection> uHUDActiveEffectWidget("uHUDActiveEffectWidget:Interface", 2u);

unsigned int ClampSetting(unsigned int aSetting) {
    return BSLimit<unsigned int>(aSetting, AEDS_DISABLED, AEDS_ALL);
}

unsigned int GetCurrentSetting() {
    return ClampSetting(uHUDActiveEffectWidget.UInt());
}

void UpdateSetting(unsigned int aNewSetting) {
    unsigned int limit = 2;
    uHUDActiveEffectWidget.uValue.i = aNewSetting > limit ? limit : aNewSetting;
}

EffectIconColor CalculateIconColor(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    EffectIconColor retColor = EIC_GREEN;
    MagicItem *source = arspEffect->QSpell();
    if (source && source->GetFormTypeAsChar() == ALCH_ID) {
        if (source->HasKeyword(static_cast<const BGSKeyword *>(HardcoreIconColorKeywordRed_DO.QForm()), 0)) {
            retColor = EIC_RED;
        } else if (source->HasKeyword(static_cast<const BGSKeyword *>(HardcoreIconColorKeywordOrange_DO.QForm()), 0)) {
            retColor = EIC_ORANGE;
        } else if (source->HasKeyword(static_cast<const BGSKeyword *>(HardcoreIconColorKeywordYellow_DO.QForm()), 0))
            retColor = EIC_YELLOW;
    } else if (arspEffect->QSpell() && arspEffect->QSpell()->GetSpellType() == MagicSystem::ADDICTION)
        retColor = EIC_RED;
    return retColor;
}

}  // namespace nsHUDActiveEffects

PlayerActiveEffectData::PlayerActiveEffectData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect) :
                                               spEffect(arspEffect) {
    eEffectID = nsPipboyStatsData::GetEffectIconID(spEffect);
    eColor = nsHUDActiveEffects::CalculateIconColor(arspEffect);
}

bool PlayerActiveEffectData::operator==(const PlayerActiveEffectData &arRHS) const {
    return spEffect == arRHS.spEffect;
}

bool PlayerActiveEffectData::ShouldDisplayOnPipboy() const {
    return nsPipboyStatsData::ShouldDisplayEffect(spEffect, GetFullDuration());
}

bool PlayerActiveEffectData::ShouldDisplayOnHUD() const {
    bool bshouldDisplay = false;
    if (eEffectID != PipboyInventoryData::II_ADRENALINE) {
        switch (nsHUDActiveEffects::GetCurrentSetting()) {
        case nsHUDActiveEffects::AEDS_DESTRIMENTAL:
            bshouldDisplay = IsDetrimental();
            break;
        case nsHUDActiveEffects::AEDS_ALL:
            bshouldDisplay = true;
            break;
        }
    }
    return bshouldDisplay;
}

bool PlayerActiveEffectData::ShouldStore() const {
    return nsPipboyStatsData::ShouldStoreEffectData(spEffect, eEffectID);
}

bool PlayerActiveEffectData::IsDetrimental() const {
    bool bisDetrimental = false;
    if (spEffect) {
        const EffectItem *peffectItem = spEffect->QEffectItem();
        if (peffectItem) {
            const EffectSetting *peffectSetting = peffectItem->QEffectSetting();
            bisDetrimental = peffectSetting && peffectSetting->IsFlagSet(EffectSetting::DETRIMENTAL);
        }
    }
    return bisDetrimental;
}

float PlayerActiveEffectData::GetFullDuration() const {
    float duration = 0.0f;
    if (spEffect) {
        const EffectItem *peffectItem = spEffect->QEffectItem();
        if (peffectItem)
            duration = peffectItem->GetFullDuration();
    }
    return duration;
}

PipboyInventoryData::ITEM_ICON_ID PlayerActiveEffectData::QItemIconID() const {
    return eEffectID;
}

PlayerActiveEffectIcons::PlayerActiveEffectIcons() {
    memset(pEffectIconA, 0, NumBytesInArray);
}

PlayerActiveEffectIcons::PlayerActiveEffectIcons(const PlayerActiveEffectIcons &arRHS) {
    memcpy_s(pEffectIconA, NumBytesInArray, arRHS.pEffectIconA, NumBytesInArray);
}

PlayerActiveEffectIcons &PlayerActiveEffectIcons::operator=(const PlayerActiveEffectIcons &arRHS) {
    if (this != &arRHS)
        memcpy_s(pEffectIconA, NumBytesInArray, arRHS.pEffectIconA, NumBytesInArray);
    return *this;
}

bool PlayerActiveEffectIcons::operator==(const PlayerActiveEffectIcons &arRHS) const {
    return memcmp(pEffectIconA, arRHS.pEffectIconA, NumBytesInArray) == 0;
}

void PlayerActiveEffectIcons::SetIcon(const PlayerActiveEffectData &arIconData) {
    BSASSERT(254, arIconData.QColor() < EIC_COUNT, "Icon Color is [%i] but that is out of range");
    const int bitIndex = BSLimit<int>(arIconData.QItemIconID(), 0, 63);
    const unsigned __int64 flag = 1ull << bitIndex;
    const int color = BSLimit<int>(arIconData.QColor(), 0, EIC_COUNT - 1);
    pEffectIconA[color] |= flag;
}

unsigned __int64 PlayerActiveEffectIcons::GetMergedField() const {
    return pEffectIconA[3] | pEffectIconA[2] | pEffectIconA[1] | pEffectIconA[0];
}

bool PlayerActiveEffectIcons::HasIcons() const {
    return (pEffectIconA[3] | pEffectIconA[2] | pEffectIconA[1] | pEffectIconA[0]) != 0;
}

HUDActiveEffectsModel::~HUDActiveEffectsModel() {
    if (&BSTGlobalEvent::EventSource<EndLoadGameEvent>::QInstance())
        BSTGlobalEvent::EventSource<EndLoadGameEvent>::QInstance().UnregisterSink(this);
    PlayerActiveEffectChanged::UnregisterSink(this);
}

void HUDActiveEffectsModel::UpdateHUDModel() {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> lock(PlayerActiveEffectsLock);

    // Writes the effect to the debug overlay, which only the beta has.
    auto logPlayerActiveEffects = [this](const PlayerActiveEffectData &arData) {};

    PlayerActiveEffectIcons nextIcons;
    auto calculateIconIDAndRemoveInactive = [&nextIcons, &logPlayerActiveEffects, this](const PlayerActiveEffectData &arData,
                                                                                        bool &abRemove) -> BSContainer::ForEachResult {
        const PipboyInventoryData::ITEM_ICON_ID iconID = arData.QItemIconID();
        abRemove = !arData.ShouldDisplayOnPipboy() || iconID >= PipboyInventoryData::II_MAX;
        if (!abRemove) {
            if (arData.ShouldDisplayOnHUD())
                nextIcons.SetIcon(arData);
            logPlayerActiveEffects(arData);
        }
        return BSContainer::Continue;
    };
    PlayerActiveEffectsA.ConditionalRemove(calculateIconIDAndRemoveInactive, true);

    CurrentActiveEffectIcons.SetValueIfDifferent(nextIcons);
    SendDebugLogEvent();
}

BSEventNotifyControl HUDActiveEffectsModel::ProcessEvent(const EndLoadGameEvent &arEndLoadGameEvent,
                                                         BSTEventSource<EndLoadGameEvent> *apTEventSource) {
    PopulateActiveEffects();
    return Continue;
}
