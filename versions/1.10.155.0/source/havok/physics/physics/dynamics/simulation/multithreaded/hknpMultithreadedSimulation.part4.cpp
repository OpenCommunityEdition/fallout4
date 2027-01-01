#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <emmintrin.h>
#include <cstddef>

// @f4 0x14177c3f0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>::~hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c400 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177c400)

struct hkMemoryAllocator_14177c400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c400 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177c400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177c400() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c400*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c400<Elem_14177c400>;
}   // namespace f4m_14177c400

// @f4 0x14177c450
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>::~hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14177c460 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c460)

struct hkMemoryAllocator_14177c460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177c460 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c460<Elem_14177c460>;
}   // namespace f4m_14177c460

// @f4 0x14177c8c0
// hkRefPtr<hknpNarrowPhaseTask>::~hkRefPtr<hknpNarrowPhaseTask>   hkrefptr.inl:61
namespace f4m_14177c8d0 {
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

struct hkRefPtr_14177c8d0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c8d0();
};

hkRefPtr_14177c8d0::~hkRefPtr_14177c8d0() {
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
}   // namespace f4m_14177c8d0

// @f4 0x14177d460
// hkRefPtr<hknpNarrowPhaseTask>::operator=   hkrefptr.inl:109
namespace f4m_14177d470 {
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

class Obj_14177d470 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x14177d470
template <>
void hkRefPtr<Obj_14177d470>::operator=(Obj_14177d470* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_14177d470

// @f4 0x14177d880
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d890 {
// src: PC_PDB_2019 0x14177d890

struct hkMemoryAllocator_14177d890 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_14177d890 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_14177d890(hkArrayBase_14177d890* self, hkMemoryAllocator_14177d890* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_14177d890

// @f4 0x14177d8d0
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14177d8e0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_3(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14177d8e0

// @f4 0x14177ddb0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177ddc0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177ddc0)

struct hkMemoryAllocator_14177ddc0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177ddc0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177ddc0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177ddc0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177ddc0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177ddc0<Elem_14177ddc0>;
}   // namespace f4m_14177ddc0

// @f4 0x14177de10
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14177de20 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177de20)

struct hkMemoryAllocator_14177de20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14177de20 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177de20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177de20*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177de20<Elem_14177de20>;
}   // namespace f4m_14177de20

// @f4 0x14177e1e0
// hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14177e1f0 {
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
    void setAndDontIncrementRefCount(T* e);
    T* m_pntr;
};

class hknpNarrowPhaseTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177e1f0
template <>
void hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount(hknpNarrowPhaseTask* e) {
    if (m_pntr && m_pntr != e)
        m_pntr->removeReference();
    m_pntr = e;
}
}   // namespace f4m_14177e1f0
