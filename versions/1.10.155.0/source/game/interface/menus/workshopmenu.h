#pragma once
#include <memory>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bstevent.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/tesforms/gameplay/bgslistform.h"

extern BSTimer appTimer;

class BSTArrayHeapAllocator;
class ButtonEvent;
class EaseOutInterpolator;
class InputEvent;
class MouseMoveEvent;
class NiAVObject;
class NiNode;
class NiPoint3;
class TESBoundObject;
class TESForm;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;
class UserEventEnabledEvent;
class WorkshopMenuGeometry;
struct DisplayItemModel;
struct PickRefUpdateEvent;
struct UIShaderFXInfo;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
template <class T> class GetCurrentPositionFunctor;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace Scaleform { namespace GFx { class Value; }}
namespace Workshop { struct BuildableAreaEvent; struct PlacementStatusEvent; }
namespace nsInventory3DManager { class NewInventoryMenuItemLoadTask; }

class WorkshopMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<Workshop::BuildableAreaEvent>,
        public BSTEventSink<PickRefUpdateEvent>, public BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    enum TAG_FOR_SEARCH_RESULT {
        TFSR_NONE,
        TFSR_TAGGED_COMPONENTS,
        TFSR_UNTAGGED_COMPONENTS,
    };
    class FXWorkshopMenu : public BSGFxShaderFXTarget {
    public:
        FXWorkshopMenu(const Scaleform::GFx::Value &arFlashObject);
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground1;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground2;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground3;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground4;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground5;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground6;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground7;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground8;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ButtonBackground;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > IconCardBackground;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequirementsListBackground;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessPeopleBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessFoodBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessWaterBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessPowerBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessSafetyBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessBedsBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyValue;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyLabel;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyIcon;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyArrow;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessSizeBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessBarBrackets;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequirementsBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ItemName;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > SelectionBracket;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ItemCounts;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > NewRecipeIcon;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > IconCardBracketsAndText;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ProducesIcons;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequiresIcon1;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequiresIcon2;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > AssignmentIcon;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RowBrackets;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > DisplayPath;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > PerkPanel1;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > PerkPanel2;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > DescriptionBase;
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > IconBackground;
    };
    WorkshopMenu(const UIMessage &);
    virtual ~WorkshopMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void PreDisplay();
    static void ShowWorkshopMenu();
    static void HideWorkshopMenu(bool aAllowReentry);
    static void CloseWorkshop(bool aAllowReentry);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const MouseMoveEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString &arCustomRendererName) const;
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString &arRendererName);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    void ResetOnInput();
    void DPadUp();
    void DPadDown();
    void CheckAndSetItemForPlacement();
    void UpdateButtonText();
    void UpdateDisplayName();
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PlacementStatusEvent &, BSTEventSource<Workshop::PlacementStatusEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PickRefUpdateEvent &, BSTEventSource<PickRefUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::BuildableAreaEvent &, BSTEventSource<Workshop::BuildableAreaEvent> *);
protected:
    virtual void OnMenuStackChanged(const BSFixedString &arTopMenuName, bool abPassesTopMenuTest);
    void InitialLoadDisplay3D();
    void AddLoadTask(
                     BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator> &arLoadTaskA,
                     TESForm *apForm, unsigned short auiRow, unsigned int auiPos, unsigned int auiAvailableCount,
                     unsigned int auiUnadjustedColumn, unsigned int auiUniqueIndex);
    void LoadDisplay3D(bool, bool);
    void UpdateValidDirectionArrows();
    void UpdateRequirements(bool abStringingWire);
    void FinishItemLoadTask(unsigned int uiIndex);
    void PlaceAndAttachItem(TESBoundObject *pboundObj, NiAVObject *pobj, unsigned int uirow, unsigned int uicolumn, float afItemRotation);
    void SetPositionRotationAndStoredItemCount(TESBoundObject *pboundObj, NiAVObject *pobj, unsigned int uirow, unsigned int uicolumn,
                                               float afItemRotation);
    void SetItemCount(unsigned int auiCount);
    void SetItemIsNew(unsigned int aOriginFile);
    unsigned int ShouldShowTagForSearch();
    bool ShouldShowRow(unsigned int auiRow);
    bool ShouldShowColumn(unsigned int auiRow, unsigned int auiColumn);
    void ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short &auiPlacedRow,
                                  unsigned short &auiPlacedColumn);
    TESObjectREFR *GetWorkshopPickRef() const;
    bool CanBuildCurrentItem(unsigned short uiCurrentRow, unsigned int uicolumn);
    void UpdateHappinessBar();
    static const unsigned int uiMaxRowCount_C;
    static const unsigned int uiMaxDisplayModels_C;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];
    BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator> DisplayItemModelsA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> IconBG_CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> IconBG_CachedBackgroundFXInfosA;
    BSReadWriteLock IconBG_CachedQuadsLock;
    Inventory3DManager _3DModelManager;
    BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator> spLoadTaskA;
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];
    BSTSmartPointer<WorkshopMenuGeometry, BSTSmartPointerIntrusiveRefCount> spDisplayGeometry;
    BSFixedString DPadInput;
    BGSListForm IncludeList;
    BGSListForm ExcludeList;
    double LastBudget;
    unsigned short uiTopMenuCount;
    bool bInputAdjustMode;
    bool bVerticalAdjustment;
    bool bDisableAdjustOnThumbEvent;
    bool bInitialized;
    bool bInEditMode;
    bool bElectricalDevice;
    bool bUseMovementAsDirectional;
    bool bMotionBlurActive;
    bool bExitDebounce;
private:
    std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu> > pWorkshopMenuBase;
};

class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted {
public:
    WorkshopMenuGeometry();

    void Update(float afDeltaTime) {
        UpdateAnimationGraphManager(afDeltaTime);
        NiUpdateData updateData(appTimer.QTimeMS() * 0.001f, UF_UPDATE_CONTROLLERS);
        spdbGlass->Update(updateData);
    }

    bool IsFinishedLoading() const { return IsAnimationLoadingComplete(); }
    void ClearLineLoadingTask();
    void SetGeometryAlpha(const char *apName, float afAlpha);
private:
    virtual void BackgroundTaskFinishedLoading() {
        if (spdbGlass)
            SetAnimationGraphTargets(*spdbGlass, true);
    }

protected:
    NiPointer<NiNode> spdbGlass;
    NiPointer<NiNode> spDisplay3DRoot;
};

struct DisplayItemModel : public BaseLoadedInventoryModel {
    DisplayItemModel(TESForm *apItemBase, TESBoundObject *apModelObj, NiPointer<NiAVObject> &aspModel, float afBoundRadius,
                     unsigned int auiUniqueIndex, unsigned short uiColumn, unsigned short auiIndex, unsigned short auiRow);
    float fItemRotation;
    unsigned int uiUniqueIndex;
    unsigned short uiColumn;
    unsigned short uiIndex;
    unsigned short uiRow;
};
