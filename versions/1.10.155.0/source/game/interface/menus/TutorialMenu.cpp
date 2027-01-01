#include "bsmain/xinisetting.h"
#include "game/interface/menus/tutorialmenu.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);

TutorialMenu::~TutorialMenu() {}

void TutorialMenu::OpenTutorialMenu(DEFAULT_OBJECT aeDEFAULT_OBJECT) {}
