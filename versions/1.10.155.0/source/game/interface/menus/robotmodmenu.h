#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "game/interface/menus/examinemenu.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"

class BGSKeyword;
class BGSObjectInstanceExtra;
class BSTArrayHeapAllocator;
class ExtraDataList;
class MouseMoveEvent;
class NiAVObject;
class TESBoundObject;
class TESObjectREFR;
class UIMessage;
struct ActorCPMEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BuildABot { class ModTreeNode; }
namespace Scaleform { namespace GFx { class Value; }}

class RobotModMenu : public ExamineMenu, public BSTEventSink<ActorCPMEvent> {
public:
    RobotModMenu(const UIMessage & arMessage);
    virtual ~RobotModMenu();
    void BaseBotBuildConfirmed();
    virtual BSEventNotifyControl ProcessEvent(const ActorCPMEvent &, BSTEventSource<ActorCPMEvent> *);
protected:
    void SetCurrentModTreeNode();
    void FillModSlotList(Scaleform::GFx::Value & arModList);
    virtual bool ShouldShowModSlot(const BGSKeyword * apKeyword);
    bool ShouldShowModSlot(const BGSKeyword * apKeyword, unsigned char aIndex);
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value & aEntryList);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void BuildConfirmed(bool);
    virtual void RevertToInventoryItem();
    virtual void BuildPossibleModList(TESBoundObject * apObj);
    virtual void UpdateModChoiceList();
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params & arParams);
    virtual void UpdateModSlotList();
    virtual void PreviousItemPart();
    virtual void NextItemPart();
    virtual void FindWeaponMods(TESBoundObject *, Scaleform::GFx::Value &);
    virtual BGSObjectInstanceExtra * GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra * GetObjectInstanceExtra();
    virtual void HighlightWeaponPart();
    virtual void ShowCurrent3D();
    virtual bool GetCurrent3DLoaded() const;
    virtual NiAVObject * GetCurrent3D() const;
    virtual TESBoundObject * GetCurrentObj();
    virtual void UpdateItemList(int);
    virtual const char * GetCurrentName();
    virtual void RenameCurrent(const char * apNewName);
    virtual void SetMouseRotation(bool aRotation);
    virtual void UpdateItemCard(bool);
    virtual const ExtraDataList * GetItemExtraDataList();
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod * pmod, unsigned char crank);
    virtual void SetDataForConditionCheck();
    virtual bool ShouldInitToFirstMod();
    virtual const char * GetRankSuffix(unsigned int);
    virtual bool QIgnoreRank();
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    void onUpdateItemCard();
    virtual void PreDisplay();
    virtual void UpdateMenu();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & arParams);
    void CacheResistInfo();
    void ShowBaseBotConfirm(bool ModBuildConfirm);
    bool GetNodeSelectedModHasNoDetachKeyword(BuildABot::ModTreeNode * apNode);
    BSTHashMap<NiAVObject *, BuildABot::ModTreeNode *, BSTDefaultScatterTable> SlotIndexMap;  // 0x818
    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> CachedResistInfo;  // 0x848
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 0x860
    bool bHeadTracking;  // 0x868
    bool bBotInitialized;  // 0x869
    bool bBaseBotBuilt;  // 0x86a
};
