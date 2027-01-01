#include <memory>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmenu/uimessagequeue.local.h"
#include "bssystem/bsfixedstring.h"

#undef BS_FILE
#define BS_FILE "UIMessageQueue.cpp"

UIMessageQueue::~UIMessageQueue() {}

namespace {

FindUIMessageFunc::FindUIMessageFunc(const BSFixedString &arMenuName, UI_MESSAGE_TYPE aeType) : rMenuName(arMenuName), eType(aeType),
                                     bFound(false) {}

bool FindUIMessageFunc::QFound() const {
    return bFound;
}

}  // namespace

void UIMessageQueue::AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 107);
    BSAutoLock<BSSpinLock> uimessagesLock(UIMessagesLock);
    MessagesA.Add(new UIMessage(arMenu, aeType));
}
