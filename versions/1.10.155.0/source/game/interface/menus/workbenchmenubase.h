#pragma once
#include "bscore/bstarray.h"
#include "bsdevices/bsrumble.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventorylist.h"

class Actor;
class BGSConstructibleObject;
class BGSPerk;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSTArrayHeapAllocator;
class ButtonEvent;
class ExtraDataList;
class InputEvent;
class MouseMoveEvent;
class NiNode;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace BGSTypedFormValuePair { union SharedVal; }
namespace Interface3D { class Renderer; }

namespace WorkbenchMenuBaseSWFFuncs {

enum SWF_WorkbenchMenu_CODE_FUNCS {
    SECF_REGISTER_COMPONENTS,
    SECF_PLAY_SOUND,
    SECF_START_ANIMATION,
    SECF_CONFIRM_BUILD,
    SECF_START_BUILD_CONFIRM,
    SECF_CANCEL_CONFIRM,
    SECF_HIDE_MENU,
    SECF_SEND_TUTORIAL_EVENT,
    SECF_ON_ALTERNATE_BUTTON,
    SECF_CUSTOM_CODE_FUNC_START,
};

}  // namespace WorkbenchMenuBaseSWFFuncs

class WorkbenchMenuBase : public GameMenuBase {
public:
    enum HighlightMode {
        Highlight_ModMenu,
        Highlight_All,
        Highlight_World,
    };
    struct InitParams {
        InitParams();
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorkbenchFurniture;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventorySource;  // 0x4
        InventoryInterface::Handle hItem;  // 0x8
        NiPointer<Actor> spActor;  // 0x10
        unsigned int Stack;  // 0x18
        bool InspectMode;  // 0x1c
        bool InspectingSingleItem;  // 0x1d
        bool InspectingFeaturedItem;  // 0x1e
        bool ShowFeaturedItemMessage;  // 0x1f
        bool BotCompanion;  // 0x20
    };
    struct ModChoiceData {
    private:
        ModChoiceData();
    public:
        ModChoiceData(const WorkbenchMenuBase::ModChoiceData & arCopy);
        ModChoiceData(BGSConstructibleObject * apRecipe, TESBoundObject * apMod, unsigned char acRank, unsigned char aIndex);
        ModChoiceData(BGSConstructibleObject * apRecipe, BGSMod::Attachment::Mod * apMod, unsigned char acRank, unsigned char aIndex);
        ModChoiceData(BGSConstructibleObject * apRecipe, TESBoundObject * apMod, unsigned char acRank);
        ModChoiceData(BGSConstructibleObject * apRecipe, BGSMod::Attachment::Mod * apMod, unsigned char acRank);
        ~ModChoiceData();
        WorkbenchMenuBase::ModChoiceData & operator=(const WorkbenchMenuBase::ModChoiceData & arCopy);
        void FillPerkRankInfo();
        union {
            BGSMod::Attachment::Mod * pMod;  // 0x0
            TESBoundObject * pObj;  // 0x0
        };
        const BGSConstructibleObject * pRecipe;  // 0x8
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * pRequiredItems;  // 0x10
        BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;  // 0x18
        unsigned char cRank;  // 0x30
        unsigned char Index;  // 0x31
    };
    virtual void OnHideMenu();
protected:
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool) = 0;
    virtual bool GetWorkbenchHasInventory() const;
    virtual const WorkbenchMenuBase::ModChoiceData * QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();
    virtual bool TryCreate() = 0;
public:
    WorkbenchMenuBase(WorkbenchMenuBase::HighlightMode aeHighlightMode);
    virtual ~WorkbenchMenuBase();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    void ShutdownMenu();
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void OnMenuStackChanged(const BSFixedString & arTopMenuName, bool abPassesTopMenuTest);
    virtual void MapCodeObjectFunctions();
    virtual void PreDisplay();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    void PlayCraftingUseSound(TESForm * apComponent, bool abIsFinalSound);
    void QueueCraftingComponent(TESForm * apComponent);
    void StartCraftingSoundLoop(const BGSSoundDescriptorForm * apLoop);
    bool GenerateBestRecipe(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> * apRequiredItemA, const BGSInventoryList & arList, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > & arOutItemA);
    void QueueHide();
    void SetHiding();
protected:
    bool QInitialized() const;
    void SendAlchemyTutorialEvent(bool abEntering);
    void BuildSharedContainer();
    TESObjectREFR * QWorkbenchRef() const;
    int GetInventoryFilterFlag() const;
    void Update3DRendererPostEffect(Interface3D::Renderer * p3DRenderer) const;
    void SetHighlightMode(WorkbenchMenuBase::HighlightMode aeMode);
    void UpdateOptimizedAutoBuildInv();
    void RemoveItemFromWorkshopContainers(TESBoundObject * apObj, unsigned int auiCount);
    NiPointer<TESObjectREFR> spSharedContainerRef;  // 0xe0
    NiPointer<TESObjectREFR> spWorkbenchContainerRef;  // 0xe8
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // 0xf0
    Inventory3DManager _3DModelManager;  // 0x110
    BGSInventoryList OptimizedAutoBuildInv;  // 0x250
    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;  // 0x2d0
    unsigned int uiModChoiceIndex;  // 0x2e8
    unsigned int uiLastModChoiceIndex;  // 0x2ec
    bool bRepairing;  // 0x2f0
    bool bQueueHide;  // 0x2f1
    bool bHiding;  // 0x2f2
    bool VATSWasEnabled;  // 0x2f3
private:
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 0x2f8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spRecipeExtraDataList;  // 0x300
    NiPointer<NiNode> spdbItem3DGeometry;  // 0x308
    BSTArray<TESForm *, BSTArrayHeapAllocator> QueuedCraftingComponentsA;  // 0x310
    unsigned __int64 uiSoundTimer;  // 0x328
    WorkbenchMenuBase::HighlightMode eHighlightMode;  // 0x330
    Rumble::AutoRumblePause AutoRumblePause;  // 0x334
    bool bInitialized;  // 0x335
    bool bSoundsQueued;  // 0x336
};
