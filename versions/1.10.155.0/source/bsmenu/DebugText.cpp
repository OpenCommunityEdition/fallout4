#include "bsmain/xinisetting.h"
#include "bsmenu/debugtext.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"

SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", MakeRGBA(255, 251, 233, 255));

void DebugText::ToggleDebugPages() {
    bDebugPages = !bDebugPages;
    ResetDebugMenu();
}

void DebugText::ToggleFullHelp() {
    bFullHelp = !bFullHelp;
    ResetDebugMenu();
}

void DebugText::HandleQueuedPrints() {}

NiNode *DebugText::CreateDebugText(const char *apString, float afValue, float afValue2, int aiValue, int aiValue2, const NiColorA *apColorA) {
    return 0;
}

bool DebugText::AddFloatingText(NiNode *apTarget, const char *apString, int aiHeight, float afDie) {
    return false;
}
