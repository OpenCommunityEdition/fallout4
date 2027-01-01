#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141723ec0
// hkbFootIkDriver::~hkbFootIkDriver   hkbfootikdriver.cpp:76
namespace f4m_141723ed0 {
// src: PC_PDB_2019 0x141723ed0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    uint32_t m_memAndRef;
    uint32_t m_pad0C;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem48 {
    uint8_t unk00[0x20];
    hkBaseObject* m_unk20;
    uint8_t unk28[0x08];
};

struct Elem16 {
    uint8_t b[16];
};

class hkbFootIkDriver : public hkReferencedObject {
public:
    virtual ~hkbFootIkDriver();
    hkPodArray<Elem48> m_unk10;           // +0x10
    uint8_t unk20[0x20];                  // +0x20
    hkPodArray<Elem16> m_unk40;           // +0x40
    hkPodArray<uint32_t> m_unk50;         // +0x50
};

hkbFootIkDriver::~hkbFootIkDriver() {
    for (int32_t i = 0; i < m_unk10.m_size; ++i) {
        delete m_unk10.m_data[i].m_unk20;
    }
}
}   // namespace f4m_141723ed0

