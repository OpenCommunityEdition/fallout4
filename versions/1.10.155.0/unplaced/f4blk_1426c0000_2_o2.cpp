#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"


// 1.10.163: 0x1426c23a0
namespace f4m_1426c23a0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c23a0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c23a0
