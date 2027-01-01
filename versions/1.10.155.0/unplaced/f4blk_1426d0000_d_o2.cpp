#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"


// 1.10.163: 0x1426ddc30
namespace f4m_1426ddc30 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426ddc30(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426ddc30
