#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ece430
// hkbComputeRotationFromAxisAngleModifier::hkbComputeRotationFromAxisAngleModifier   hkbcomputerotationfromaxisanglemodifier.cpp:15
namespace f4m_141ece440 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0xf];
    __m128 m60;
    __m128 m70;
    int m80;
};

extern __m128 DAT_142c68f30;
extern __m128 DAT_143828650;
extern unsigned char DAT_142e9df28[];
void hkbNode_ctor(void*, int);

void* hkbComputeRotationFromAxisAngleModifier_ctor(Object* apArg1)
{
    hkbNode_ctor(apArg1, 0x45);
    apArg1->m50 = 1;
    __m128 axis = DAT_142c68f30;
    apArg1->m0 = DAT_142e9df28;
    apArg1->m60 = DAT_143828650;
    (&apArg1->m70)[0] = axis;
    (&apArg1->m80)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ece440

// @f4 0x141ece4e0
// hkbComputeRotationFromAxisAngleModifier::activate   hkbcomputerotationfromaxisanglemodifier.cpp:37
namespace f4m_141ece4f0 {
extern __m128 DAT_143828650;

struct Object_141ece4f0
{
    uint8_t unk00[0x60];   
    __m128 field60;        
};

void hkbComputeRotationFromAxisAngleModifier_activate(Object_141ece4f0* object)
{
    object->field60 = DAT_143828650;
}
}   // namespace f4m_141ece4f0

// @f4 0x141ece550
// hkbComputeRotationFromAxisAngleModifier::modify   hkbcomputerotationfromaxisanglemodifier.cpp:48
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ece560 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


struct AxisAngleModifier141ece560 {
    void modify_impl();
    char pad[0x60];
    hkQuaternionf m_rotationOut;
    hkVector4f m_axis;
    float m_angleDegrees;
};

// src: PC_PDB_2019 0x141ece560
void AxisAngleModifier141ece560::modify_impl()
{
    m_axis.normalize<3>();
    m_rotationOut.setAxisAngle(m_axis, m_angleDegrees * 0.017453292f);
}
}   // namespace f4m_141ece560
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ece5d0
// hkbComputeRotationFromAxisAngleModifier::hkbComputeRotationFromAxisAngleModifier   hkbcomputerotationfromaxisanglemodifier.cpp:29
namespace f4m_141ece5e0 {
struct hkFinishLoadedObjectFlag {
  int m_finishing;
};

struct hkbNode {
  void* __ptr64 __pvtbl;
};

struct hkbModifier : hkbNode {
  char pad_0x08[0x38];
  struct {
    char pad_0x00[3];
    uint8_t m_storage;
  } m_type;
};

struct __declspec(align(16)) hkbComputeRotationFromAxisAngleModifier : hkbModifier {
  char pad_0x48[0x50];
  hkbComputeRotationFromAxisAngleModifier(hkFinishLoadedObjectFlag flag);
};

extern void __fastcall hkbNode_ctor_3(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char DAT_142e9df28[];

__fastcall hkbComputeRotationFromAxisAngleModifier::hkbComputeRotationFromAxisAngleModifier(
    hkFinishLoadedObjectFlag flag)  // src: PC_PDB_2019 0x141ece5e0
{
  hkbNode_ctor_3(this, flag);
  __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(DAT_142e9df28));
  if (flag.m_finishing != 0) {
    m_type.m_storage = 69;
  }
}
}   // namespace f4m_141ece5e0

// @f4 0x141ece690
// hkbComputeRotationFromAxisAngleModifier::`scalar deleting destructor'
namespace f4m_141ece6a0 {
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

hkObj* target_141ece6a0(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ece6a0
