#pragma once
#include "bscore/bsstring.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/iuimessagedata.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "scaleform/gfx/gfx_player.h"

class BGSKeyword;
class BGSListForm;
class BGSLocation;
class TESObjectREFR;
class UIMessage;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSScript { class IVirtualMachine; }
namespace Scaleform { namespace GFx { class Value; }}
namespace nsWS_Caravan { class MessageData; }

namespace nsWS_Caravan {

class MessageData : public IUIMessageData {
public:
    MessageData() : uiStackID(0) { Clear(); }

    void Clear() {
        hScriptRef = BSUntypedPointerHandle<21, 5>::hNull;
        pResultKW = nullptr;
        apIncludeList = nullptr;
        apExcludeList = nullptr;
        strConfirmMessage = "";
        spVM = nullptr;
        uiStackID = 0;
        pHighlightLoc = nullptr;
        ExcludeZeroPopulation = false;
        OnlyOwnedWorkshops = true;
        TurnOffHeader = false;
        OnlyPotentialVassalSettlements = false;
    }

    void CopyData(nsWS_Caravan::MessageData *apOtherData) {
        hScriptRef = apOtherData->hScriptRef;
        pResultKW = apOtherData->pResultKW;
        apIncludeList = apOtherData->apIncludeList;
        apExcludeList = apOtherData->apExcludeList;
        strConfirmMessage = apOtherData->strConfirmMessage;
        spVM = apOtherData->spVM;
        uiStackID = apOtherData->uiStackID;
        pHighlightLoc = apOtherData->pHighlightLoc;
        ExcludeZeroPopulation = apOtherData->ExcludeZeroPopulation;
        OnlyOwnedWorkshops = apOtherData->OnlyOwnedWorkshops;
        TurnOffHeader = apOtherData->TurnOffHeader;
        OnlyPotentialVassalSettlements = apOtherData->OnlyPotentialVassalSettlements;
        DisableReservedByQuests = apOtherData->DisableReservedByQuests;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hScriptRef;
    const BGSKeyword *pResultKW;
    const BGSListForm *apIncludeList;
    const BGSListForm *apExcludeList;
    const BGSLocation *pHighlightLoc;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    unsigned int uiStackID;
    BSStringT<char, -1, DynamicMemoryManagementPol> strConfirmMessage;
    bool ExcludeZeroPopulation;
    bool OnlyOwnedWorkshops;
    bool TurnOffHeader;
    bool OnlyPotentialVassalSettlements;
    bool DisableReservedByQuests;
};

}  // namespace nsWS_Caravan

class Workshop_CaravanMenu : public GameMenuBase {
public:
    class FXWorkshopCaravanMenu : public BSGFxShaderFXTarget {
    public:
        FXWorkshopCaravanMenu(const Scaleform::GFx::Value &arMenuObj);
    private:
        BSGFxShaderFXTarget BracketContainer_mc;
        BSGFxShaderFXTarget CaravanList_mc;
        BSGFxShaderFXTarget ConfirmMessage_tf;
        BSGFxShaderFXTarget Header_tf;
    };
    Workshop_CaravanMenu(const UIMessage &);
    virtual ~Workshop_CaravanMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
private:
    nsWS_Caravan::MessageData CurrData;
};
