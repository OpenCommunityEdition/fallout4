#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>


// 1.10.163: 0x1426c33e0
namespace f4m_1426c33e0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c33e0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c33e0

// 1.10.163: 0x1426c33f0
namespace f4m_1426c33f0 {
void FUN_1426c33f0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426c33f0

// 1.10.163: 0x1426c3400
namespace f4m_1426c3400 {
struct Object_1426c3400
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426c3400(const Object_1426c3400* object)
{
    return object->value;
}
}   // namespace f4m_1426c3400
