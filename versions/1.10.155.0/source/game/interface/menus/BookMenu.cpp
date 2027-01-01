#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/bookmenu.h"
#include "game/interface/menus/bookmenu.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"

namespace BGSAnimSoundStateManager { bool IsAnimSoundTag(const BSFixedString &, unsigned int); }
namespace UIUtils { void PlayMenuSound(const char *); }
namespace { extern BookMenu *pBookMenu; }

SettingT<INISettingCollection> fBookPosHeightPercentage("fBookPosHeightPercentage:Interface", 0.5f);
SettingT<INISettingCollection> fBookPosWidthPercentage("fBookPosWidthPercentage:Interface", 0.5f);
SettingT<INISettingCollection> fBookDistance("fBookDistance:Interface", 110.0f);
SettingT<INISettingCollection> fNoteDistance("fNoteDistance:Interface", 36.0f);
SettingT<INISettingCollection> fBookOpenTime("fBookOpenTime:Interface", 1000.0f);
SettingT<INISettingCollection> fBookXRotation("fBookXRotation:Interface", -25.0f);
SettingT<INISettingCollection> fBookMenuLightPosX("fBookMenuLightPosX:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightPosY("fBookMenuLightPosY:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightPosZ("fBookMenuLightPosZ:Interface", 80.0f);
SettingT<INISettingCollection> fBookMenuLightDiffuseX("fBookMenuLightDiffuseX:Interface", 1.0f);
SettingT<INISettingCollection> fBookMenuLightDiffuseY("fBookMenuLightDiffuseY:Interface", 1.0f);
SettingT<INISettingCollection> fBookMenuLightDiffuseZ("fBookMenuLightDiffuseZ:Interface", 1.0f);
SettingT<INISettingCollection> fBookMenuLightSpecularX("fBookMenuLightSpecularX:Interface", 650.0f);
SettingT<INISettingCollection> fBookMenuLightSpecularY("fBookMenuLightSpecularY:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightSpecularZ("fBookMenuLightSpecularZ:Interface", 0.0f);
SettingT<INISettingCollection> fBookMenuLightDimmerVal("fBookMenuLightDimmerVal:Interface", 1.33f);

namespace {

BSFixedString strOpen("Open");
BSFixedString strClose("Close");
BSFixedString strNext("PageForward");
BSFixedString strPrevious("PageBack");
BSFixedString strPageFlipping("bPageFlipping");

LocationRotationInterpolator::LocationRotationInterpolator() {}

void LocationRotationInterpolator::GetRotation(NiQuaternion &arRotation) {
    arRotation.Slerp(GetPercent(), *Rotations, Rotations[1]);
}

bool LocationRotationInterpolator::GetFinished() {
    return bFinished;
}

LocationRotationInterpolator BookMovement;

}  // namespace

void BookMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("SetButtonVisibility", 0);
}

void BookMenu::Call(const Scaleform::GFx::FunctionHandler::Params &arParams) {
    if (arParams.ArgCount == 3)
        SetButtonVisibility(arParams.pArgs->GetInt(), arParams.pArgs[1].GetInt(), arParams.pArgs[2].GetInt());
}

BSEventNotifyControl BookMenu::ProcessEvent(const BSAnimationGraphEvent &arAnimationGraphEvent,
                                            BSTEventSource<BSAnimationGraphEvent> *apTEventSource) {
    if (BGSAnimSoundStateManager::IsAnimSoundTag(arAnimationGraphEvent.TagC, arAnimationGraphEvent.PayloadC.QLength()))
        UIUtils::PlayMenuSound(arAnimationGraphEvent.PayloadC.QString());
    return Stop;
}

void BookMenu::BackgroundTaskFinishedLoading() {
    if (spBookModel)
        SetAnimationGraphTargets(*spBookModel, true);
}

void BookMenu::SetBookVisibility(bool aVisible) {
    if (pBookMenu && pBookMenu->spBookModel)
        pBookMenu->spBookModel->SetAppCulled(!aVisible);
}
