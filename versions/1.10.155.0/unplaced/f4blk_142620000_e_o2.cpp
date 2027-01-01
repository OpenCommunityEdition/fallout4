#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>


// 1.10.163: 0x14262ebc0
namespace f4m_14262ebc0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262ebc0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262ebc0
