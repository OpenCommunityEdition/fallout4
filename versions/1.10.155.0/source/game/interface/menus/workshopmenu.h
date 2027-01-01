#pragma once
#include <memory>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/tesforms/gameplay/bgslistform.h"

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

class WorkshopMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<Workshop::BuildableAreaEvent>, public BSTEventSink<PickRefUpdateEvent>, public BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    enum TAG_FOR_SEARCH_RESULT {
        TFSR_NONE,
        TFSR_TAGGED_COMPONENTS,
        TFSR_UNTAGGED_COMPONENTS,
    };
    class FXWorkshopMenu : public BSGFxShaderFXTarget {
    public:
        FXWorkshopMenu(const Scaleform::GFx::Value & arFlashObject);
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground1;  // 0xb0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground2;  // 0xb8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground3;  // 0xc0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground4;  // 0xc8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground5;  // 0xd0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground6;  // 0xd8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground7;  // 0xe0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappyBackground8;  // 0xe8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ButtonBackground;  // 0xf0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > IconCardBackground;  // 0xf8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequirementsListBackground;  // 0x100
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessPeopleBase;  // 0x108
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessFoodBase;  // 0x110
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessWaterBase;  // 0x118
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessPowerBase;  // 0x120
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessSafetyBase;  // 0x128
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessBedsBase;  // 0x130
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyValue;  // 0x138
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyLabel;  // 0x140
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyIcon;  // 0x148
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessHappyArrow;  // 0x150
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessSizeBase;  // 0x158
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > HappinessBarBrackets;  // 0x160
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequirementsBase;  // 0x168
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ItemName;  // 0x170
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > SelectionBracket;  // 0x178
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ItemCounts;  // 0x180
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > NewRecipeIcon;  // 0x188
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > IconCardBracketsAndText;  // 0x190
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > ProducesIcons;  // 0x198
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequiresIcon1;  // 0x1a0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RequiresIcon2;  // 0x1a8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > AssignmentIcon;  // 0x1b0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > RowBrackets;  // 0x1b8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > DisplayPath;  // 0x1c0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > PerkPanel1;  // 0x1c8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > PerkPanel2;  // 0x1d0
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > DescriptionBase;  // 0x1d8
        std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > IconBackground;  // 0x1e0
    };
    WorkshopMenu(const UIMessage &);
    virtual ~WorkshopMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void PreDisplay();
    static void ShowWorkshopMenu();
    static void HideWorkshopMenu(bool aAllowReentry);
    static void CloseWorkshop(bool aAllowReentry);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString & arCustomRendererName) const;
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString & arRendererName);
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
    virtual void OnMenuStackChanged(const BSFixedString & arTopMenuName, bool abPassesTopMenuTest);
    void InitialLoadDisplay3D();
    void AddLoadTask(BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator> & arLoadTaskA, TESForm * apForm, unsigned short auiRow, unsigned int auiPos, unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn, unsigned int auiUniqueIndex);
    void LoadDisplay3D(bool, bool);
    void UpdateValidDirectionArrows();
    void UpdateRequirements(bool abStringingWire);
    void FinishItemLoadTask(unsigned int uiIndex);
    void PlaceAndAttachItem(TESBoundObject * pboundObj, NiAVObject * pobj, unsigned int uirow, unsigned int uicolumn, float afItemRotation);
    void SetPositionRotationAndStoredItemCount(TESBoundObject * pboundObj, NiAVObject * pobj, unsigned int uirow, unsigned int uicolumn, float afItemRotation);
    void SetItemCount(unsigned int auiCount);
    void SetItemIsNew(unsigned int aOriginFile);
    unsigned int ShouldShowTagForSearch();
    bool ShouldShowRow(unsigned int auiRow);
    bool ShouldShowColumn(unsigned int auiRow, unsigned int auiColumn);
    void ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short & auiPlacedRow, unsigned short & auiPlacedColumn);
    TESObjectREFR * GetWorkshopPickRef() const;
    bool CanBuildCurrentItem(unsigned short uiCurrentRow, unsigned int uicolumn);
    void UpdateHappinessBar();
    static const unsigned int uiMaxRowCount_C;
    static const unsigned int uiMaxDisplayModels_C;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];  // 0x100
    BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator> DisplayItemModelsA;  // 0x160
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> IconBG_CachedColorFXInfosA;  // 0x178
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> IconBG_CachedBackgroundFXInfosA;  // 0x190
    BSReadWriteLock IconBG_CachedQuadsLock;  // 0x1a8
    Inventory3DManager _3DModelManager;  // 0x1b0
    BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator> spLoadTaskA;  // 0x2f0
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;  // 0x308
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];  // 0x320
    BSTSmartPointer<WorkshopMenuGeometry, BSTSmartPointerIntrusiveRefCount> spDisplayGeometry;  // 0x380
    BSFixedString DPadInput;  // 0x388
    BGSListForm IncludeList;  // 0x390
    BGSListForm ExcludeList;  // 0x3d8
    double LastBudget;  // 0x420
    unsigned short uiTopMenuCount;  // 0x428
    bool bInputAdjustMode;  // 0x42a
    bool bVerticalAdjustment;  // 0x42b
    bool bDisableAdjustOnThumbEvent;  // 0x42c
    bool bInitialized;  // 0x42d
    bool bInEditMode;  // 0x42e
    bool bElectricalDevice;  // 0x42f
    bool bUseMovementAsDirectional;  // 0x430
    bool bMotionBlurActive;  // 0x431
    bool bExitDebounce;  // 0x432
private:
    std::unique_ptr<WorkshopMenu::FXWorkshopMenu, std::default_delete<WorkshopMenu::FXWorkshopMenu> > pWorkshopMenuBase;  // 0x438
};

class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted {
public:
    WorkshopMenuGeometry();
    void Update(float afDeltaTime);
    bool IsFinishedLoading() const;
    void ClearLineLoadingTask();
    void SetGeometryAlpha(const char * apName, float afAlpha);
private:
    virtual void BackgroundTaskFinishedLoading();
protected:
    NiPointer<NiNode> spdbGlass;  // 0x20
    NiPointer<NiNode> spDisplay3DRoot;  // 0x28
};

struct DisplayItemModel : public BaseLoadedInventoryModel {
    DisplayItemModel(TESForm * apItemBase, TESBoundObject * apModelObj, NiPointer<NiAVObject> & aspModel, float afBoundRadius, unsigned int auiUniqueIndex, unsigned short uiColumn, unsigned short auiIndex, unsigned short auiRow);
    float fItemRotation;  // 0x40
    unsigned int uiUniqueIndex;  // 0x44
    unsigned short uiColumn;  // 0x48
    unsigned short uiIndex;  // 0x4a
    unsigned short uiRow;  // 0x4c
};
