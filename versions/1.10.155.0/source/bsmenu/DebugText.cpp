#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/idebugtextdefs.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"

#undef BS_FILE
#define BS_FILE "DebugText.cpp"
extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QDebugTextMenu(); }
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
namespace BSGraphics { extern State gState; }
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", MakeRGBA(255, 251, 233, 255));

void DebugText::Free() {
    if (pInstance) {
        delete pInstance;
        pInstance = 0;
    }
}

void DebugText::ToggleDebugPages() {
    bDebugPages = !bDebugPages;
    ResetDebugMenu();
}

void DebugText::ToggleFullHelp() {
    bFullHelp = !bFullHelp;
    ResetDebugMenu();
}

void DebugText::ResetDebugMenu() {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 184);
    Instance(true)->DeleteAllDebugText();
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDebugTextMenu(), bFullHelp || bDebugPages ? UIMT_SHOW : UIMT_HIDE);
}

void DebugText::Reset() {
    float fDebugTextFontHeight = GetDebugTextFontHeight();
    iFontHeight = static_cast<int>(fDebugTextFontHeight);
    iHeight[0] = (bFullHelp ? 4 : 1) * static_cast<int>(fDebugTextFontHeight) + iDebugTextTopBottomOffset.Int();
    iHeight[1] = (bFullHelp ? 4 : 1) * iFontHeight + iDebugTextTopBottomOffset.Int();
    iHeight[2] = (bFullHelp ? 4 : 1) * iFontHeight + iDebugTextTopBottomOffset.Int();
    iXLocation[1] = BSGraphics::gState.uiBackBufferWidth - iDebugTextLeftRightOffset.Int();
    int iValue = iXLocation[1];
    iXLocation[0] = iDebugTextLeftRightOffset.Int();
    iXLocation[2] = (iValue - iDebugTextLeftRightOffset.Int() >> 1) + iDebugTextLeftRightOffset.Int();
}

void DebugText::SkipLine(DEBUGTEXT_LOCATION aeLocation, int aiSkip) {
    iHeight[aeLocation] += iFontHeight * aiSkip;
}

int DebugText::GetCurrentLine(DEBUGTEXT_LOCATION aeLocation) {
    return iHeight[aeLocation];
}

int DebugText::GetLineHeight() const {
    return iFontHeight;
}

void DebugText::HandleQueuedPrints() {}

NiNode *DebugText::CreateDebugText(const char *apString, float afValue, float afValue2, int aiValue, int aiValue2,
                                   const NiColorA *apColorA) {
    return 0;
}

bool DebugText::AddFloatingText(NiNode *apTarget, const char *apString, int aiHeight, float afDie) {
    return false;
}

bool DebugText::AddFloatingText(NiAVObject *apTarget, const char *apString, int aiHeight, float afDie) {
    if (apTarget)
        apTarget->IsNode();
    return false;
}
