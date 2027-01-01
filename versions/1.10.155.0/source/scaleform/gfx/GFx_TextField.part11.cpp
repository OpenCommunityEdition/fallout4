#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x142292a10
// Scaleform::ConstructorMov<Scaleform::Render::Text::StyledText::HTMLImageTagInfo>::DestructArray   sf_allocator.h:365
namespace f4m_142292a20 {
// src: PDB 1.10.155

extern "C" void Scaleform_RefCountNTSImpl_Release(void* p);

struct MemHeap_142292a20 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};
extern "C" MemHeap_142292a20* Scaleform_Memory_pGlobalHeap;

struct StrData_142292a20 {
    size_t Size;
    volatile long RefCount;
};

struct String_142292a20 {
    size_t HeapTypeBits;
    ~String_142292a20() {
        StrData_142292a20* d = reinterpret_cast<StrData_142292a20*>(HeapTypeBits & ~static_cast<size_t>(3));
        if (_InterlockedDecrement(&d->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(d);
        }
    }
};

struct ImagePtr_142292a20 {
    void* pRef;
    ~ImagePtr_142292a20() {
        if (pRef) Scaleform_RefCountNTSImpl_Release(pRef);
    }
};

struct Elem_142292a20 {
    ImagePtr_142292a20 img;
    String_142292a20 s08;
    uint64_t f10;
    String_142292a20 s18;
    uint64_t f20[4];
};

struct CtorMov_142292a20 {
    static void DestructArray_142292a20(Elem_142292a20* p, size_t count);
};

void CtorMov_142292a20::DestructArray_142292a20(Elem_142292a20* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~Elem_142292a20();
    }
}
}   // namespace f4m_142292a20
