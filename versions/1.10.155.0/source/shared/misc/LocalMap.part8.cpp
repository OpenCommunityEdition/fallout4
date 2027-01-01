#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1401df910
// BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1401df920 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df920 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_op_arrow_2(Owner_1401df920* p) { return p->value; }
}   // namespace f4m_1401df920
