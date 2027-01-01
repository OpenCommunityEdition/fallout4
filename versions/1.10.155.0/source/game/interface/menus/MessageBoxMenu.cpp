#include "bscore/bscoremessage.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/interface/uimessagedata.h"

namespace InterfaceStrings { const BSFixedString &QLoadingMenu(); }
namespace InterfaceStrings { const BSFixedString &QMessageBoxMenu(); }

namespace nsMessageBoxMenu {

int MessageDataCompare(const MessageBoxData *apMenu1, const MessageBoxData *apMenu2) {
    if (apMenu1->eMenuDepth > apMenu2->eMenuDepth)
        return 1;
    return apMenu2->eMenuDepth <= apMenu1->eMenuDepth ? 0 : -1;
}

}  // namespace nsMessageBoxMenu

void MessageMenuManager::CreateOKMessage(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback,
                                         WARNING_TYPES aWarningContext, bool aEnsureUnique) {
    Create(apHeaderText, apBodyText, apCallback, aWarningContext, "$OK", 0, 0, 0, aEnsureUnique);
}

void MessageMenuManager::ShowMessages() {
    if (MessagesA.QSize() != 0 && !UI::QInstance().GetMenuOpen(InterfaceStrings::QLoadingMenu()))
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QMessageBoxMenu(), UIMT_SHOW);
}

void MessageMenuManager::EnableMessageContext(WARNING_TYPES aWarningContext) {
    if (aWarningContext != MAX_WARNING_TYPES)
        DisabledWarningsA[aWarningContext] = false;
}

void MessageMenuManager::DisableMessageContext(WARNING_TYPES aWarningContext) {
    if (aWarningContext != MAX_WARNING_TYPES)
        DisabledWarningsA[aWarningContext] = true;
}

void MessageMenuManager::DisableCurrentWarningContext() {
    if (QInstance().CurrentWarningContext != MAX_WARNING_TYPES)
        DisabledWarningsA[QInstance().CurrentWarningContext] = true;
}

MessageBoxMenu::~MessageBoxMenu() {
    UI::QInstance().BSTEventSource<MenuModeChangeEvent>::UnregisterSink(this);
}

void MessageBoxMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("onButtonPress", 0);
    MapCodeMethodToASFunction("PlayFocusSound", 1);
}
