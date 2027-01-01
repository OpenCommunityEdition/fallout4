#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/promptmenu.h"
#include "game/interface/menus/workshopmenu.h"
#include "game/interface/menus/workshopmenu.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QWorkshopMenu(); }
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

void HappinessBarData::Reset() {
    firstTime = true;
}

}  // namespace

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

SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);

void WorkshopMenu::PreDisplay() {
    _3DModelManager.Display();
}

void WorkshopMenu::ShowWorkshopMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QWorkshopMenu(), UIMT_SHOW);
}

void WorkshopMenu::HideWorkshopMenu(bool aAllowReentry) {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    if (aAllowReentry)
        nsPromptMenu::ShowMenu(new nsWorkshopMenu::WorkshopMenuPromptRequest);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QWorkshopMenu(), UIMT_HIDE);
}

void WorkshopMenu::CloseWorkshop(bool aAllowReentry) {
    Workshop::RequestExitWorkshop(aAllowReentry);
}

SettingT<INISettingCollection> fWorkshopRepeatTime("fWorkshopRepeatTime:Interface", 0.25f);
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);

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
