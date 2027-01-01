#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>


// 1.10.163: 0x142660d80
namespace f4m_142660d80 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142660d80(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142660d80
