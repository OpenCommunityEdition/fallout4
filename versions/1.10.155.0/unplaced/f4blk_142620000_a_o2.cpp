#include "f4_common.h"
#include <atomic>
#include <memory>
#include <new>


// 1.10.163: 0x14262a150
namespace f4m_14262a150 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262a150(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262a150
