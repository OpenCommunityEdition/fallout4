#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x142651040
namespace f4m_142651040 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142651040(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142651040
