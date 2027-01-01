#include "f4_common.h"


// 1.10.163: 0x1426c48d0
namespace f4m_1426c48d0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c48d0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c48d0
