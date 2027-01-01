#include "f4_common.h"


// @f4 0x1405581c0
// ScriptVariable::Compare   tesscriptvariable.cpp:41
namespace f4m_1405581d0 {
// The sub-object comparator.  src: traced callee
extern "C" bool BSStringT_op_differs(void* a1, void* a2);

// The compared object.  src: reasoned name
struct CompareObject {
    uint32_t m_uField0;        // +0x00
    float m_fField4;           // +0x04
    uint8_t m_ucField8;        // +0x08
    uint8_t m_pad009[7];
    uint8_t m_subField10[0x10]; // +0x10
};

// Reports whether the objects differ.  src: reasoned name
bool ScriptVariable_Compare(CompareObject* self, CompareObject* other)
{
    if (!other)
        return true;

    if (self->m_ucField8 != other->m_ucField8)
        return true;
    if (self->m_uField0 != other->m_uField0)
        return true;
    if (self->m_fField4 != other->m_fField4)
        return true;

    return BSStringT_op_differs(self->m_subField10, other->m_subField10) != 0;
}
}   // namespace f4m_1405581d0
