#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12b60
// finishLoadedObjecthkaFootstepAnalysisInfo   hkafootstepanalysisinforeflection.cpp:81
namespace f4m_141e12b70 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaFootstepAnalysisInfo_ctor(void* apThis);

void finishLoadedObjecthkaFootstepAnalysisInfo_f(void* apThis)
{
	if (apThis)
		hkaFootstepAnalysisInfo_ctor(apThis);
}
}   // namespace f4m_141e12b70

// @f4 0x141e12b80
// cleanupLoadedObjecthkaFootstepAnalysisInfo   hkafootstepanalysisinforeflection.cpp:87
namespace f4m_141e12b90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12b90

// @f4 0x141e12b90
// getVtablehkaFootstepAnalysisInfo   hkafootstepanalysisinforeflection.cpp:91
namespace f4m_141e12ba0 {
// src: PC_PDB_2019 0x141e12ba0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkaFootstepAnalysisInfo
{
public:
    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0xc8];
};

const void* getVtablehkaFootstepAnalysisInfo()
{
    hkaFootstepAnalysisInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace f4m_141e12ba0

// @f4 0x141e12bc0
// finishLoadedObjecthkaFootstepAnalysisInfoContainer   hkafootstepanalysisinforeflection.cpp:149
namespace f4m_141e12bd0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98830;

void finishLoadedObjecthkaFootstepAnalysisInfoContainer_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98830;
    }
}
}   // namespace f4m_141e12bd0

// @f4 0x141e12be0
// cleanupLoadedObjecthkaFootstepAnalysisInfoContainer   hkafootstepanalysisinforeflection.cpp:155
namespace f4m_141e12bf0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12bf0

// @f4 0x141e12bf0
// getVtablehkaFootstepAnalysisInfoContainer   hkafootstepanalysisinforeflection.cpp:159
namespace f4m_141e12c00 {
extern unsigned char DAT_142e98830[];

void* getVtablehkaFootstepAnalysisInfoContainer_f()
{
    return DAT_142e98830;
}
}   // namespace f4m_141e12c00

// @f4 0x141e12c00
// hkArrayUtil::destruct<hkRefPtr<hkaFootstepAnalysisInfo> >   hkarrayutil.inl:66
namespace f4m_141e12c10 {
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
}   // namespace f4m_141e12c10

// @f4 0x141e12cb0
// hkArray<hkRefPtr<hkaFootstepAnalysisInfo>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkaFootstepAnalysisInfo>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141e12cc0 {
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

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141e12cc0
template <>
hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141e12cc0

// @f4 0x141e12d90
// hkRefPtr<hkaFootstepAnalysisInfo>::~hkRefPtr<hkaFootstepAnalysisInfo>   hkrefptr.inl:61
namespace f4m_141e12da0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141e12da0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141e12da0();
};

hkRefPtr_141e12da0::~hkRefPtr_141e12da0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141e12da0

// @f4 0x141e12e20
// hkaFootstepAnalysisInfoContainer::operator delete   hkafootstepanalysisinfo.h:76
namespace f4m_141e12e30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaFootstepAnalysisInfoContainer_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e12e30

// @f4 0x141e12e70
// hkRefPtr<hkaFootstepAnalysisInfo>::`scalar deleting destructor'
namespace f4m_141e12e80 {
// src: PC_PDB_2019 0x141e12e80

struct hkRefObj_141e12e80 {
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

struct hkRefPtr_141e12e80 {
    hkRefObj_141e12e80* m_pntr;
};

hkRefPtr_141e12e80* target_141e12e80(hkRefPtr_141e12e80* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141e12e80

// @f4 0x141e12ee0
// hkaFootstepAnalysisInfoContainer::`scalar deleting destructor'
namespace f4m_141e12ef0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkaFootstepAnalysisInfoContainer_dtor(hkReferencedObject* self);

void* hkaFootstepAnalysisInfoContainer_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkaFootstepAnalysisInfoContainer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141e12ef0

// @f4 0x141e12f40
// hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141e12f50 {
struct hkReferencedObject_141e12f50 {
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

struct hkRefPtr_141e12f50 {
    const hkReferencedObject_141e12f50* m_pntr;
    ~hkRefPtr_141e12f50() {
        const hkReferencedObject_141e12f50* p = m_pntr;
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

struct hkMemoryAllocator_141e12f50 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141e12f50 {
    hkRefPtr_141e12f50* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141e12f50& alloc);
};

// src: PC_PDB_2019 0x141e12f50
void hkArrayBase_141e12f50::_clearAndDeallocate(hkMemoryAllocator_141e12f50& alloc) {
    hkRefPtr_141e12f50* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141e12f50();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141e12f50));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141e12f50

// @f4 0x141e13010
// hkArrayBase<hkRefPtr<hkaFootstepAnalysisInfo> >::clear   hkarray.inl:90
namespace f4m_141e13020 {
struct hkReferencedObject_141e13020 {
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

struct hkRefPtr_141e13020 {
    const hkReferencedObject_141e13020* m_pntr;
    ~hkRefPtr_141e13020() {
        const hkReferencedObject_141e13020* p = m_pntr;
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

struct hkArrayBase_141e13020 {
    hkRefPtr_141e13020* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141e13020
void hkArrayBase_141e13020::clear() {
    hkRefPtr_141e13020* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141e13020();
    }
    m_size = 0;
}
}   // namespace f4m_141e13020

// @f4 0x141e130c0
// hkArray<hkRefPtr<hkaFootstepAnalysisInfo>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141e130d0 {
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
class hkaFootstepAnalysisInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x141e130d0
template <>
void hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141e130d0

// @f4 0x142b13f70
// `dynamic initializer for 'hkaFootstepAnalysisInfoClass''   hkafootstepanalysisinforeflection.cpp:71
namespace f4m_142b13f80 {
extern unsigned char hkaFootstepAnalysisInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaFootstepAnalysisInfoClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoClass_f, "hkaFootstepAnalysisInfo", hkReferencedObjectClass_f, 208, 0, 0, 0, 0, hkaFootstepAnalysisInfoClass_Members, 14, 0, 0, 0, 1);
}
}   // namespace f4m_142b13f80

// @f4 0x142b13fe0
// `dynamic initializer for 'hkaFootstepAnalysisInfoContainerClass''   hkafootstepanalysisinforeflection.cpp:139
namespace f4m_142b13ff0 {
extern unsigned char hkaFootstepAnalysisInfoContainerClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaFootstepAnalysisInfoContainerClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoContainerClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoContainerClass_f, "hkaFootstepAnalysisInfoContainer", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkaFootstepAnalysisInfoContainerClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b13ff0

// @f4 0x142b14050
// `dynamic initializer for 'hkaFootstepAnalysisInfoContainerTypeInfo''   hkafootstepanalysisinforeflection.cpp:181
namespace f4m_142b14060 {
extern const char* hkaFootstepAnalysisInfoContainerTypeInfo_f;
extern const char* DAT_146576e58;
extern void* DAT_146576e60;
extern void* DAT_146576e68;
extern void* DAT_146576e70;
extern unsigned __int64 DAT_146576e78;
void* getVtablehkaFootstepAnalysisInfoContainer_f();
void finishLoadedObjecthkaFootstepAnalysisInfoContainer_f(void* apObject);
void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer_f(void* apObject);

void init_hkaFootstepAnalysisInfoContainerTypeInfo()
{
	void* pType = getVtablehkaFootstepAnalysisInfoContainer_f();
	hkaFootstepAnalysisInfoContainerTypeInfo_f = "hkaFootstepAnalysisInfoContainer";
	DAT_146576e58 = "!hkaFootstepAnalysisInfoContainer";
	DAT_146576e60 = finishLoadedObjecthkaFootstepAnalysisInfoContainer_f;
	DAT_146576e68 = cleanupLoadedObjecthkaFootstepAnalysisInfoContainer_f;
	DAT_146576e70 = pType;
	DAT_146576e78 = 0x20;
}
}   // namespace f4m_142b14060

// @f4 0x142b140b0
// `dynamic initializer for 'hkaFootstepAnalysisInfoTypeInfo''   hkafootstepanalysisinforeflection.cpp:113
namespace f4m_142b140c0 {
extern const void* hkaFootstepAnalysisInfoTypeInfo_f;
extern const void* DAT_146576dd8;
extern void (*DAT_146576de0)();
extern void (*DAT_146576de8)();
extern void* DAT_146576df0;
extern unsigned __int64 DAT_146576df8;
extern char DAT_142e98850[];
extern char DAT_142e98868[];
void* getVtablehkaFootstepAnalysisInfo_f();
void finishLoadedObjecthkaFootstepAnalysisInfo_f();
void cleanupLoadedObjecthkaFootstepAnalysisInfo_f();

void init_hkaFootstepAnalysisInfoTypeInfo()
{
	void* pResult = getVtablehkaFootstepAnalysisInfo_f();
	hkaFootstepAnalysisInfoTypeInfo_f = DAT_142e98850;
	DAT_146576dd8 = DAT_142e98868;
	DAT_146576de0 = finishLoadedObjecthkaFootstepAnalysisInfo_f;
	DAT_146576de8 = cleanupLoadedObjecthkaFootstepAnalysisInfo_f;
	DAT_146576df0 = pResult;
	DAT_146576df8 = 0xd0;
}
}   // namespace f4m_142b140c0
