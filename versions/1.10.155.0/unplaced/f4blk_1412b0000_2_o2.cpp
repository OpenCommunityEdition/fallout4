#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>


// 1.10.163: 0x1412b21c8
namespace f4m_1412b21c8 {
struct SleepWaitMenuPrimaryBase_1412b21c8 {
    virtual ~SleepWaitMenuPrimaryBase_1412b21c8();
    char pad[0xd8];
};

struct SleepWaitMenuSecondaryBase_1412b21c8 {
    virtual ~SleepWaitMenuSecondaryBase_1412b21c8();
};

class SleepWaitMenu : public SleepWaitMenuPrimaryBase_1412b21c8, public SleepWaitMenuSecondaryBase_1412b21c8 {
public:
    // src: RTTI 0x1412b21c8
    virtual ~SleepWaitMenu();
};


template <class T>
void InstantiateVtable_1412b21c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1412b21c8<SleepWaitMenu>();
}   // namespace f4m_1412b21c8
