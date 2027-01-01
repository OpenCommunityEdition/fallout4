#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d01d60
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_141d01d70 {
struct Object_141d01d70
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTSmartPointer_op_arrow(const Object_141d01d70* object)
{
    return object->value;
}
}   // namespace f4m_141d01d70

// @f4 0x141d01d80
// BSTArrayIterator<BSCombinedTriShape::WorldData>::operator*   bstarray.inl:1707
namespace f4m_141d01d90 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d90

// @f4 0x141d01da0
// BSTArrayIterator<BSCombinedTriShape::WorldData>::operator++   bstarray.inl:1729
namespace f4m_141d01db0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayIterator_op_increment(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01db0
