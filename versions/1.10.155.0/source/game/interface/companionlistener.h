#pragma once
#include "bscore/bstvalueevent.h"
#include "bsmain/bspointerhandle.h"
#include "game/interface/menus/multiactivatemenu.h"

class CompanionMenuEnabled;
class TESObjectREFR;
struct PickRefUpdateEvent;
template <int T, int U> class BSUntypedPointerHandle;

class CompanionListener : public IMultiActivateUser {
public:
    CompanionListener() : pCommandText(nullptr), _IsEnabled(false) {}
    virtual ~CompanionListener() {}
    virtual void UpdatePickRef(const PickRefUpdateEvent &);
    virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData);
    virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);

    static void EnableCompanionMultiActivate(BSPointerHandle<TESObjectREFR> &aCompanion) {
        CurrCompanion = aCompanion;
        CompanionModeActiveS = true;
    }

    static void EndCompanionCommandState();
protected:
    static BSPointerHandle<TESObjectREFR> CurrCompanion;
    static bool CompanionModeActiveS;
    const char *pCommandText;
    BSTValueEventSource<CompanionMenuEnabled> _IsEnabled;
};
