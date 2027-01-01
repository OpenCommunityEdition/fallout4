#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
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

namespace { extern BSReadWriteLock MenuStackRWLock; }
namespace InterfaceStrings { const BSFixedString &QTopMenu(); }
namespace { extern BSSpinLock GFxStateChangeLock; }

namespace {

BSReadWriteLock MenuStackRWLock;
BSReadWriteLock MenuMapRWLock;
BSSpinLock GFxStateChangeLock;

}  // namespace

UIMenuEntry::UIMenuEntry() : pfCreate(0), pfStaticUpdate(0) {}

UIMenuEntry::UIMenuEntry(const UIMenuEntry &aMenuEntry) : spMenu(aMenuEntry.spMenu), pfCreate(aMenuEntry.pfCreate),
    pfStaticUpdate(aMenuEntry.pfStaticUpdate) {
}

const UIMenuEntry &UIMenuEntry::operator=(const UIMenuEntry &aMenuEntry) {
    spMenu = aMenuEntry.spMenu;
    pfCreate = aMenuEntry.pfCreate;
    pfStaticUpdate = aMenuEntry.pfStaticUpdate;
    return *this;
}

UI::~UI() {}

bool UI::QItemMenuOpen() const {
    return uiItemMenuMode.Get() > 0;
}

namespace {

int MenuStackCompare(const Scaleform::Ptr<IMenu> &aLhs, const Scaleform::Ptr<IMenu> &aRhs) {
    int iret = 0;
    unsigned char firstValue = (*aLhs).QPriority();
    unsigned char secondValue = (*aRhs).QPriority();
    if (firstValue > secondValue) {
        iret = 1;
    } else if (secondValue > firstValue)
        iret = -1;
    return iret;
}

}  // namespace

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

bool UI::GetMenuOpen(IMenu *apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> > &arIter) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> menuStackLock(MenuStackRWLock);
    bool bmenuOpen = false;
    for (BSTArrayIterator<Scaleform::Ptr<IMenu> > iter = MenuStack.begin(); !bmenuOpen && MenuStack.QSize()
        && iter != MenuStack.end(); ++iter) {
        if (*iter == apMenu) {
            arIter = iter;
            bmenuOpen = true;
        }
    }
    return bmenuOpen;
}

bool UI::QUseLargeCacheRenderMode() const {
    return uiLargeCacheRenderModeCount > 0;
}

void UI::UpdateControllerType() {
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QTopMenu(), UIMT_UPDATE_CONTROLLER);
}

namespace {

CloseAllMenusFunctor::CloseAllMenusFunctor(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> &arStack) : rMenuStack(arStack) {}

}  // namespace

bool UI::UseFreezeFrameMenuBackground() const {
    return uiFreezeFrameMenuBG > 0;
}

bool UI::UseFreezeFrameDuringGamePause() const {
    return uiFreezeFramePause > 0;
}

bool UI::GetSavingAllowed() const {
    return !uiSavingDisabled;
}
