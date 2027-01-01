#include "f4_common.h"


// 1.10.163: 0x1424591e0
namespace f4m_1424591e0 {
struct Obj_1424591e0
{
    char pad00[0x130];
    void* field130;     // 0x130
};

void* FUN_1424591e0(Obj_1424591e0* self)
{
    if (!self)
        return 0;
    return self->field130;
}
}   // namespace f4m_1424591e0

// 1.10.163: 0x1424591f0
namespace f4m_1424591f0 {
struct FUN_1424591f0_Object
{
    uint8_t unk000[0x130];
    void*   value; // 0x130
};

// Reasoned: sets the value at 0x130 when there is an object.
void FUN_1424591f0(FUN_1424591f0_Object* object, void* value)
{
    if (object)
        object->value = value;
}
}   // namespace f4m_1424591f0
