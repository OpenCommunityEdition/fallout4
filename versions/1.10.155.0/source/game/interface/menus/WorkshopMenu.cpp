#include <math.h>
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/examineconfirmmenu.h"
#include "game/interface/menus/favoritesmenu.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/promptmenu.h"
#include "game/interface/menus/workshopmenu.h"
#include "game/interface/menus/workshopmenu.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/workshop.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace Workshop { Workshop::WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn); }
namespace Workshop { extern unsigned short uiCurrentRow; }
extern SettingT<GameSettingCollection> sWorkshopMenuPromptText;
extern SettingT<INISettingCollection> fWorkshopReenterTime;
namespace InterfaceStrings { const BSFixedString &QWorkshopMenu(); }
namespace Workshop { bool CanGoDown(); }
namespace Workshop { bool CanGoLeft(); }
namespace Workshop { bool CanGoRight(); }
namespace Workshop { bool CanGoUp(); }
namespace Workshop { bool GetPlayerInPlayableArea(); }
namespace InterfaceStrings { const BSFixedString &QExamineConfirmMenu(); }
namespace Workshop { unsigned int GetGeneratedPower(const TESObjectREFR &); }
namespace Workshop { unsigned int GetFood(const TESObjectREFR &); }
namespace Workshop { unsigned int GetWater(const TESObjectREFR &); }
namespace Workshop { unsigned int GetBeds(const TESObjectREFR &); }
namespace Workshop { unsigned int GetSafety(const TESObjectREFR &); }
namespace Workshop { unsigned int GetPopulation(const TESObjectREFR &); }
namespace Workshop { unsigned int GetHappiness(const TESObjectREFR &); }
namespace Workshop { int GetFoodRating(const TESObjectREFR &); }
namespace Workshop { int GetWaterRating(const TESObjectREFR &); }
namespace Workshop { int GetSafetyRating(const TESObjectREFR &); }
namespace Workshop { int GetBedsRating(const TESObjectREFR &); }
namespace Workshop { int GetHappinessTarget(const TESObjectREFR &); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace Workshop { TESObjectREFR *StartNearbyWorkshop(StartWorkshopStatus &); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\WorkshopMenu.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace nsPromptMenu { void ShowMenu(IPromptMenuRequest *); }
namespace Workshop { void RequestExitWorkshop(bool); }
namespace Workshop { bool QNewItemMode(); }
namespace Workshop { void ToggleEditMode(const ContextData &); }
namespace Workshop { bool HasActiveEditItem(); }
namespace Workshop { void CancelActiveEdit(const ContextData &); }
namespace Workshop { extern bool bMenuModeFlag; }
namespace Workshop { extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlacementItem; }
extern BSFixedString strPlacementStatusChanged;
extern BSFixedString strWorkshopMenu3D;
namespace Workshop { bool GetAvailableCount(unsigned int &, unsigned int, unsigned int); }
namespace Workshop {
extern unsigned short uiCurrentRow;
}
namespace Workshop {
WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn);
}
namespace Workshop {
BSPointerHandle<TESObjectREFR> QSharedWorkshopContainer();
}
extern SettingT<GameSettingCollection> *ItemCardTextSettings[5];

SettingT<INISettingCollection> fWorkshopAnimTime("fWorkshopAnimTime:Interface", 500.0f);
SettingT<INISettingCollection> fWorkshopRotateSpeed("fWorkshopRotateSpeed:Interface", 1.0f);
SettingT<INISettingCollection> fWorkshopFadeOut3DAlpha("fWorkshopFadeOut3DAlpha:Interface", 0.75f);
SettingT<INISettingCollection> fWorkshopReenterTime("fWorkshopReenterTime:Interface", 45.0f);
SettingT<INISettingCollection> fWorkshopDirectionalLightXYAngle("fWorkshopDirectionalLightXYAngle:Interface", -80.0f);
SettingT<INISettingCollection> fWorkshopDirectionalLightZAngle("fWorkshopDirectionalLightZAngle:Interface", -20.0f);
SettingT<INISettingCollection> fWorkshopDirectionalLightColorR("fWorkshopDirectionalLightColorR:Interface", 0.7f);
SettingT<INISettingCollection> fWorkshopDirectionalLightColorG("fWorkshopDirectionalLightColorG:Interface", 0.7f);
SettingT<INISettingCollection> fWorkshopDirectionalLightColorB("fWorkshopDirectionalLightColorB:Interface", 0.65f);
SettingT<INISettingCollection> fWorkshopDirectionalLIghtDimmer("fWorkshopDirectionalLIghtDimmer:Interface", 3.0f);
SettingT<INISettingCollection> fWorkshopMenuItem3DScale("fWorkshopMenuItem3DScale:Interface", 6.0f);
SettingT<INISettingCollection> fWorkshopMenuItemGlassPosition("fWorkshopMenuItemGlassPosition:Interface", 570.0f);
SettingT<INISettingCollection> fWorkshopMenuItem3DCameraFOV("fWorkshopMenuItem3DCameraFOR:Interface", 53.0f);

namespace {

HappinessBarData::HappinessBarData() : generatedPower(0), food(0), water(0), beds(0), safety(0), population(0), happiness(0),
                                   foodRating(0), waterRating(0), safetyRating(0), happinessTarget(0), bedsRating(0), firstTime(true) {}

HappinessBarData::HappinessBarData(TESObjectREFR &arWorkshop) {
    generatedPower = Workshop::GetGeneratedPower(arWorkshop);
    food = Workshop::GetFood(arWorkshop);
    water = Workshop::GetWater(arWorkshop);
    beds = Workshop::GetBeds(arWorkshop);
    safety = Workshop::GetSafety(arWorkshop);
    population = Workshop::GetPopulation(arWorkshop);
    happiness = Workshop::GetHappiness(arWorkshop);
    foodRating = Workshop::GetFoodRating(arWorkshop);
    waterRating = Workshop::GetWaterRating(arWorkshop);
    safetyRating = Workshop::GetSafetyRating(arWorkshop);
    bedsRating = Workshop::GetBedsRating(arWorkshop);
    happinessTarget = Workshop::GetHappinessTarget(arWorkshop);
}

void HappinessBarData::Set(const HappinessBarData &arSource) {
    generatedPower = arSource.generatedPower;
    food = arSource.food;
    water = arSource.water;
    beds = arSource.beds;
    safety = arSource.safety;
    population = arSource.population;
    happiness = arSource.happiness;
    foodRating = arSource.foodRating;
    waterRating = arSource.waterRating;
    safetyRating = arSource.safetyRating;
    happinessTarget = arSource.happinessTarget;
    bedsRating = arSource.bedsRating;
    firstTime = false;
}

void HappinessBarData::Reset() {
    firstTime = true;
}

}  // namespace

namespace nsWorkshopMenu {

BSFixedString strUpdateButtons("Update Buttons");
BSFixedString strItemScrapped("ItemScrapped");
BSFixedString strWorkshopMenu3D("WorkshopMenu3D");
BSFixedString strPlacementStatusChanged("PlacementStatusChanged");

}  // namespace nsWorkshopMenu

nsWorkshopMenu::WorkshopMenuPromptRequest::WorkshopMenuPromptRequest() {
    strPromptInput = UserEvents::QTogglePOV();
    strPromptMessage << sWorkshopMenuPromptText.uValue.str;
    bUseHeldInput = true;
    MessageDurationSecs = fWorkshopReenterTime.uValue.f;
}

namespace nsWorkshopMenu {

void WorkshopMenuPromptRequest::onPromptPressed() {
    if (BSInputEnableManager::QInstance().UserEventEnabled(1)) {
        pPlayer->StopDialogueCamera(false, false);
        Workshop::StartWorkshopStatus eStartWorkshopStatus = Workshop::SWS_COUNT;
        Workshop::StartNearbyWorkshop(eStartWorkshopStatus);
        PlayerControls::QInstance().ClearTogglePOV();
    }
}

}  // namespace nsWorkshopMenu

bool nsWorkshopMenu::WorkshopMenuPromptRequest::Continue() {
    return Workshop::GetPlayerInPlayableArea() && !pPlayer->GetSitSleepState();
}

SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);

void WorkshopMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    bool ret = ExamineConfirmMenu::GetAndClearConfirmDebounce();
    if (ret || !ExamineConfirmMenu::QConfirmCallback())
        return;
    if (!UI::QInstance().GetMenuOpen(InterfaceStrings::QExamineConfirmMenu())) {
        if (ExamineConfirmMenu::QLastResult())
            ExamineConfirmMenu::QConfirmCallback()->OnAccept();
        ExamineConfirmMenu::SetConfirmCallback(0);
    }
}

void WorkshopMenu::PreDisplay() {
    _3DModelManager.Display();
}

void WorkshopMenu::ShowWorkshopMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 880);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QWorkshopMenu(), UIMT_SHOW);
}

void WorkshopMenu::HideWorkshopMenu(bool aAllowReentry) {
    AutoMemContext memContext(MC_UI_SYSTEM, true, BS_FILE, 895);
    if (aAllowReentry)
        nsPromptMenu::ShowMenu(new nsWorkshopMenu::WorkshopMenuPromptRequest);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QWorkshopMenu(), UIMT_HIDE);
}

void WorkshopMenu::CloseWorkshop(bool aAllowReentry) {
    Workshop::RequestExitWorkshop(aAllowReentry);
}

SettingT<INISettingCollection> fWorkshopRepeatTime("fWorkshopRepeatTime:Interface", 0.25f);

namespace {

const char *GetItemCardText(const ItemCardType aType) {
    return aType < ICT_COUNT ? ItemCardTextSettings[static_cast<unsigned int>(aType)]->String() : "";
}

}  // namespace

SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);

bool WorkshopMenu::ShouldShowColumn(unsigned int auiRow, unsigned int auiColumn) {
    return !LeftRightGlassAnimationInterpolator[auiRow].GetInitialized() || (LeftRightGlassAnimationInterpolator[auiRow].QFinishValue() == 0.0f && auiColumn >= 1 && auiColumn <= 9)
        || (LeftRightGlassAnimationInterpolator[auiRow].QFinishValue() == 1.0f && auiColumn >= 2 && auiColumn <= 10);
}

void WorkshopMenu::ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short &auiPlacedRow,
    unsigned short &auiPlacedColumn) {
    auiPlacedRow = (fabsf(UpDownGlassAnimationInterpolator.QFinishValue() - 1.0f) <= 0.01f ? 2 : 1) - Workshop::uiCurrentRow + auiRow;
    unsigned int uiselectedIndexOffset = 0;
    Workshop::GetSelectedWorkshopMenuNode(auiRow, uiselectedIndexOffset);
    auiPlacedColumn = static_cast<unsigned short>(auiRow == Workshop::uiCurrentRow
        && LeftRightGlassAnimationInterpolator[auiPlacedRow].GetInitialized()
        && fabsf(LeftRightGlassAnimationInterpolator[auiPlacedRow].QFinishValue()) > 0.01f ? 6 : 5) - uiselectedIndexOffset + auiCurrentColum;
}

void WorkshopMenu::ResetOnInput() {
    Workshop::ContextData kContextData(*pPlayer);
    if (Workshop::QNewItemMode())
        Workshop::ToggleEditMode(kContextData);
    else if (Workshop::HasActiveEditItem())
        Workshop::CancelActiveEdit(kContextData);
    bInEditMode = false;
    Workshop::bMenuModeFlag = false;
    Workshop::hPlacementItem = BSUntypedPointerHandle<21, 5>::hNull;
}

DisplayItemModel::DisplayItemModel(TESForm *apItemBase, TESBoundObject *apModelObj, NiPointer<NiAVObject> &aspModel, float afBoundRadius,
                                   unsigned int auiUniqueIndex, unsigned short uiColumn, unsigned short auiIndex, unsigned short auiRow) :
                                   BaseLoadedInventoryModel(apItemBase, apModelObj, aspModel, afBoundRadius), fItemRotation(0.0f),
                                   uiUniqueIndex(auiUniqueIndex), uiColumn(uiColumn), uiIndex(auiIndex), uiRow(auiRow) {}

BSEventNotifyControl WorkshopMenu::ProcessEvent(const Workshop::BuildableAreaEvent &arBuildableAreaEvent,
                                                BSTEventSource<Workshop::BuildableAreaEvent> *apTEventSource) {
    return Continue;
}

BSEventNotifyControl WorkshopMenu::ProcessEvent(const Workshop::PlacementStatusEvent &arPlacementStatusEvent,
                                                BSTEventSource<Workshop::PlacementStatusEvent> *apTEventSource) {
    BSUIMessageData::SendUIStringMessage(InterfaceStrings::QWorkshopMenu(), UIMT_USER_EVENT, strPlacementStatusChanged);
    return Continue;
}

void WorkshopMenu::OnMenuStackChanged(const BSFixedString &arTopMenuName, bool abPassesTopMenuTest) {
    IMenu::OnMenuStackChanged(arTopMenuName, abPassesTopMenuTest);
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(strWorkshopMenu3D);
    if (pByName) {
        if (IsMenuDisplayEnabled())
            pByName->Enable(false);
        else
            pByName->Disable();
    }
}

bool WorkshopMenu::CanBuildCurrentItem(unsigned short uiCurrentRow, unsigned int uicolumn) {
    unsigned int uiValue;
    return ((!Workshop::GetAvailableCount(uiValue, uiCurrentRow, uicolumn) ? 0 : uiValue) != 0) ? true : false;
}

void WorkshopMenu::UpdateValidDirectionArrows() {
    Scaleform::GFx::Value args[4];
    args[0].SetBoolean(Workshop::CanGoLeft());
    args[1].SetBoolean(Workshop::CanGoRight());
    args[2].SetBoolean(Workshop::CanGoUp());
    args[3].SetBoolean(Workshop::CanGoDown());
    MenuObj.Invoke("SetValidDirections", 0, args, 4);
}

void WorkshopMenu::TransferCachedShaderFXQuadsForRenderer(const BSFixedString &arRendererName) {
    if (arRendererName == Get3DRendererName())
        GameMenuBase::TransferCachedShaderFXQuadsForRenderer(arRendererName);
    else if (arRendererName == strWorkshopMenu3D) {
        Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(strWorkshopMenu3D);
        if (pByName) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(IconBG_CachedQuadsLock);
            pByName->TransferCachedShaderFXQuadsForRenderer(IconBG_CachedColorFXInfosA, IconBG_CachedBackgroundFXInfosA);
        }
    }
}

unsigned int WorkshopMenu::ShouldShowTagForSearch() {
    unsigned int uicolumn = 0;
    const Workshop::WorkshopMenuNode *pnode = Workshop::GetSelectedWorkshopMenuNode(Workshop::uiCurrentRow, uicolumn);
    unsigned int showTagButton = 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spworkshopsharedcont(Workshop::QSharedWorkshopContainer());
    if (pnode->pRecipe) {
        // 1: a tagged component is needed, 2: something is missing.
        pnode->pRecipe->ForEachRequiredItem([&](TESForm *apForm, unsigned int auiCount) -> BSContainer::ForEachResult {
            unsigned int uihas = 0;
            if (spworkshopsharedcont) {
                if (apForm->IsBoundObject())
                    uihas = spworkshopsharedcont->GetInventoryObjectCount(static_cast<TESBoundObject *>(apForm));
                if (apForm->GetFormType() == CMPO_ID)
                    uihas += spworkshopsharedcont->GetComponentItemCount(static_cast<BGSComponent *>(apForm), true);
            }
            if (FavoritesManager::QInstance().IsComponentFavorite(static_cast<TESBoundObject *>(apForm)))
                showTagButton |= 1;
            else if (uihas < auiCount)
                showTagButton |= 2;
            return showTagButton ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return showTagButton;
}

BSEventNotifyControl WorkshopMenu::ProcessEvent(const UserEventEnabledEvent &arEvent, BSTEventSource<UserEventEnabledEvent> *) {
    if (arEvent.QSenderID() != UserEvents::SENDER_MENU && !(arEvent.QUserEventFlag() & 1) && arEvent.QOldUserEventFlag() & 1) {
        AutoMemContext scope(MC_UI_SYSTEM, false, __FILE__, __LINE__);
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QWorkshopMenu(), UIMT_HIDE);
    }
    return Continue;
}
