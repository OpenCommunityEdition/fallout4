#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"

class BSTArrayHeapAllocator;
class HUDModeType;
struct HUDModeInitParams;

class HUDModeType {
public:
    HUDModeType(const HUDModeType &arOther) : ModeString(arOther.ModeString) {}
    HUDModeType(const char *arOther) : ModeString(arOther) {}
    HUDModeType();

    HUDModeType &operator=(const HUDModeType &arRHS) {
        if (this != &arRHS)
            ModeString = arRHS.ModeString;
        return *this;
    }

    bool operator==(const HUDModeType &arRHS) const { return ModeString == arRHS.ModeString; }
    bool operator!=(const HUDModeType &arRHS) const { return ModeString != arRHS.ModeString; }
    const BSFixedString &QModeString() const { return ModeString; }
private:
    BSFixedString ModeString;
};

struct HUDModeEvent {
    HUDModeEvent(const BSTArray<HUDModeType> &arHUDModesA) : pCurrentHUDModes(&arHUDModesA) {}
    const BSTArray<HUDModeType> *pCurrentHUDModes;
};

struct HUDModeInitParams {
    HUDModeInitParams(const HUDModeType *apValidHUDModes, unsigned int aNumHUDModes,
                      POWER_ARMOR_HUD_VISIBILITY_RULE aePowerArmorHUDVisibilityRule)
        : pValidHUDModes(apValidHUDModes), NumHUDModes(aNumHUDModes), ePowerArmorHUDVisibilityRule(aePowerArmorHUDVisibilityRule) {}

    const HUDModeType *pValidHUDModes;
    unsigned int NumHUDModes;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
};

class HUDModes {
public:
    HUDModes(const HUDModeInitParams &arInitParams);
    HUDModes();
    void Init(const HUDModeInitParams &arInitParams);
    static bool PowerArmorCanBeVisible(const BSTArray<HUDModeType> &arModesA);
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType> &arModesA) const;
    void OnHUDModesChanged(const BSTArray<HUDModeType> &arModesA);
    bool QCanBeVisible() const { return bCanBeVisible; }
private:
    BSTArray<HUDModeType> ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

// In which modes each part of the HUD shows.
namespace nsHUDModes {

const HUDModeType &GetCharGenHUDMode(unsigned int);
const HUDModeInitParams &QActionPointsMeterModesA();
const HUDModeInitParams &QActivatePromptModesA();
const HUDModeInitParams &QActiveEffectsWidgetModesA();
const HUDModeInitParams &QAmmoTextModesA();
const HUDModeInitParams &QCompassModesA();
const HUDModeInitParams &QCritMeterModesA();
const HUDModeInitParams &QCrosshairModesA();
const HUDModeInitParams &QDefaultModesA();
const HUDModeInitParams &QDirectionalHitIndicatorsModesA();
const HUDModeInitParams &QEnemyHealthMeterModesA();
const HUDModeInitParams &QExperienceMeterModesA();
const HUDModeInitParams &QExplosiveAmmoTextModesA();
const HUDModeInitParams &QExplosiveIndicatorsModesA();
const HUDModeInitParams &QFlashLightWidgetModesA();
const HUDModeInitParams &QFQMModesA();
const HUDModeInitParams &QHealthMeterModesA();
const HUDModeInitParams &QHitIndicatorModesA();
const HUDModeInitParams &QLocationTextModesA();
const HUDModeInitParams &QMessagesModesA();
const HUDModeInitParams &QPerkVaultBoyModesA();
const HUDModeInitParams &QPowerArmorGeometryModesA();
const HUDModeInitParams &QQuestUpdateModesA();
const HUDModeInitParams &QRadiationMeterModesA();
const HUDModeInitParams &QStealthMeterModesA();
const HUDModeInitParams &QSubtitlesModesA();
const HUDModeInitParams &QTutorialTextModesA();
const HUDModeInitParams &QVaultBoyConditionImageModesA();

}  // namespace nsHUDModes
