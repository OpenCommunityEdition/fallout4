#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include <cstdint>


// 1.10.163: 0x140281f20
namespace f4m_140281f20 {
struct MovementHandlerAgentAnimationDrivenPrimaryBase_140281f20 {
    virtual ~MovementHandlerAgentAnimationDrivenPrimaryBase_140281f20();
    char pad[0x10];
};

struct MovementHandlerAgentAnimationDrivenSecondaryBase_140281f20 {
    virtual ~MovementHandlerAgentAnimationDrivenSecondaryBase_140281f20();
};

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgentAnimationDrivenPrimaryBase_140281f20, public MovementHandlerAgentAnimationDrivenSecondaryBase_140281f20 {
public:
    // src: RTTI 0x140281f20
    virtual ~MovementHandlerAgentAnimationDriven();
};


template <class T>
void InstantiateVtable_140281f20() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140281f20<MovementHandlerAgentAnimationDriven>();
}   // namespace f4m_140281f20
