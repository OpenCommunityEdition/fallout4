#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>


// 1.10.163: 0x14264ce60
namespace f4m_14264ce60 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14264ce60(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14264ce60
