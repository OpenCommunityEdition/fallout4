#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"

class BSTArrayHeapAllocator;
class HUDModeType;
struct HUDModeInitParams;
template <class T, class U> class BSTArray;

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
    HUDModeEvent(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arHUDModesA) : pCurrentHUDModes(&arHUDModesA) {}
    const BSTArray<HUDModeType, BSTArrayHeapAllocator> *pCurrentHUDModes;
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
    static bool PowerArmorCanBeVisible(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arModesA);
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arModesA) const;
    void OnHUDModesChanged(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arModesA);
    bool QCanBeVisible() const { return bCanBeVisible; }
private:
    BSTArray<HUDModeType, BSTArrayHeapAllocator> ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};
