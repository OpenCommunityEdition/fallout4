#pragma once
#include "bscore/bscoretypes.h"
#include "scaleform/kernel/sf_refcount.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class IMenu;
class UIMessage;
struct UIMenuEntry;
template <class T, class U> class BSTArray;
namespace Scaleform { template <class T> class Ptr; }

struct UIMenuEntry {
    UIMenuEntry(const UIMenuEntry & aMenuEntry);
    UIMenuEntry();
    const UIMenuEntry & operator=(const UIMenuEntry & aMenuEntry);
    Scaleform::Ptr<IMenu> spMenu;  // 0x0
    IMenu * (*pfCreate)(const UIMessage &);  // 0x8
    void (*pfStaticUpdate)();  // 0x10
};

namespace {

struct SetCaptureThreadIDFunc {
    BSContainer::ForEachResult operator()(const BSFixedString &, const UIMenuEntry &);
};

class CloseAllMenusFunctor {
    CloseAllMenusFunctor(const CloseAllMenusFunctor &);
public:
    CloseAllMenusFunctor(BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const UIMenuEntry &);
private:
    CloseAllMenusFunctor & operator=(const CloseAllMenusFunctor &);
protected:
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> & rMenuStack;  // 0x0
};

}  // namespace
