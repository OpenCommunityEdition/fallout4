#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/tutorialmenu.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);
BSTArray<DEFAULT_OBJECT, BSTArrayHeapAllocator> TutorialMenu::TutorialsShownA;

TutorialMenu::TutorialMenu(const UIMessage &) {
    SetFlag(0x400439);
    if (BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, "TutorialMenu", "Menu_mc", Scaleform::GFx::Movie::SM_ShowAll, 0.0f))
        ucDepthPriority = 15;
}

TutorialMenu::~TutorialMenu() {}

void TutorialMenu::OpenTutorialMenu(DEFAULT_OBJECT aeDEFAULT_OBJECT) {}

void TutorialMenu::Revert(BGSLoadGameBuffer *) {
    TutorialsShownA.Clear(true);
}
