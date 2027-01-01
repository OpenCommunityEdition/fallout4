#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140c895d0
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::ForEach<TelekinesisEffect::RemoveSpringFunctor>   bstarray.h:688
namespace f4m_140c895e0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TelekinesisEffect_RemoveSpringFunctor_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = TelekinesisEffect_RemoveSpringFunctor_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c895e0

// @f4 0x142a99280
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a99290 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a99290

// @f4 0x142a992a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a992b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a992b0
