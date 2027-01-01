#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac2ca0
// hkMemoryMeshBody::`scalar deleting destructor'
namespace f4m_141ac2cb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshBody_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ac2cb0(hkObj* self, uint32_t flags) {
    hkMemoryMeshBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ac2cb0

// @f4 0x141ac2f80
// hkIndexedTransformSet::getIndexMappings   hkindexedtransformset.h:126
namespace f4m_141ac2f90 {
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hkIndexedTransformSet_getIndexMappings(Word50Holder* object)
{
    return &object->unk50;
}
}   // namespace f4m_141ac2f90

// @f4 0x141ac3020
// hkMemoryMeshBody::getName   hkmemorymeshbody.h:75
namespace f4m_141ac3030 {
struct UnkObject_141ac3030 {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t hkMemoryMeshBody_getName(UnkObject_141ac3030* obj)
{
    return obj->unk70 & ~1ull;
}
}   // namespace f4m_141ac3030

// @f4 0x141ac3060
// hkMemoryMeshBody::getNumIndexedTransforms   hkmemorymeshbody.h:54
namespace f4m_141ac3070 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkIndexedTransformSet
{
    uint8_t unknown000[0x18];
    uint32_t count;
};

struct hkMemoryMeshBody
{
    uint8_t unknown000[0x50];
    hkIndexedTransformSet* transformSet;
};

int hkMemoryMeshBody_getNumIndexedTransforms(hkMemoryMeshBody* const object)
{
    hkIndexedTransformSet* transformSet = object->transformSet;
    if (transformSet != nullptr)
    {
        return transformSet->count;
    }
    return 0;
}
}   // namespace f4m_141ac3070
