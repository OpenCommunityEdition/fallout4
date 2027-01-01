#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmenu/bsguioverlay.h"
#include "bsmenu/bsguiwidget.h"
#include "bsmenu/ibsbuttonbar.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "game/debug/overlay/animationoverlay.local.h"
#include "game/debug/overlay/basicoverlay.h"
#include "game/debug/overlay/xdpagesetting.h"
#include "game/interface/menus/console.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<DPageSettingCollection> iStartPosX;
extern SettingT<DPageSettingCollection> iStartPosY;
#undef BS_FILE
#define BS_FILE "Debug\\Overlay\\AnimationOverlay.cpp"
const unsigned int AnimationOverlay::uiREGWIDTH = 210;
const unsigned int AnimationOverlay::uiREGHEIGHT = 300;
const unsigned int AnimationOverlay::uiLEFTX = 2;

const BSFixedString AnimationOverlay::NameS("Animation");

SettingT<DPageSettingCollection> AnimationOverlay::iStartPosX("iX:Animation", -1);

SettingT<DPageSettingCollection> AnimationOverlay::iStartPosY("iY:Animation", 30);

SettingT<DPageSettingCollection> AnimationOverlay::bMinimizedINI("bMinimized:Animation", true);

BasicOverlay::CInfo AnimationOverlay::CreateInfo(NameS, BSTPoint2<unsigned int>(0, 0), BSTPoint2<unsigned int>(uiREGWIDTH, uiREGHEIGHT));

AutoRegisterCreator<AnimationOverlay, BSTCreateFactoryManager<BSFixedString, BSGUIOverlay, 64> > registerAnimationOverlay(AnimationOverlay::NameS);

AnimationOverlay::~AnimationOverlay() {
}

void AnimationOverlay::DoSetPosition() {
    iStartPosX.IntR() = QInfo().Position.x;
    iStartPosY.IntR() = QInfo().Position.y;
}

void AnimationOverlay::ShowHide() {
    bMinimizedINI.BoolR() = QMinimized();
}

namespace {

GetActiveEventListFunctor::GetActiveEventListFunctor(BSTArray<BSFixedString> &arActiveEventA, BSTArray<BSFixedString> &arActiveGlobalEventA, bool abShowGlobals)
    : rActiveEventA(arActiveEventA), rActiveGlobalEventA(arActiveGlobalEventA), bShowGlobals(abShowGlobals) {
}

int FixedStringCISortFunctor(const BSFixedString &asArg1, const BSFixedString &asArg2) {
    return BSstricmp(asArg1, asArg2);
}

}  // namespace
