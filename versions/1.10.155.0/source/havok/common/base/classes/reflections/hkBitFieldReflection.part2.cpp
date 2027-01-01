#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6580
// finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:117
namespace f4m_141de6590 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocato() {
}
}   // namespace f4m_141de6590

// @f4 0x141de6590
// cleanupLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:123
namespace f4m_141de65a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de65a0)

struct hkMemoryAllocator_141de65a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de65a0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de65a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de65a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de65a0<Elem_141de65a0>;
}   // namespace f4m_141de65a0

// @f4 0x141de6600
// finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:172
namespace f4m_141de6610 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAl() {
}
}   // namespace f4m_141de6610

// @f4 0x141de6610
// cleanupLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator   hkbitfieldreflection.cpp:178
namespace f4m_141de6620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6620)

struct hkMemoryAllocator_141de6620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141de6620 {
    uint32_t f;
};

template <typename T>
struct hkArray_141de6620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141de6620*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141de6620<Elem_141de6620>;
}   // namespace f4m_141de6620

// @f4 0x141de6ae0
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::`scalar deleting destructor'
namespace f4m_141de6af0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de6af0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6af0

// @f4 0x141de6b60
// hkBitFieldBase<hkOffsetBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::`scalar deleting destructor'
namespace f4m_141de6b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141de6b70(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141de6b70
