#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/workshopmenu.h"

extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QDialogueMenu(); }
namespace InterfaceStrings { const BSFixedString &QWorkshopMenu(); }

namespace DialogueMenuUtils {

void OpenMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    if (UI::QInstance().GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        WorkshopMenu::CloseWorkshop(false);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDialogueMenu(), UIMT_SHOW);
}

void CloseMenu() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QDialogueMenu(), UIMT_HIDE);
}

}  // namespace DialogueMenuUtils
