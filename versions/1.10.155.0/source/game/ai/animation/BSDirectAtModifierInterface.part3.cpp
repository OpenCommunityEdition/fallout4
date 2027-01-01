#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140f9abc0
// BSDirectAtModifierInterface::BSDirectAtModifierInterface   bsdirectatmodifierinterface.cpp:41
namespace f4m_140f9abd0 {
extern "C" void BSIDirectAtModifierSingleton_ctor(void* self);
extern "C" void* DAT_142d51998;
extern "C" void* DAT_145ad6900;

struct BSDirectAtModifierInterface_140f9abd0 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSDirectAtModifierInterface_140f9abd0* BSDirectAtModifierInterface_ctor(BSDirectAtModifierInterface_140f9abd0* self)
{
    BSIDirectAtModifierSingleton_ctor(self);
    void* p = &self->unk08;
    if (p != nullptr) {
        DAT_145ad6900 = static_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145ad6900 = nullptr;
    }
    self->vtable = &DAT_142d51998;
    return self;
}
}   // namespace f4m_140f9abd0
