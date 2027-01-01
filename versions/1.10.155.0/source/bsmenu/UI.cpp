#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/ui.local.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/kernel/sf_refcount.h"

namespace InterfaceStrings { const BSFixedString &QTopMenu(); }
namespace { extern BSSpinLock GFxStateChangeLock; }

UIMenuEntry::UIMenuEntry() {
    spMenu = 0;
    pfCreate = 0;
    pfStaticUpdate = 0;
}

const UIMenuEntry &UIMenuEntry::operator=(const UIMenuEntry &aMenuEntry) {
    spMenu = aMenuEntry.spMenu;
    pfCreate = aMenuEntry.pfCreate;
    pfStaticUpdate = aMenuEntry.pfStaticUpdate;
    return *this;
}

bool UI::ShouldPassToAllMenus(const UIMessage &aMessage) {
    return (aMessage.QType() - 7 & ~0x4) == 0;
}

namespace {

BSContainer::ForEachResult SetCaptureThreadIDFunc::operator()(const BSFixedString &arFixedString, const UIMenuEntry &arUIMenuEntry) {
    if (arUIMenuEntry.spMenu)
        arUIMenuEntry.spMenu->SetCaptureThreadID();
    return BSContainer::Continue;
}

}  // namespace

void UI::EndMenuStateChange() {
    GFxStateChangeLock.Unlock();
}

void UI::UpdateControllerType() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTopMenu(), UIMT_UPDATE_CONTROLLER);
}

namespace {

CloseAllMenusFunctor::CloseAllMenusFunctor(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> &arStack) : rMenuStack(arStack) {}

}  // namespace
