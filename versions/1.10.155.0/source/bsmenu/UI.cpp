#include "bscore/bstarray.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/ui.local.h"
#include "bsmenu/uimessage.h"
#include "scaleform/kernel/sf_refcount.h"

UIMenuEntry::UIMenuEntry() {
    spMenu = 0;
    pfCreate = 0;
    pfStaticUpdate = 0;
}

bool UI::ShouldPassToAllMenus(const UIMessage &aMessage) {
    return (aMessage.QType() - 7 & ~0x4) == 0;
}

namespace {

CloseAllMenusFunctor::CloseAllMenusFunctor(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> &arStack) : rMenuStack(arStack) {}

}  // namespace
