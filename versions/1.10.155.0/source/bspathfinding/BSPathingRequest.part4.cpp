#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include <float.h>
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonImplicit.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <xlocale>

// @f4 0x1424c3450
// BSTSmartPointer<BSPathingLockData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1424c3460 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1424c3460 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1424c3460 {
    RefCounted1424c3460* object;

    SmartPointer1424c3460* BSTSmartPointer_op_assign(const SmartPointer1424c3460& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1424c3460* SmartPointer1424c3460::BSTSmartPointer_op_assign(const SmartPointer1424c3460& other)
{
    RefCounted1424c3460* newObject = other.object;
    RefCounted1424c3460* oldObject = object;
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
}   // namespace f4m_1424c3460
