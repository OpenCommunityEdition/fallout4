#include "f4_common.h"
#include <stdint.h>


// 1.10.163: 0x14262d170
namespace f4m_14262d170 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262d170(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262d170
