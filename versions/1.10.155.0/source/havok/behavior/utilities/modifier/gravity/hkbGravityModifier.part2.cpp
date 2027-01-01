#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f50b30
// hkbGravityModifier::hkbGravityModifier   hkbgravitymodifier.cpp:20
namespace f4m_141f50b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    int m90; // +0x90
};


extern __m128 DAT_143828470;
extern unsigned char DAT_142ea3198[];
void hkbNode_ctor(void*, int);

void* hkbGravityModifier_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x67);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea3198;
    apArg1->m60 = DAT_143828470;
    (&apArg1->m70)[0] = 0x411ccccd;
    apArg1->m80 = DAT_143828470;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141f50b40

// @f4 0x141f50cb0
// hkbGravityModifier::hkbGravityModifier   hkbgravitymodifier.cpp:25
namespace f4m_141f50cc0 {
// src: PC_PDB_2019 141f50cc0 hkbGravityModifier::hkbGravityModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbGravityModifier : public hkbModifier {
public:
  virtual ~hkbGravityModifier();
  hkbGravityModifier(hkFinishLoadedObjectFlag f);
};
hkbGravityModifier::hkbGravityModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x67;
}
}   // namespace f4m_141f50cc0

// @f4 0x141f50d40
// hkbGravityModifier::`scalar deleting destructor'
namespace f4m_141f50d50 {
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

hkObj* target_141f50d50(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f50d50
