#pragma once
#include "game/interface/menus/promptmenu.h"

class TESObjectREFR;

namespace `anonymous-namespace' {

struct HappinessBarData {
    HappinessBarData(TESObjectREFR &);
    HappinessBarData();
    void Set(const `anonymous-namespace'::HappinessBarData &);
    void Reset();
    unsigned int generatedPower;  // 0x0
    unsigned int food;  // 0x4
    unsigned int water;  // 0x8
    unsigned int beds;  // 0xc
    unsigned int safety;  // 0x10
    unsigned int population;  // 0x14
    unsigned int happiness;  // 0x18
    int foodRating;  // 0x1c
    int waterRating;  // 0x20
    int safetyRating;  // 0x24
    int happinessTarget;  // 0x28
    int bedsRating;  // 0x2c
    bool firstTime;  // 0x30
};

}  // namespace `anonymous-namespace'

namespace nsWorkshopMenu {

class WorkshopMenuPromptRequest : public IPromptMenuRequest {
public:
    WorkshopMenuPromptRequest();
    virtual void onPromptPressed();
    virtual bool Continue();
};

}  // namespace nsWorkshopMenu

namespace `anonymous-namespace' {

enum ItemCardType {
    ICT_BUILD,
    ICT_REPAIR,
    ICT_COMPONENTS,
    ICT_SCRAP,
    ICT_LOGIC,
    ICT_COUNT,
};

}  // namespace `anonymous-namespace'
