#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bsttuple.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"

#undef BS_FILE
#define BS_FILE "Interface\\Menus\\WorkbenchMenuBase.cpp"
extern BSFixedString strWorkbenchItem3D;
namespace { extern BSSoundHandle hCraftingSoundLoop; }
extern BSTimer appTimer;
extern SettingT<GameSettingCollection> sCannotBuildMessage;
namespace SendHUDMessage { void ShowHUDMessage(const char *, const char *, bool, bool); }
namespace BGSTypedFormValuePair { void Copy(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *); }
namespace BSGraphics { extern State gState; }

SettingT<INISettingCollection> fExamine3DScreenPositionX("fExamine3DScreenPositionX:Interface", 0.5f);
SettingT<INISettingCollection> fExamine3DScreenPositionY("fExamine3DScreenPositionY:Interface", 0.35f);
SettingT<INISettingCollection> fExamineAnimTime("fExamineAnimTime:Interface", 128.0f);
SettingT<INISettingCollection> fWorkbenchItemScreenScale("fWorkbenchItemScreenScale:Interface", 1.5f);
SettingT<INISettingCollection> uModConsumptionSoundTime("uModConsumptionSoundTime:Interface", 250u);

void WorkbenchMenuBase::PreDisplay() {
    BSASSERT(175, IsMenuDisplayEnabled(), "IsMenuDisplayEnabled()");
    _3DModelManager.Display();
}

void WorkbenchMenuBase::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("RegisterComponents", 0);
    MapCodeMethodToASFunction("PlaySound", 1);
    MapCodeMethodToASFunction("StartAnimation", 2);
    MapCodeMethodToASFunction("ConfirmBuild", 3);
    MapCodeMethodToASFunction("StartBuildConfirm", 4);
    MapCodeMethodToASFunction("CancelConfirm", 5);
    MapCodeMethodToASFunction("HideMenu", 6);
    MapCodeMethodToASFunction("SendTutorialEvent", 7);
    MapCodeMethodToASFunction("OnAlternateButton", 8);
}

void WorkbenchMenuBase::OnMenuStackChanged(const BSFixedString &arTopMenuName, bool abPassesTopMenuTest) {
    IMenu::OnMenuStackChanged(arTopMenuName, abPassesTopMenuTest);
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(strWorkbenchItem3D);
    if (pByName) {
        if (IsMenuDisplayEnabled())
            pByName->Enable(false);
        else
            pByName->Disable();
    }
}

namespace {

void StopBackgroundSoundLoop(void *apBuffer, bool abValue) {
    if (static_cast<BSSoundHandle *>(apBuffer)->IsValid())
        static_cast<BSSoundHandle *>(apBuffer)->Stop();
}

}  // namespace

void WorkbenchMenuBase::BuildCanceled() {}

const WorkbenchMenuBase::ModChoiceData *WorkbenchMenuBase::QCurrentModChoiceData() const {
    if (uiModChoiceIndex < ModChoiceArray.QSize())
        return &ModChoiceArray[uiModChoiceIndex];
    return 0;
}

void WorkbenchMenuBase::QueueCraftingComponent(TESForm *apComponent) {
    QueuedCraftingComponentsA.Add(apComponent);
}

void WorkbenchMenuBase::StartCraftingSoundLoop(const BGSSoundDescriptorForm *apLoop) {
    if (hCraftingSoundLoop.IsValid())
        hCraftingSoundLoop.Stop();
    if (QueuedCraftingComponentsA.QSize() != 0) {
        bSoundsQueued = true;
        uiSoundTimer = appTimer.QTimeMS();
        if (apLoop) {
            BSAudioManager::QInstance().GetSoundHandle(hCraftingSoundLoop, *apLoop, 0.0f, 16, 0);
            hCraftingSoundLoop.Play();
        }
    }
}

bool WorkbenchMenuBase::GetWorkbenchHasInventory() const {
    return false;
}

void WorkbenchMenuBase::ShowBuildFailureMessage() {
    SendHUDMessage::ShowHUDMessage(sCannotBuildMessage.String(), 0, true, true);
}

void WorkbenchMenuBase::Update3DRendererPostEffect(Interface3D::Renderer *p3DRenderer) const {
    Interface3D::PostEffect eeffect = Interface3D::PE_NONE;
    if (spWorkbenchRef) {
        if (eHighlightMode == Highlight_ModMenu)
            eeffect = Interface3D::PE_MOD_MENU;
        else if (eHighlightMode == Highlight_All)
            eeffect = Interface3D::PE_MOD_MENU_HIGHLIGHT_ALL;
    }
    p3DRenderer->Offscreen_SetPostEffect(eeffect);
}

WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject *apRecipe, BGSMod::Attachment::Mod *apMod, unsigned char acRank) :
                                                pMod(apMod), pRecipe(apRecipe), pRequiredItems(0), cRank(acRank), Index(255) {
    if (pRecipe)
        pRecipe->CalcRequiredItemListForTier(pRequiredItems, acRank);
    FillPerkRankInfo();
}

WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject *apRecipe, TESBoundObject *apMod, unsigned char acRank) :
                                                pMod(reinterpret_cast<BGSMod::Attachment::Mod *>(apMod)), pRecipe(apRecipe),
                                                pRequiredItems(0), cRank(acRank), Index(255) {
    if (pRecipe)
        pRecipe->CalcRequiredItemListForTier(pRequiredItems, acRank);
    FillPerkRankInfo();
}

WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject *apRecipe, BGSMod::Attachment::Mod *apMod, unsigned char acRank,
                                                unsigned char aIndex) : pMod(apMod), pRecipe(apRecipe), pRequiredItems(0), cRank(acRank),
                                                Index(aIndex) {
    if (pRecipe)
        pRecipe->CalcRequiredItemListForTier(pRequiredItems, acRank);
    FillPerkRankInfo();
}

WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject *apRecipe, TESBoundObject *apMod, unsigned char acRank,
                                                unsigned char aIndex) : pMod(reinterpret_cast<BGSMod::Attachment::Mod *>(apMod)),
                                                pRecipe(apRecipe), pRequiredItems(0), cRank(acRank), Index(aIndex) {
    if (pRecipe)
        pRecipe->CalcRequiredItemListForTier(pRequiredItems, acRank);
    FillPerkRankInfo();
}

WorkbenchMenuBase::ModChoiceData &WorkbenchMenuBase::ModChoiceData::operator=(const WorkbenchMenuBase::ModChoiceData &arCopy) {
    if (this != &arCopy) {
        pMod = arCopy.pMod;
        pRecipe = arCopy.pRecipe;
        cRank = arCopy.cRank;
        Index = arCopy.Index;
        BGSTypedFormValuePair::Copy(pRequiredItems, arCopy.pRequiredItems);
        arCopy.RequiredPerksA.CopyTo(RequiredPerksA);
    }
    return *this;
}

void WorkbenchMenuBase::OnHideMenu() {
    --BSGraphics::gState.TaaDisableCounter;
}
