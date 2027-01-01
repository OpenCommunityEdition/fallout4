#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef17f0
// hkbMoveCharacterModifier::hkbMoveCharacterModifier   hkbmovecharactermodifier.cpp:29
namespace f4m_141ef1800 {
// src: PC_PDB_2019 0x141ef1800
// hkbMoveCharacterModifier's load-finish constructor: it calls the hkbNode
// base constructor, installs the vtable, then marks the object during
// deserialization by writing 0x54 into a flag byte when the load is finishing.

struct hkFinishLoadedObjectFlag { int m_finishing; };

void hkbNode_ctor(void* self, hkFinishLoadedObjectFlag flag);
extern unsigned char DAT_142ea0358[8];

struct hkbMoveCharacterModifier {
    void* vtablePtr;
    long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    struct FlagBytes { unsigned char b0, b1, b2, b3, b4, b5, b6, b7; } m_flags40;
    hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag);
};

hkbMoveCharacterModifier::hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag) {
    hkbNode_ctor(this, flag);
    this->vtablePtr = DAT_142ea0358;
    if (flag.m_finishing != 0)
        m_flags40.b3 = 0x54;
}
}   // namespace f4m_141ef1800

// @f4 0x141ef18b0
// hkbMoveCharacterModifier::`scalar deleting destructor'
namespace f4m_141ef18c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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

hkObj* target_141ef18c0(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef18c0
