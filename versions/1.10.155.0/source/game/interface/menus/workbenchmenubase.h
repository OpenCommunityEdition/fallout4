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
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorkbenchFurniture;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventorySource;
        InventoryInterface::Handle hItem;
        NiPointer<Actor> spActor;
        unsigned int Stack;
        bool InspectMode;
        bool InspectingSingleItem;
        bool InspectingFeaturedItem;
        bool ShowFeaturedItemMessage;
        bool BotCompanion;
    };
    struct ModChoiceData {
    private:
        ModChoiceData();
    public:
        ModChoiceData(const WorkbenchMenuBase::ModChoiceData &arCopy);
        ModChoiceData(BGSConstructibleObject *apRecipe, TESBoundObject *apMod, unsigned char acRank, unsigned char aIndex);
        ModChoiceData(BGSConstructibleObject *apRecipe, BGSMod::Attachment::Mod *apMod, unsigned char acRank, unsigned char aIndex);
        ModChoiceData(BGSConstructibleObject *apRecipe, TESBoundObject *apMod, unsigned char acRank);
        ModChoiceData(BGSConstructibleObject *apRecipe, BGSMod::Attachment::Mod *apMod, unsigned char acRank);
        ~ModChoiceData();
        WorkbenchMenuBase::ModChoiceData &operator=(const WorkbenchMenuBase::ModChoiceData &arCopy);
        void FillPerkRankInfo();
        union {
            BGSMod::Attachment::Mod *pMod;
            TESBoundObject *pObj;
        };
        const BGSConstructibleObject *pRecipe;
        BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pRequiredItems;
        BSTArray<BSTTuple<BGSPerk *, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;
    };
    virtual void OnHideMenu();
protected:
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool) = 0;
    virtual bool GetWorkbenchHasInventory() const;
    virtual const WorkbenchMenuBase::ModChoiceData *QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();
    virtual bool TryCreate() = 0;
public:
    WorkbenchMenuBase(WorkbenchMenuBase::HighlightMode aeHighlightMode);
    virtual ~WorkbenchMenuBase();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);
    void ShutdownMenu();
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent) { _3DModelManager.HandleEvent(apEvent); }
    virtual void HandleEvent(const ButtonEvent *apEvent) { IMenu::HandleEvent(apEvent); }
    virtual void HandleEvent(const ThumbstickEvent *apEvent) { _3DModelManager.HandleEvent(apEvent); }
    virtual void OnMenuStackChanged(const BSFixedString &arTopMenuName, bool abPassesTopMenuTest);
    virtual void MapCodeObjectFunctions();
    virtual void PreDisplay();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    void PlayCraftingUseSound(TESForm *apComponent, bool abIsFinalSound);
    void QueueCraftingComponent(TESForm *apComponent);
    void StartCraftingSoundLoop(const BGSSoundDescriptorForm *apLoop);
    bool GenerateBestRecipe(BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *apRequiredItemA,
                            const BGSInventoryList &arList, BSScrapArray<BSTTuple<TESBoundObject *, unsigned int> > &arOutItemA);
    void QueueHide() { bQueueHide = true; }
    void SetHiding();
protected:
    bool QInitialized() const { return bInitialized; }
    void SendAlchemyTutorialEvent(bool abEntering);
    void BuildSharedContainer();
    TESObjectREFR *QWorkbenchRef() const { return spWorkbenchRef; }
    int GetInventoryFilterFlag() const;
    void Update3DRendererPostEffect(Interface3D::Renderer *p3DRenderer) const;
    void SetHighlightMode(WorkbenchMenuBase::HighlightMode aeMode);
    void UpdateOptimizedAutoBuildInv();
    void RemoveItemFromWorkshopContainers(TESBoundObject *apObj, unsigned int auiCount);
    NiPointer<TESObjectREFR> spSharedContainerRef;
    NiPointer<TESObjectREFR> spWorkbenchContainerRef;
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;
    Inventory3DManager _3DModelManager;
    BGSInventoryList OptimizedAutoBuildInv;
    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
    unsigned int uiModChoiceIndex;
    unsigned int uiLastModChoiceIndex;
    bool bRepairing;
    bool bQueueHide;
    bool bHiding;
    bool VATSWasEnabled;
private:
    NiPointer<TESObjectREFR> spWorkbenchRef;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spRecipeExtraDataList;
    NiPointer<NiNode> spdbItem3DGeometry;
    BSTArray<TESForm *, BSTArrayHeapAllocator> QueuedCraftingComponentsA;
    unsigned __int64 uiSoundTimer;
    WorkbenchMenuBase::HighlightMode eHighlightMode;
    Rumble::AutoRumblePause AutoRumblePause;
    bool bInitialized;
    bool bSoundsQueued;
};
