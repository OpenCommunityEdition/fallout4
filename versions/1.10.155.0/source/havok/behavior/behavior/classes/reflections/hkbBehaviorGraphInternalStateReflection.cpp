#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfd70
// finishLoadedObjecthkbBehaviorGraphInternalState   hkbbehaviorgraphinternalstatereflection.cpp:72
namespace f4m_141ddfd80 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e48df8;

void finishLoadedObjecthkbBehaviorGraphInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e48df8;
    }
}
}   // namespace f4m_141ddfd80

// @f4 0x141ddfd90
// cleanupLoadedObjecthkbBehaviorGraphInternalState   hkbbehaviorgraphinternalstatereflection.cpp:78
namespace f4m_141ddfda0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraphInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfda0

// @f4 0x141ddfda0
// getVtablehkbBehaviorGraphInternalState   hkbbehaviorgraphinternalstatereflection.cpp:82
namespace f4m_141ddfdb0 {
extern unsigned char DAT_142e48df8[];

void* getVtablehkbBehaviorGraphInternalState_f()
{
    return DAT_142e48df8;
}
}   // namespace f4m_141ddfdb0

// @f4 0x141ddfde0
// cleanupLoadedObjecthkbNodeInternalStateInfo   hkbbehaviorgraphinternalstatereflection.cpp:150
namespace f4m_141ddfdf0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbNodeInternalStateInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfdf0

// @f4 0x141ddfdf0
// getVtablehkbNodeInternalStateInfo   hkbbehaviorgraphinternalstatereflection.cpp:154
namespace f4m_141ddfe00 {
// src: PC_PDB_2019 0x141ddfe00

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbNodeInternalStateInfo
{
public:
    hkbNodeInternalStateInfo(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x10];
    hkStringPtr m_name;
    char m_rest[8];
};

const void* getVtablehkbNodeInternalStateInfo()
{
    hkbNodeInternalStateInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141ddfe00

// @f4 0x141ddfe20
// hkArrayUtil::destruct<hkRefPtr<hkbNodeInternalStateInfo> >   hkarrayutil.inl:66
namespace f4m_141ddfe30 {
// hkArrayUtil_destruct: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141ddfe30

// @f4 0x141ddff10
// hkArray<hkRefPtr<hkbNodeInternalStateInfo>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkbNodeInternalStateInfo>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ddff20 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbNodeInternalStateInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ddff20
template <>
hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141ddff20

// @f4 0x141de0140
// hkbBehaviorGraphInternalState::operator delete   hkbbehaviorgraphinternalstate.h:55
namespace f4m_141de0150 {
// src: PC_PDB_2019 0x141de0150

// The delete path hands the block back to the Havok heap allocator. The shared headers do not
// declare the allocator interface or the thread-local memory router, so only what this function
// reads is declared here.

// The block header of a reference-counted object: the reference count occupies the low half of
// the count word, the upper half records the allocation size (0xFFFF means the size from the
// delete expression applies).
struct hkObjectHeader
{
    void* m_vtable;                     // 0x00
    unsigned __int16 m_referenceCount;  // 0x08
    unsigned __int16 m_allocatedSize;   // 0x0a
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];  // 0x00: stack and temporary allocators of the thread
    hkMemoryAllocator* m_heap;       // 0x58: allocator the router frees to
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkbBehaviorGraphInternalState
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

void hkbBehaviorGraphInternalState::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkObjectHeader* header = static_cast<const hkObjectHeader*>(p);
    unsigned __int64 size = nbytes;
    if (header->m_allocatedSize != 0xffff)
        size = header->m_allocatedSize;
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace f4m_141de0150

// @f4 0x141de0190
// hkRefPtr<hkbNodeInternalStateInfo>::`scalar deleting destructor'
namespace f4m_141de01a0 {
// src: PC_PDB_2019 0x141de01a0

struct hkRefObj_141de01a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141de01a0 {
    hkRefObj_141de01a0* m_pntr;
};

hkRefPtr_141de01a0* target_141de01a0(hkRefPtr_141de01a0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141de01a0

// @f4 0x141de0200
// hkbBehaviorGraphInternalState::`scalar deleting destructor'
namespace f4m_141de0210 {
extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

void hkbBehaviorGraphInternalState_dtor(void* self);  // hkbBehaviorGraphInternalState::~hkbBehaviorGraphInternalState

// hkMemoryAllocator interface, only the free slot is used here.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned int size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

// hkbBehaviorGraphInternalState, hkReferencedObject base at offset 0 (size 40).
struct hkbBehaviorGraphInternalState
{
    void* vftable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

// hkbBehaviorGraphInternalState::`scalar deleting destructor'  // src: PC_PDB_2019 0x141de0210
hkbBehaviorGraphInternalState* hkbBehaviorGraphInternalState_scalar_deleting_destructor(hkbBehaviorGraphInternalState* self, int flags)
{
    hkbBehaviorGraphInternalState_dtor(self);
    if ((flags & 1) != 0)
    {
        unsigned short memSize = self->m_memSizeAndFlags;
        unsigned int size = 40;
        if (memSize != 0xFFFF)
            size = memSize;
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace f4m_141de0210

// @f4 0x141de0260
// hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141de0270 {
struct hkReferencedObject_141de0270 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141de0270 {
    const hkReferencedObject_141de0270* m_pntr;
    ~hkRefPtr_141de0270() {
        const hkReferencedObject_141de0270* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141de0270 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141de0270 {
    hkRefPtr_141de0270* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141de0270& alloc);
};

// src: PC_PDB_2019 0x141de0270
void hkArrayBase_141de0270::_clearAndDeallocate(hkMemoryAllocator_141de0270& alloc) {
    hkRefPtr_141de0270* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141de0270();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141de0270));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141de0270

// @f4 0x141de0330
// hkArrayBase<hkRefPtr<hkbNodeInternalStateInfo> >::clear   hkarray.inl:90
namespace f4m_141de0340 {
struct hkReferencedObject_141de0340 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141de0340 {
    const hkReferencedObject_141de0340* m_pntr;
    ~hkRefPtr_141de0340() {
        const hkReferencedObject_141de0340* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141de0340 {
    hkRefPtr_141de0340* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141de0340
void hkArrayBase_141de0340::clear() {
    hkRefPtr_141de0340* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141de0340();
    }
    m_size = 0;
}
}   // namespace f4m_141de0340

// @f4 0x141de03e0
// hkArray<hkRefPtr<hkbNodeInternalStateInfo>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141de03f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void clearAndDeallocate();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbNodeInternalStateInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x141de03f0
template <>
void hkArray<hkRefPtr<hkbNodeInternalStateInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141de03f0

// @f4 0x142af9be0
// `dynamic initializer for 'hkbBehaviorGraphInternalStateClass''   hkbbehaviorgraphinternalstatereflection.cpp:62
namespace f4m_142af9bf0 {
extern unsigned char hkbBehaviorGraphInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBehaviorGraphInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBehaviorGraphInternalStateClass()
{
    hkClass_ctor(hkbBehaviorGraphInternalStateClass_f, "hkbBehaviorGraphInternalState", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbBehaviorGraphInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142af9bf0

// @f4 0x142af9c50
// `dynamic initializer for 'hkbBehaviorGraphInternalStateTypeInfo''   hkbbehaviorgraphinternalstatereflection.cpp:104
namespace f4m_142af9c60 {
// Static initializer of the Havok type info for hkbBehaviorGraphInternalState: name, scoped name, the load/cleanup
// hooks, the class vtable and the object size.

struct hkTypeInfo
{
	const char* typeName;              // 00
	const char* scopedName;            // 08
	void (*finishLoadedObject)();      // 10
	void (*cleanupLoadedObject)();     // 18
	const void* vtable;                // 20
	uint64_t size;                     // 28
};

extern hkTypeInfo hkbBehaviorGraphInternalStateTypeInfo_f;

const void* getVtablehkbBehaviorGraphInternalState_f();  // returns the class vtable
void finishLoadedObjecthkbBehaviorGraphInternalState_f();         // finish loaded object
void cleanupLoadedObjecthkbBehaviorGraphInternalState_f();         // cleanup loaded object

void init_hkbBehaviorGraphInternalStateTypeInfo()
{
	const void* vtable = getVtablehkbBehaviorGraphInternalState_f();
	hkbBehaviorGraphInternalStateTypeInfo_f.typeName = "hkbBehaviorGraphInternalState";
	hkbBehaviorGraphInternalStateTypeInfo_f.scopedName = "!hkbBehaviorGraphInternalState";
	hkbBehaviorGraphInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbBehaviorGraphInternalState_f;
	hkbBehaviorGraphInternalStateTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbBehaviorGraphInternalState_f;
	hkbBehaviorGraphInternalStateTypeInfo_f.vtable = vtable;
	hkbBehaviorGraphInternalStateTypeInfo_f.size = 0x28;
}
}   // namespace f4m_142af9c60

// @f4 0x142af9cb0
// `dynamic initializer for 'hkbNodeInternalStateInfoClass''   hkbbehaviorgraphinternalstatereflection.cpp:134
namespace f4m_142af9cc0 {
extern unsigned char hkbNodeInternalStateInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbNodeInternalStateInfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbNodeInternalStateInfoClass()
{
    hkClass_ctor(hkbNodeInternalStateInfoClass_f, "hkbNodeInternalStateInfo", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbNodeInternalStateInfoClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142af9cc0

// @f4 0x142af9d20
// `dynamic initializer for 'hkbNodeInternalStateInfoTypeInfo''   hkbbehaviorgraphinternalstatereflection.cpp:176
namespace f4m_142af9d30 {
extern const char* hkbNodeInternalStateInfoTypeInfo_f;
extern const char* DAT_146565c38;
extern void* DAT_146565c40;
extern void* DAT_146565c48;
extern void* DAT_146565c50;
extern unsigned __int64 DAT_146565c58;
void* getVtablehkbNodeInternalStateInfo_f();
void finishLoadedObjecthkbNodeInternalStateInfo(void* apObject);
void cleanupLoadedObjecthkbNodeInternalStateInfo_f(void* apObject);

void init_hkbNodeInternalStateInfoTypeInfo()
{
	void* pType = getVtablehkbNodeInternalStateInfo_f();
	hkbNodeInternalStateInfoTypeInfo_f = "hkbNodeInternalStateInfo";
	DAT_146565c38 = "!hkbNodeInternalStateInfo";
	DAT_146565c40 = finishLoadedObjecthkbNodeInternalStateInfo;
	DAT_146565c48 = cleanupLoadedObjecthkbNodeInternalStateInfo_f;
	DAT_146565c50 = pType;
	DAT_146565c58 = 0x30;
}
}   // namespace f4m_142af9d30
