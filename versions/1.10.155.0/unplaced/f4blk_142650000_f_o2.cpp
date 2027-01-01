#include "f4_common.h"
#include <memory>
#include <new>


// 1.10.163: 0x14265ff40
namespace f4m_14265ff40 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14265ff40(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14265ff40
