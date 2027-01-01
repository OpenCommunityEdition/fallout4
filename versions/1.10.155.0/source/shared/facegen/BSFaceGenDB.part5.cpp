#include "f4_common.h"
#include <vector>
#include <string.h>
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x140670330
// CSArray<FR2Vect3TC<float> >::~CSArray<FR2Vect3TC<float> >
namespace f4m_140670340 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_dtor_3(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140670340
