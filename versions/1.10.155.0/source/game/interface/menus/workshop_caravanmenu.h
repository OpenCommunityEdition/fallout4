#pragma once
#include "bscore/bsstring.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/iuimessagedata.h"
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
    MessageData();
    void Clear();
    void CopyData(nsWS_Caravan::MessageData * apOtherData);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hScriptRef;  // 0x18
    const BGSKeyword * pResultKW;  // 0x20
    const BGSListForm * apIncludeList;  // 0x28
    const BGSListForm * apExcludeList;  // 0x30
    const BGSLocation * pHighlightLoc;  // 0x38
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x40
    unsigned int uiStackID;  // 0x48
    BSStringT<char, -1, DynamicMemoryManagementPol> strConfirmMessage;  // 0x50
    bool ExcludeZeroPopulation;  // 0x60
    bool OnlyOwnedWorkshops;  // 0x61
    bool TurnOffHeader;  // 0x62
    bool OnlyPotentialVassalSettlements;  // 0x63
    bool DisableReservedByQuests;  // 0x64
};

}  // namespace nsWS_Caravan

class Workshop_CaravanMenu : public GameMenuBase {
public:
    class FXWorkshopCaravanMenu : public BSGFxShaderFXTarget {
    public:
        FXWorkshopCaravanMenu(const Scaleform::GFx::Value & arMenuObj);
    private:
        BSGFxShaderFXTarget BracketContainer_mc;  // 0xb0
        BSGFxShaderFXTarget CaravanList_mc;  // 0x160
        BSGFxShaderFXTarget ConfirmMessage_tf;  // 0x210
        BSGFxShaderFXTarget Header_tf;  // 0x2c0
    };
    Workshop_CaravanMenu(const UIMessage &);
    virtual ~Workshop_CaravanMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
private:
    nsWS_Caravan::MessageData CurrData;  // 0xe0
};
