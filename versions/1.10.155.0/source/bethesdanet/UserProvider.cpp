#include "f4_common.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <memory>
#include <new>

// @f4 0x14264bdf0
// ??$?0VInternalUser@bnet@@@?$shared_ptr@VInternalUser@bnet@@@std@@QEAA@AEBV?$weak_ptr@VInternalUser@bnet@@@1@_N@Z
namespace f4m_14264be00 {
extern "C" {
    void std_Ptr_base_Reset(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* std_shared_ptr_ctor(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    std_Ptr_base_Reset(self);

    return self;
}
}   // namespace f4m_14264be00

// @f4 0x14264be10
// ??$?0VInternalUser@bnet@@@?$weak_ptr@VInternalUser@bnet@@@std@@QEAA@AEBV?$shared_ptr@VInternalUser@bnet@@@1@PEAPEAX@Z
namespace f4m_14264be20 {
struct RefCounted_14264be20 {
    void* vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

struct Pair_14264be20 {
    void* ptr;
    RefCounted_14264be20* ref;
};

extern "C" Pair_14264be20* std_weak_ptr_ctor(Pair_14264be20* self, Pair_14264be20* src)
{
    self->ptr = nullptr;
    self->ref = nullptr;
    RefCounted_14264be20* ref = src->ref;
    void* ptr = src->ptr;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted_14264be20* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(RefCounted_14264be20*)>(vt[1])(old);
        }
    }
    self->ptr = ptr;
    self->ref = ref;
    return self;
}
}   // namespace f4m_14264be20

// @f4 0x14264be70
// ??$_Reset@VInternalUser@bnet@@@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXAEBV01@_N@Z
namespace f4m_14264be80 {
struct Obj_1425ef420;

struct RefBase_1425ef420
{
    void* vtable;
    volatile long uses;         // 0x08
};

struct PtrBase_1425ef420
{
    void std_Ptr_base_Reset(const PtrBase_1425ef420& other, bool doThrow);
    void std_Ptr_base_Reset0(Obj_1425ef420* ptr, RefBase_1425ef420* rep);

    Obj_1425ef420* ptr;
    RefBase_1425ef420* rep;
};

void PtrBase_1425ef420::std_Ptr_base_Reset(const PtrBase_1425ef420& other, bool doThrow)
{
    Obj_1425ef420* otherPtr = other.ptr;
    RefBase_1425ef420* otherRep = other.rep;
    if (otherRep)
    {
        long count = otherRep->uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&otherRep->uses, count + 1, count) == count)
            {
                std_Ptr_base_Reset0(otherPtr, otherRep);
                return;
            }
            count = otherRep->uses;
        }
    }
    if (doThrow)
        throw std::bad_weak_ptr();
}
}   // namespace f4m_14264be80

// @f4 0x14264bef0
// ??$_Resetw@VInternalUser@bnet@@@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXAEBV01@@Z
namespace f4m_14264bf00 {
// A reference-counted object: vtable first, count at 0x0c, release in the second virtual slot.  src: reasoned name
class RefObject {
public:
    virtual void unknown00();  // 0x00
    virtual void Release();    // 0x08
    char pad08[4];
    volatile long refCount;  // 0x0c
};

// A holder of a plain pointer and a reference-counted pointer.  src: reasoned name
struct RefHolder {
    void* field00;       // 0x00
    RefObject* field08;  // 0x08
};

// Copies both fields, keeping the reference count balanced.  src: reasoned name
void RefHolder_Assign(RefHolder* self, const RefHolder* other)
{
    RefObject* object = other->field08;
    void* value = other->field00;

    if (object != NULL)
        _InterlockedIncrement(&object->refCount);

    RefObject* old = self->field08;
    if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
        old->Release();

    self->field00 = value;
    self->field08 = object;
}
}   // namespace f4m_14264bf00

// @f4 0x14264bf40
// ??0UserLock@bnet@@QEAA@AEBV?$weak_ptr@VInternalUser@bnet@@@std@@@Z
namespace f4m_14264bf50 {
void std_weak_ptr_lock(void*, void*);

void* bnet_UserLock_ctor(void* object, void* object2)
{
    std_weak_ptr_lock(object2, object);
    return object;
}
}   // namespace f4m_14264bf50

// @f4 0x14264bf60
// ??0UserProvider@bnet@@QEAA@AEBVInternalUser@1@@Z
namespace f4m_14264bf70 {
struct Object;
struct Localm18;
class Type2_8;
struct Result0;
struct Type4_8;
class Type5_8;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
};

struct Localm18
{
	char pad00[0x8];
	Type5_8* p8;
};

class Type2_8
{

public:
	virtual void V0();
	virtual void V1();
	char pad08[0x4];
	volatile long uc;
};

struct Result0
{
	unsigned __int64 u0;
	Type4_8* p8;
};

struct Type4_8
{
	char pad00[0xc];
	volatile long uc;
};

class Type5_8
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
	volatile long uc;
};

Result0* std_enable_shared_from_this_shared_from_this(unsigned __int64, void*);

Object* bnet_UserProvider_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	Result0* r0 = std_enable_shared_from_this_shared_from_this(auiArg1, &kLocalm18);
	apThis->u0 = 0;
	apThis->p8 = 0;
	Type4_8* v0 = (Type4_8*)r0->p8;
	unsigned __int64 v1 = r0->u0;
	if (v0)
	{
	_InterlockedIncrement(&v0->uc);
	}
	Type2_8* v2 = (Type2_8*)apThis->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->uc))
	{
	v2->V1();
	}
	}
	apThis->p8 = (Type2_8*)v0;
	Type5_8* v3 = (Type5_8*)kLocalm18.p8;
	apThis->u0 = v1;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0();
	if (!_InterlockedDecrement(&v3->uc))
	{
	v3->V1();
	}
	}
	}
	return apThis;
}
}   // namespace f4m_14264bf70

// @f4 0x14264c000
// ??0UserProvider@bnet@@QEAA@AEBVUser@1@@Z
namespace f4m_14264c010 {
void bnet_GetWeakUser(void* apThis);

void* bnet_UserProvider_ctor_2(void* apThis)
{
	bnet_GetWeakUser(apThis);
	return apThis;
}
}   // namespace f4m_14264c010

// @f4 0x14264c030
// ?GetUser@UserProvider@bnet@@QEBA?AVUserLock@2@XZ
namespace f4m_14264c040 {
void std_weak_ptr_lock(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 bnet_UserProvider_GetUser(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_weak_ptr_lock(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}
}   // namespace f4m_14264c040

// @f4 0x14264c050
// ?GetWeakUser@bnet@@YA?AV?$weak_ptr@VInternalUser@bnet@@@std@@AEAVUser@1@@Z
namespace f4m_14264c060 {
std::weak_ptr<int> bnet_GetWeakUser(const std::weak_ptr<int>& other)
{
    return other;
}
}   // namespace f4m_14264c060

// @f4 0x14264c0b0
// ?_Reset0@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXPEAVInternalUser@bnet@@PEAV_Ref_count_base@2@@Z
namespace f4m_14264c0c0 {
struct RefCounted_1425f6c50 {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder_1425f6c50 {
    void* ptr;
    RefCounted_1425f6c50* ref;
};

extern "C" void std_Ptr_base_Reset0(Holder_1425f6c50* self, void* a, RefCounted_1425f6c50* b)
{
    RefCounted_1425f6c50* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace f4m_14264c0c0

// @f4 0x14264c130
// ?_Reset@?$_Ptr_base@VInternalUser@bnet@@@std@@QEAAXPEAVInternalUser@bnet@@PEAV_Ref_count_base@2@_N@Z
namespace f4m_14264c140 {
struct RefCountBlock_14264c140
{
    void* unk00;                     
    long useCount;                   
};

struct ExceptionStorage_14264c140
{
    void* vtable;                    
    uint64_t unk08;                  
    uint64_t unk10;                  
};

extern "C" {
    extern void (*DAT_142c17b08)(void*);
    extern void* DAT_14304ca80[];
    extern uint8_t DAT_1436c5070[];
}

__declspec(noreturn) void CxxThrowException(void* object, const void* throwInfo);
void std_Ptr_base_Reset0(void* sharedPtr, void* objectPtr, RefCountBlock_14264c140* block);

void std_Ptr_base_Reset_2(void* sharedPtr, void* objectPtr, RefCountBlock_14264c140* block, bool throwOnExpired)
{
    if (block != 0) {
        long count = block->useCount;
        while (count != 0) {
            if (_InterlockedCompareExchange(&block->useCount, count + 1, count) == count)
                return std_Ptr_base_Reset0(sharedPtr, objectPtr, block);
            count = block->useCount;
        }
    }
    if (throwOnExpired) {
        ExceptionStorage_14264c140 exceptionStorage;
        DAT_142c17b08(&exceptionStorage);
        void* vtable = DAT_14304ca80;
        const void* throwInfo = DAT_1436c5070;
        exceptionStorage.vtable = vtable;
        CxxThrowException(&exceptionStorage, throwInfo);
    }
}
}   // namespace f4m_14264c140

// @f4 0x14264c1b0
// ?lock@?$weak_ptr@VInternalUser@bnet@@@std@@QEBA?AV?$shared_ptr@VInternalUser@bnet@@@2@XZ
namespace f4m_14264c1c0 {
// The reference block a smart pointer points at.  src: reasoned name
struct RefBlock {
    uint8_t m_pad00[8];
    volatile long m_count;  // +0x08
};

// The intrusive smart pointer being copied into.  src: reasoned name
struct SmartPointer {
    void* m_object;    // +0x00
    RefBlock* m_ref;   // +0x08
};

// Releases the destination's previous reference and stores the new pair.
// src: reasoned name
extern "C" void std_Ptr_base_Reset0(SmartPointer* dest, void* object, RefBlock* ref);

// Copy-constructs a smart pointer into the caller's storage, keeping a
// reference only when the source still owns one.  src: reasoned name
SmartPointer* CopyPointer(const SmartPointer* source, SmartPointer* dest)
{
    dest->m_object = 0;
    dest->m_ref = 0;

    RefBlock* ref = source->m_ref;
    void* object = source->m_object;

    if (ref == 0)
        return dest;

    long count = ref->m_count;
    if (count == 0)
        return dest;

    do {
        if (_InterlockedCompareExchange(&ref->m_count, count + 1, count) == count) {
            std_Ptr_base_Reset0(dest, object, ref);
            return dest;
        }
        count = ref->m_count;
    } while (count != 0);

    return dest;
}
}   // namespace f4m_14264c1c0

// @f4 0x14264c210
// ?shared_from_this@?$enable_shared_from_this@VInternalUser@bnet@@@std@@QEAA?AV?$shared_ptr@VInternalUser@bnet@@@2@XZ
namespace f4m_14264c220 {
struct ControlBlock_14264c220
{
    uint64_t vtable;
    long uses;

    bool IncrefNz()
    {
        long count = uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&uses, count + 1, count) == count)
                return true;
            count = uses;
        }
        return false;
    }

    void DecRef();
};

struct PtrBase_14264c220;

void std_Ptr_base_Reset0(PtrBase_14264c220* self, void* ptr, ControlBlock_14264c220* rep);

struct PtrBase_14264c220
{
    void* ptr;
    ControlBlock_14264c220* rep;

    PtrBase_14264c220()
        : ptr(0)
        , rep(0)
    {
    }

    bool Reset(void* otherPtr, ControlBlock_14264c220* otherRep, bool shouldThrow)
    {
        if (otherRep && otherRep->IncrefNz())
        {
            std_Ptr_base_Reset0(this, otherPtr, otherRep);
            return true;
        }
        if (shouldThrow)
            throw std::bad_weak_ptr();
        return false;
    }
};

struct WeakPtr_14264c220 : public PtrBase_14264c220
{
};

struct SharedPtr_14264c220 : public PtrBase_14264c220
{
    explicit SharedPtr_14264c220(const WeakPtr_14264c220& other, bool shouldThrow = true)
    {
        Reset(other.ptr, other.rep, shouldThrow);
    }

    ~SharedPtr_14264c220()
    {
        if (rep)
            rep->DecRef();
    }
};

struct EnableSharedHolder_14264c220
{
    WeakPtr_14264c220 wptr;

    SharedPtr_14264c220 std_enable_shared_from_this_shared_from_this();
};

SharedPtr_14264c220 EnableSharedHolder_14264c220::std_enable_shared_from_this_shared_from_this()
{
    return SharedPtr_14264c220(wptr);
}
}   // namespace f4m_14264c220
