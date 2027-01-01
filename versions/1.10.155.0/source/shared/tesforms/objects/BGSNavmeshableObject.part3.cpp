#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>

// @f4 0x1402f7870
// BGSNavmeshableObject::GetAsNavmeshableObject   bgsnavmeshableobject.cpp:22
namespace f4m_1402f7880 {
struct Component1402f7880 {
    void* unk00;
};

struct Form1402f7880 {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0xad];
    Component1402f7880 componentC8;
    uint8_t unk0D0[0x50];
    Component1402f7880 component120;
};

// The component for form types 0x1B, 0x24 and 0x2A, nothing for the others.
Component1402f7880* BGSNavmeshableObject_GetAsNavmeshableObject(Form1402f7880* form)
{
    int type = form->formType;
    switch (type) {
    case 0x1B:
    case 0x2A:
        return &form->component120;
    case 0x24:
        return &form->componentC8;
    default:
        return nullptr;
    }
}
}   // namespace f4m_1402f7880
