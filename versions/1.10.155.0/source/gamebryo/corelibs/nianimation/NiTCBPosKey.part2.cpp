#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141c53250
// NiTCBPosKey::CreateArray   nitcbposkey.cpp:71
namespace f4m_141c53260 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem_141c53260 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[18];

    Elem_141c53260() : value(0xbf800000U) {}
    ~Elem_141c53260() {}
};

// Allocates an array of 76-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c53260* AllocFloatElemArray_141c53260(uint32_t count)
{
    return new Elem_141c53260[count];
}
}   // namespace f4m_141c53260
