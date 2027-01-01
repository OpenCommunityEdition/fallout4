#include "f4_common.h"


// 1.10.163: 0x1420a19c8
namespace f4m_1420a19c8 {
struct ThunkPrimaryBase_1420a19c8 {
    virtual ~ThunkPrimaryBase_1420a19c8();
    virtual void FUN_1420a19c0();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420a19c8 {
    virtual void FUN_1420a19c0();
};

class ThunkOwner_1420a19c8 : public ThunkPrimaryBase_1420a19c8, public ThunkSecondaryBase_1420a19c8 {
public:
    // src: REASONED 0x1420a19c8
    virtual void FUN_1420a19c0();
};

template <class T>
void InstantiateVtable_1420a19c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a19c8<ThunkOwner_1420a19c8>();
}   // namespace f4m_1420a19c8
