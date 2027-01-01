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

// @f4 0x1406d85c0
// IMovementQueryPathFollowing::QClassType   imovementquerypathfollowing.h:50
namespace f4m_1406d85d0 {
// src: reasoned name

extern unsigned char IMovementQueryPathFollowing_TypeString[];

void* IMovementQueryPathFollowing_QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}
}   // namespace f4m_1406d85d0

// @f4 0x1406d8680
// BSTSmartPointerIntrusiveRefCount<PathingRequestFlee>::Release   bstsmartpointer.h:428
namespace f4m_1406d8690 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406d8690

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

// @f4 0x1406d8720
// PathingRequestFlee::SetMinFleeDistance   pathingrequestflee.h:63
namespace f4m_1406d8730 {
void PathingRequestFlee_SetMinFleeDistance(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}
}   // namespace f4m_1406d8730

// @f4 0x1406d8740
// BSPathingLocation::SetUnused   bspathinglocation.h:129
namespace f4m_1406d8750 {
// Sets bit 0x2 of a byte located at offset 0x2a in the object passed in rcx.
void BSPathingLocation_SetUnused(uint8_t* arg)
{
    arg[0x2a] |= 2;
}
}   // namespace f4m_1406d8750
