#include "bsmain/xinisetting.h"
#include "game/interface/menus/tutorialmenu.h"

SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);

TutorialMenu::~TutorialMenu() {}
