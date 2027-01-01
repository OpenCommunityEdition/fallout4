#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/titlesequencemenu.h"
#include "scaleform/gfx/gfx_player.h"

extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QTitleSequenceMenu(); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

namespace TitleSequenceMenuUtils {

void ShowTitleSequenceMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTitleSequenceMenu(), UIMT_SHOW);
}

void HideTitleSequenceMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTitleSequenceMenu(), UIMT_HIDE);
}

void StartSequence(const BSFixedString &arString) {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    BSUIMessageData::SendUIStringMessage(InterfaceStrings::QTitleSequenceMenu(), UIMT_UPDATE, arString);
}

}  // namespace TitleSequenceMenuUtils

TitleSequenceMenu::TitleSequenceMenu(const UIMessage &arUIMessage) {
    BSScaleformManager::QInstance().LoadMovie(*this, pUIMovie, "Titles", "", Scaleform::GFx::Movie::SM_ShowAll, 0.0f);
    ucDepthPriority = 10;
}

TitleSequenceMenu::~TitleSequenceMenu() {}

void TitleSequenceMenu::ShowTitleSequenceMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTitleSequenceMenu(), UIMT_SHOW);
}

void TitleSequenceMenu::HideTitleSequenceMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTitleSequenceMenu(), UIMT_HIDE);
}

void TitleSequenceMenu::StartSequence(const BSFixedString &arSequenceName) {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    BSUIMessageData::SendUIStringMessage(InterfaceStrings::QTitleSequenceMenu(), UIMT_UPDATE, arSequenceName);
}
