#include "f4_common.h"
#include <vector>
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"


// 1.10.163: 0x142686890
namespace f4m_142686890 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142686890(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142686890
