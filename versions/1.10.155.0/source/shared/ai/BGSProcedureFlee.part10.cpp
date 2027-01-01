#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406d86a0
// NiPointer<BSPathingAvoidNodeArray>::Release   nismartpointer.h:82
namespace f4m_1406d86b0 {
void BSTArrayRefCounted_DecRefCount(void* object);

// Reasoned: hands the object on when there is one (the owner is not used).
struct FUN_1406d86b0_Owner
{
    void NiPointer_Release(void* object);
};

void FUN_1406d86b0_Owner::NiPointer_Release(void* object)
{
    if (object)
        BSTArrayRefCounted_DecRefCount(object);
}
}   // namespace f4m_1406d86b0
