#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x14198db80
// hkbCharacterData::getNumBoneAttachments   hkbcharacterdata.cpp:44
namespace f4m_14198db90 {
struct Inner_14198db90
{
    uint8_t unk00[0x28];
    int value;                       
};

struct Outer_14198db90
{
    uint8_t unk00[0xb0];
    Inner_14198db90* inner;          
    uint8_t unk_b8[0x10];
    int limit;                       
};

int hkbCharacterData_getNumBoneAttachments(Outer_14198db90* outer)
{
    Inner_14198db90* inner = outer->inner;
    if (inner != 0)
    {
        int result = outer->limit;
        if (inner->value < result)
            result = inner->value;
        return result;
    }
    return 0;
}
}   // namespace f4m_14198db90

// @f4 0x14198dbb0
// hkbCharacterData::hkbCharacterData   hkbcharacterdata.cpp:68
namespace f4m_14198dbc0 {
struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkStringPtr { const char* m_stringAndFlag; };
void hkStringPtr_ctor(hkStringPtr* self, hkFinishLoadedObjectFlag flag);

// src: PC_PDB_2019 0x14198dbc0 hkbCharacterData::hkbCharacterData
class hkbCharacterData {
public:
  virtual ~hkbCharacterData();
  char pad0[0x18];
  hkStringPtr m_name;               // 0x20
  char pad1[0xe4 - 0x28];
  uint16_t m_memSizeAndFlags;       // 0xe4
  hkbCharacterData(hkFinishLoadedObjectFlag flag);
};
hkbCharacterData::hkbCharacterData(hkFinishLoadedObjectFlag flag)
{
  hkStringPtr_ctor(&m_name, flag);
  if (flag.m_finishing) m_memSizeAndFlags = 2;
}
}   // namespace f4m_14198dbc0

// @f4 0x14198e3e0
// hkbCharacterData::`scalar deleting destructor'
namespace f4m_14198e3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbCharacterData_dtor(void* self);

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

hkObj* target_14198e3f0(hkObj* self, uint32_t flags) {
    hkbCharacterData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14198e3f0
