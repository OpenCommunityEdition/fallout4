#include "f4_common.h"
#include <stdint.h>


// 1.10.163: 0x14265e4d0
namespace f4m_14265e4d0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14265e4d0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14265e4d0
