#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x141b3d2f0
// ?gbeInit@@YAXPEAUGyroBiasEstimatePrm@@@Z
namespace f4m_141b3d300 {
// gbeInit_f: clears a 0x94-byte object and resets its leading count field.
// src: reasoned name (the symbol is unknown; the behaviour follows from the object layout)
struct NiZeroedObject {
    uint32_t count;
};

void gbeInit_f(NiZeroedObject* object) {
    if (object == nullptr) {
        return;
    }
    memset(object, 0, 0x94);
    object->count = 0;
}
}   // namespace f4m_141b3d300
