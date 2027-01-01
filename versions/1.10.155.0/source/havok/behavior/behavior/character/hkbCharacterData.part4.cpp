#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x14198df30
// hkArray<hkMatrix4f,hkContainerHeapAllocator>::~hkArray<hkMatrix4f,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14198df40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14198df40)

struct hkMemoryAllocator_14198df40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14198df40 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14198df40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14198df40*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14198df40<Elem_14198df40>;
}   // namespace f4m_14198df40

// @f4 0x14198e010
// hkRefPtr<hkbCharacterStringData>::~hkRefPtr<hkbCharacterStringData>   hkrefptr.inl:61
namespace f4m_14198e020 {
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

struct hkRefPtr_14198e020 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14198e020();
};

hkRefPtr_14198e020::~hkRefPtr_14198e020() {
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
}   // namespace f4m_14198e020

// @f4 0x14198e070
// hkRefPtr<hkbHandIkDriverInfo>::~hkRefPtr<hkbHandIkDriverInfo>   hkrefptr.inl:61
namespace f4m_14198e080 {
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

struct hkRefPtr_14198e080 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14198e080();
};

hkRefPtr_14198e080::~hkRefPtr_14198e080() {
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
}   // namespace f4m_14198e080

// @f4 0x14198e0d0
// hkRefPtr<hkbMirroredSkeletonInfo>::~hkRefPtr<hkbMirroredSkeletonInfo>   hkrefptr.inl:61
namespace f4m_14198e0e0 {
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

struct hkRefPtr_14198e0e0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14198e0e0();
};

hkRefPtr_14198e0e0::~hkRefPtr_14198e0e0() {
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
}   // namespace f4m_14198e0e0

// @f4 0x14198e130
// hkRefPtr<hkbVariableValueSet>::~hkRefPtr<hkbVariableValueSet>   hkrefptr.inl:61
namespace f4m_14198e140 {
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

struct hkRefPtr_14198e140 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14198e140();
};

hkRefPtr_14198e140::~hkRefPtr_14198e140() {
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
}   // namespace f4m_14198e140

// @f4 0x14198e210
// hkbCharacterData::operator delete   hkbcharacterdata.h:41
namespace f4m_14198e220 {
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

void hkbCharacterData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14198e220

// @f4 0x14198e280
// hkRefPtr<hkbCharacterStringData>::operator=   hkrefptr.inl:109
namespace f4m_14198e290 {
// src: PC_PDB_2019 0x14198e290

class hkbCharacterStringData {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void DeleteThis();

    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class CharacterStringDataPtr {
public:
    hkbCharacterStringData* m_pntr;
};

void hkRefPtr_op_assign(CharacterStringDataPtr* self, hkbCharacterStringData* e) {
    if (e && e->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(e) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(refCount),
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
    }
    hkbCharacterStringData* old = self->m_pntr;
    if (old && old->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(old) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(refCount),
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
        if (static_cast<unsigned short>(newValue) == 0)
            old->DeleteThis();
    }
    self->m_pntr = e;
}
}   // namespace f4m_14198e290

// @f4 0x14198e310
// hkRefPtr<hkbMirroredSkeletonInfo>::operator=   hkrefptr.inl:109
namespace f4m_14198e320 {
class hkReferencedObject {
public:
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

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_14198e320 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14198e320
template <>
void hkRefPtr<Obj_14198e320>::operator=(Obj_14198e320* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14198e320

// @f4 0x14198e440
// hkArrayBase<hkMatrix4f>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14198e450 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14198e450)

struct hkMemoryAllocator_14198e450 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14198e450 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_14198e450 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14198e450& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14198e450<Elem_14198e450>;
}   // namespace f4m_14198e450

// @f4 0x14198e510
// hkArray<hkMatrix4f,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14198e520 {
// src: PC_PDB_2019 0x140060630 (twin 0x14198e520)

struct hkMemoryAllocator_14198e520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14198e520 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14198e520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14198e520*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14198e520<Elem_14198e520>;
}   // namespace f4m_14198e520
