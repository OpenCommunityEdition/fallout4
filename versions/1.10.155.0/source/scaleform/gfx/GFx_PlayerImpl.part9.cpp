#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include <stddef.h>
#include <cstdarg>
#include <math.h>

// @f4 0x1420f9fd0
// Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase>::operator=   sf_refcount.h:455
namespace f4m_1420f9fe0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign_4(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign_4(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1420f9fe0

// @f4 0x1420fb360
// Scaleform::RefCountBase<Scaleform::GFx::Movie,327>::`scalar deleting destructor'
namespace f4m_1420fb370 {
extern "C" void Scaleform_RefCountImplCore_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Scaleform_RefCountBase_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::Scaleform_RefCountBase_scalar_deleting_destructor(unsigned int flag)
{
    Scaleform_RefCountImplCore_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_1420fb370
