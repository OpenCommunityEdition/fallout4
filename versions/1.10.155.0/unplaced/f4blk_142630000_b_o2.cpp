#include "f4_common.h"
#include <new>
#include <vector>
#include <algorithm>


// 1.10.163: 0x14263bf20
namespace f4m_14263bf20 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14263bf20(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14263bf20
