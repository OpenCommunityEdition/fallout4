#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd5d20
// bhkBipedOrientationController::bhkBipedOrientationController   bhkbipedorientationcontroller.cpp:16
namespace f4m_141dd5d30 {
extern "C" void* DAT_142e42ae8;
extern "C" void* DAT_142e45458;
extern "C" void* DAT_1465434b0;

struct bhkICharOrientationController_141dd5d30 {
    void* vtable;
    uint64_t unk08;
};

extern "C" bhkICharOrientationController_141dd5d30* bhkBipedOrientationController_ctor(bhkICharOrientationController_141dd5d30* self)
{
    self->vtable = &DAT_142e42ae8;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_1465434b0 = p - 8;
    } else {
        DAT_1465434b0 = nullptr;
    }
    self->vtable = &DAT_142e45458;
    return self;
}
}   // namespace f4m_141dd5d30

