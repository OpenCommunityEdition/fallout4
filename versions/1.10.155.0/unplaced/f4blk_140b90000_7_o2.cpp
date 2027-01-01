#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"


// 1.10.163: 0x140b97854
namespace f4m_140b97854 {
// src: RTTI PipboyMenu, reasoned names for the two base interfaces
struct PipboyMenuPrimary
{
    virtual void* FUN_140b97920(unsigned int flags) = 0;
    unsigned int refCount;
};

struct PipboyMenuSecondary
{
    virtual void* FUN_140b97920(unsigned int flags) = 0;
};

// src: RTTI PipboyMenu
// The secondary slot forwards to the same deleting destructor as the primary slot.
class PipboyMenu : public PipboyMenuPrimary, public PipboyMenuSecondary
{
public:
    virtual void* FUN_140b97920(unsigned int flags) override;

    template <class Count>
    explicit PipboyMenu(Count initialCount)
    {
        refCount = initialCount;
    }
};

template PipboyMenu::PipboyMenu(unsigned int);
}   // namespace f4m_140b97854
