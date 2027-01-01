#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bsmenu/uimessagequeue.local.h"
#include "bssystem/bsfixedstring.h"

UIMessageQueue::~UIMessageQueue() {}

namespace {

FindUIMessageFunc::FindUIMessageFunc(const BSFixedString &arMenuName, UI_MESSAGE_TYPE aeType) : rMenuName(arMenuName), eType(aeType),
                                     bFound(false) {}

bool FindUIMessageFunc::QFound() const {
    return bFound;
}

}  // namespace
