#pragma once
#include "game/interface/menus/promptmenu.h"

class TESObjectREFR;

namespace {

struct HappinessBarData {
    HappinessBarData(TESObjectREFR &);
    HappinessBarData();
    void Set(const HappinessBarData &);
    void Reset();
    unsigned int generatedPower;
    unsigned int food;
    unsigned int water;
    unsigned int beds;
    unsigned int safety;
    unsigned int population;
    unsigned int happiness;
    int foodRating;
    int waterRating;
    int safetyRating;
    int happinessTarget;
    int bedsRating;
    bool firstTime;
};

}  // namespace

namespace nsWorkshopMenu {

class WorkshopMenuPromptRequest : public IPromptMenuRequest {
public:
    WorkshopMenuPromptRequest();
    virtual void onPromptPressed();
    virtual bool Continue();
};

}  // namespace nsWorkshopMenu

namespace {

enum ItemCardType {
    ICT_BUILD,
    ICT_REPAIR,
    ICT_COMPONENTS,
    ICT_SCRAP,
    ICT_LOGIC,
    ICT_COUNT,
};

}  // namespace
