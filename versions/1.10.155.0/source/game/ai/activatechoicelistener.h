#pragma once
#include "bscore/bstsmallarray.h"
#include "game/interface/menus/multiactivatemenu.h"

class BGSEntryPointFunctionDataActivateChoice;
struct PickRefUpdateEvent;

class ActivateChoiceListener : public IMultiActivateUser {
public:
    ActivateChoiceListener() : SkipDefaultChoice(0.0f) {}
    virtual ~ActivateChoiceListener() {}
    virtual void UpdatePickRef(const PickRefUpdateEvent & arEvent);
    virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo & aData);
    virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);
protected:
    BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4> ActivateChoiceListA;  // 0x10
    float SkipDefaultChoice;  // 0x40
};
