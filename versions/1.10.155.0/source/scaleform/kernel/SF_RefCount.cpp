#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210eac0
// Scaleform::RefCountImplCore::~RefCountImplCore   sf_refcount.cpp:33
namespace f4m_14210ead0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d274a0[];
}

void Scaleform_RefCountImplCore_dtor(void* self)
{
    *(void**)self = DAT_142d274a0;
}
}   // namespace f4m_14210ead0

// @f4 0x14210ead0
// Scaleform::RefCountNTSImplCore::~RefCountNTSImplCore   sf_refcount.cpp:52
namespace f4m_14210eae0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eaf320[];
}

void Scaleform_RefCountNTSImplCore_dtor(void* self)
{
    *(void**)self = DAT_142eaf320;
}
}   // namespace f4m_14210eae0

// @f4 0x14210eae0
// Scaleform::RefCountWeakSupportImpl::~RefCountWeakSupportImpl   sf_refcount.cpp:107
namespace f4m_14210eaf0 {
extern uint8_t* DAT_142eaf320;
extern uint8_t DAT_142eb4bc8;
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountWeakSupportImpl_dtor(uint8_t *self)
{
    int *v1;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142eb4bc8);
    if (*(int64_t *)(self + 0x10) != 0) {
        *(uint64_t *)(*(int64_t *)(self + 0x10) + 8) = 0;
        v1 = *(int **)(self + 0x10);
        *v1 = *v1 + -1;
        if (*v1 == 0) {
            (*(void (**)(int64_t *, int *))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,v1);
            *(uint8_t ***)self = &DAT_142eaf320;
            return;
        }
    }
    *(uint8_t ***)self = &DAT_142eaf320;
    return;
}
}   // namespace f4m_14210eaf0

// @f4 0x14210eb40
// Scaleform::NewOverrideBase<2>::operator new   sf_memory.h:238
namespace f4m_14210eb50 {
namespace Scaleform {

class SysAllocPaged;
// Where an object lives; operator new uses it to pick the owner's heap.  class key unknown (no RTTI)
struct MemAddressStub;

// The statistics tag of one allocation.  src: modding community (CommonLibF4)
struct AllocInfo {
    AllocInfo(uint32_t statId) : StatId(statId) {}

    uint32_t StatId;
};

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, uint64_t newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* owner, uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

// Gives a class operator new that allocates from the heap of the object it is placed in, under statistic Stat.
// src: modding community (Buffout 4 PDB)
template <int Stat>
class NewOverrideBase {
public:
    static void* operator new(size_t size, MemAddressStub* owner);
    static void operator delete(void*, MemAddressStub*) {}
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from.  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

// Allocates size bytes from the owner's heap, counted under statistic 2.  src: modding community (Buffout 4 PDB)
template <>
void* NewOverrideBase<2>::operator new(size_t size, MemAddressStub* owner)
{
    AllocInfo info(2);
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, size, &info);
}

}
}   // namespace f4m_14210eb50

// @f4 0x14210eb70
// Scaleform::RefCountWeakSupportImpl::`scalar deleting destructor'
namespace f4m_14210eb80 {
struct WeakPtrProxy {
    int refCount;
    void* weakProxyVTable;
};

struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

extern void* DAT_142eb4bc8;
extern void* DAT_142eaf320;
extern HeapInterface* Scaleform_Memory_pGlobalHeap;

extern "C" void op_delete(void* block);

namespace Scaleform {

class RefCountNTSImpl {
public:
    void** vtable;
    char pad08[8];
};

class RefCountWeakSupportImpl : public RefCountNTSImpl {
public:
    WeakPtrProxy* pWeakProxy;

    void* Scaleform_RefCountWeakSupportImpl_scalar_deleting_destructor(unsigned int flags);
};

// src: PC_PDB_2019 0x14210eb80
void* RefCountWeakSupportImpl::Scaleform_RefCountWeakSupportImpl_scalar_deleting_destructor(unsigned int flags)
{
    vtable = &DAT_142eb4bc8;
    WeakPtrProxy* proxy = pWeakProxy;
    if (proxy) {
        proxy->weakProxyVTable = nullptr;
        proxy = pWeakProxy;
        if (--proxy->refCount == 0) {
            Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, proxy);
        }
    }
    vtable = &DAT_142eaf320;
    if (flags & 1) {
        op_delete(this);
    }
    return this;
}

}
}   // namespace f4m_14210eb80

// @f4 0x14210ebe0
// Scaleform::RefCountImpl::AddRef   sf_refcount.cpp:74
namespace f4m_14210ebf0 {
// Reasoned: adds a reference; returns the previous count.
struct FUN_14210ebf0_RefCounted
{
    uint32_t Scaleform_RefCountImpl_AddRef();

    uint64_t      unk00;
    volatile long refCount; // 0x08
};

uint32_t FUN_14210ebf0_RefCounted::Scaleform_RefCountImpl_AddRef()
{
    return _InterlockedExchangeAdd(&refCount, 1);
}
}   // namespace f4m_14210ebf0

// @f4 0x14210ebf0
// Scaleform::RefCountVImpl::AddRef   sf_refcount.cpp:86
namespace f4m_14210ec00 {
struct RefCounted_14210ec00 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

int Scaleform_RefCountVImpl_AddRef(RefCounted_14210ec00* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}
}   // namespace f4m_14210ec00

// @f4 0x14210ec00
// Scaleform::RefCountWeakSupportImpl::CreateWeakProxy   sf_refcount.cpp:117
namespace f4m_14210ec10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class RefCountWeakSupportImpl;

class WeakPtrProxy
{
public:
    uint32_t refCount;
    uint8_t unknown004[0x4];
    const RefCountWeakSupportImpl* owner;
};

class GlobalHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual WeakPtrProxy* unknown070(const RefCountWeakSupportImpl* owner, uint32_t size, uint32_t* type);
};

class RefCountWeakSupportImpl
{
public:
    uint8_t unknown000[0x10];
    mutable WeakPtrProxy* weakProxy;
    WeakPtrProxy* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy() const;
};

}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

WeakPtrProxy* RefCountWeakSupportImpl::Scaleform_RefCountWeakSupportImpl_CreateWeakProxy() const
{
    if (!weakProxy)
    {
        uint32_t type = 2;
        WeakPtrProxy* proxy = Scaleform_Memory_pGlobalHeap->unknown070(this, 0x10, &type);
        if (proxy)
        {
            proxy->refCount = 1;
            proxy->owner = this;
        }
        if (!(weakProxy = proxy))
            return proxy;
    }
    ++weakProxy->refCount;
    return weakProxy;
}

}
}   // namespace f4m_14210ec10

// @f4 0x14210ec80
// Scaleform::RefCountImpl::Release   sf_refcount.cpp:78
namespace f4m_14210ec90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    long refCount;
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Scaleform_RefCountImpl_Release();
};
}

void Scaleform::RefCountImpl::Scaleform_RefCountImpl_Release()
{
    if (_InterlockedDecrement(&refCount) == 0)
        delete this;
}
}   // namespace f4m_14210ec90

// @f4 0x14210eca0
// Scaleform::RefCountNTSImpl::Release   sf_refcount.cpp:98
namespace f4m_14210ecb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();
    mutable uint32_t refCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImpl();
    void Scaleform_RefCountNTSImpl_Release() const;
};

}

void Scaleform::RefCountNTSImpl::Scaleform_RefCountNTSImpl_Release() const
{
    if (--refCount == 0)
        delete this;
}
}   // namespace f4m_14210ecb0

// @f4 0x14210ecc0
// Scaleform::RefCountVImpl::Release   sf_refcount.cpp:90
namespace f4m_14210ecd0 {
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    volatile long RefCount;
    long reserved;

    virtual void Release();
};

// src: PC_PDB_2019 0x14210ecd0
void RefCountVImpl::Release()
{
    if (_InterlockedDecrement(&RefCount) == 0)
        delete this;
}

} // namespace Scaleform
}   // namespace f4m_14210ecd0
