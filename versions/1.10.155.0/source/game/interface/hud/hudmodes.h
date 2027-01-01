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
    HUDModeType(const HUDModeType & arOther);
    HUDModeType(const char * arOther);
    HUDModeType();
    HUDModeType & operator=(const HUDModeType & arRHS);
    bool operator==(const HUDModeType & arRHS) const;
    bool operator!=(const HUDModeType & arRHS) const;
    const BSFixedString & QModeString() const;
private:
    BSFixedString ModeString;  // 0x0
};

struct HUDModeEvent {
    HUDModeEvent(const BSTArray<HUDModeType, BSTArrayHeapAllocator> & arHUDModesA);
    const BSTArray<HUDModeType, BSTArrayHeapAllocator> * pCurrentHUDModes;  // 0x0
};

struct HUDModeInitParams {
    HUDModeInitParams(const HUDModeType * apValidHUDModes, unsigned int aNumHUDModes, POWER_ARMOR_HUD_VISIBILITY_RULE aePowerArmorHUDVisibilityRule);
    const HUDModeType * pValidHUDModes;  // 0x0
    unsigned int NumHUDModes;  // 0x8
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;  // 0xc
};

class HUDModes {
public:
    HUDModes(const HUDModeInitParams & arInitParams);
    HUDModes();
    void Init(const HUDModeInitParams & arInitParams);
    static bool PowerArmorCanBeVisible(const BSTArray<HUDModeType, BSTArrayHeapAllocator> & arModesA);
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType, BSTArrayHeapAllocator> & arModesA) const;
    void OnHUDModesChanged(const BSTArray<HUDModeType, BSTArrayHeapAllocator> & arModesA);
    bool QCanBeVisible() const;
private:
    BSTArray<HUDModeType, BSTArrayHeapAllocator> ValidHUDModesA;  // 0x0
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;  // 0x18
    bool bCanBeVisible;  // 0x1c
};
