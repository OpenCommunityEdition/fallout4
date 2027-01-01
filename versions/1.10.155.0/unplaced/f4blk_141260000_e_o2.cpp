#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x14126e568
namespace f4m_14126e568 {
struct FaderMenuPrimaryBase_14126e568 {
    virtual ~FaderMenuPrimaryBase_14126e568();
    char pad[0x8];
};

struct FaderMenuSecondaryBase_14126e568 {
    virtual ~FaderMenuSecondaryBase_14126e568();
};

class FaderMenu : public FaderMenuPrimaryBase_14126e568, public FaderMenuSecondaryBase_14126e568 {
public:
    // src: RTTI 0x14126e568
    virtual ~FaderMenu();
};


template <class T>
void InstantiateVtable_14126e568() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14126e568<FaderMenu>();
}   // namespace f4m_14126e568
