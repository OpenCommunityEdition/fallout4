#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x1416d17a0
// hkArrayBase<hkBlockStreamBase::Range const *>::operator[]   hkarray.inl:20
namespace f4m_1416d17b0 {
struct PointerArray_1416d17b0 {
    void** data;
};

void** hkArrayBase_op_at(const PointerArray_1416d17b0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1416d17b0

// @f4 0x1416d17b0
// hkArrayBase<hknpCsContactJacRange const *>::operator[]   hkarray.inl:20
namespace f4m_1416d17c0 {
struct PointerArray_1416d17c0 {
    void** data;
};

void** hkArrayBase_op_at_2(const PointerArray_1416d17c0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1416d17c0
