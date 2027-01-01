#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>


// 1.10.163: 0x142685870
namespace f4m_142685870 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142685870(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142685870
