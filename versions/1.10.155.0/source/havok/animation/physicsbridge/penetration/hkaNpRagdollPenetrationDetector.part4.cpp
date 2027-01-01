#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <emmintrin.h>

// @f4 0x141e19df0
// hkaNpRagdollPenetrationDetector::Setup::Setup   hkanpragdollpenetrationdetector.cpp:37
namespace f4m_141e19e00 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* hkaNpRagdollPenetrationDetector_Setup_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_141e19e00

// @f4 0x141e19e10
// hkaNpRagdollPenetrationDetector::BonePenetration::BonePenetration   hkanpragdollpenetrationdetector.cpp:44
namespace f4m_141e19e20 {
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* hkaNpRagdollPenetrationDetector_BonePenetration_ctor(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}
}   // namespace f4m_141e19e20

// @f4 0x141e19e30
// hkaNpRagdollPenetrationDetector::BonePenetration::~BonePenetration   hkanpragdollpenetrationdetector.cpp:61
namespace f4m_141e19e40 {
// Does nothing (an empty override or callback).
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor()
{
}
}   // namespace f4m_141e19e40

// @f4 0x141e1a1f0
// hkaNpRagdollPenetrationDetector::resetBoneStates   hkanpragdollpenetrationdetector.cpp:50
namespace f4m_141e1a200 {
struct IntArrayOwner_141e1a200
{
    char unk00[0x28];
    int* items;          
    int count;           
    uint32_t unk34;      
    uint8_t flag;        
};

void hkaNpRagdollPenetrationDetector_resetBoneStates(IntArrayOwner_141e1a200* owner)
{
    int index = 0;
    if (owner->count > 0) {
        do {
            owner->items[index] = 1;
            ++index;
        } while (index < owner->count);
    }
    owner->flag = 0;
}
}   // namespace f4m_141e1a200

// @f4 0x141e1a420
// hkaNpRagdollPenetrationDetector::`scalar deleting destructor'
namespace f4m_141e1a430 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocator_141e1a430
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141e1a430
{
    char pad00[0x58];
    hkMemoryAllocator_141e1a430* heap;   // 0x58
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141e1a430*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    virtual ~hkaNpRagdollPenetrationDetector() throw() {}
    void* hkaNpRagdollPenetrationDetector_scalar_deleting_destructor(uint32_t flags);

    char m_setup[0x10];             // 0x10
    int m_numBones;                 // 0x20
    hkArray<int> m_boneStates;      // 0x28
    bool m_ragdollIsOut;            // 0x38
};

// src: PC_PDB_2019 0x141e1a430
void* hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector_scalar_deleting_destructor(uint32_t flags)
{
    this->hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector();
    if (flags & 1)
        operator delete(this, sizeof(hkaNpRagdollPenetrationDetector));
    return this;
}
}   // namespace f4m_141e1a430
