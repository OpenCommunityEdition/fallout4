#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <memory>
#include "MemoryManager.h"
#include <new>

// @f4 0x14126e470
// BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14126e480 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14126e480 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14126e480 {
    RefCounted14126e480* object;

    SmartPointer14126e480* BSTSmartPointer_op_assign(const SmartPointer14126e480& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14126e480* SmartPointer14126e480::BSTSmartPointer_op_assign(const SmartPointer14126e480& other)
{
    RefCounted14126e480* newObject = other.object;
    RefCounted14126e480* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14126e480

// @f4 0x14126e4b0
// BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14126e4c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_14126e4c0
