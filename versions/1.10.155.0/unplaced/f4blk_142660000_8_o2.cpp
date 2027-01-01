#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"


// 1.10.163: 0x142668430
namespace f4m_142668430 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142668430(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142668430
