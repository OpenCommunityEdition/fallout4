#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141f762d0
// BSTweenerModifier::BSTweenerModifier   bstweenermodifier.cpp:34
namespace f4m_141f762e0 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m59;
    unsigned char m58;
    unsigned char m5a;
    uint8_t pad5b[0x1];
    volatile int m5c;
    __m128 m60;
    __m128 m70;
    int m80;
    uint8_t pad84[0xc];
    __m128 m90;
    __m128 ma0;
    __m128 mb0;
    unsigned int mc0;
    Object& operator=(const Object& rhs_) { m0 = (&rhs_.m0)[0]; m50 = rhs_.m50; m58 = rhs_.m58; m59 = (&rhs_.m59)[0]; m5a = rhs_.m5a; m5c = rhs_.m5c; m60 = rhs_.m60; m70 = rhs_.m70; m80 = rhs_.m80; m90 = rhs_.m90; ma0 = rhs_.ma0; mb0 = rhs_.mb0; mc0 = rhs_.mc0; memcpy(pad8, rhs_.pad8, sizeof(pad8)); memcpy(pad51, rhs_.pad51, sizeof(pad51)); memcpy(pad5b, rhs_.pad5b, sizeof(pad5b)); memcpy(pad84, rhs_.pad84, sizeof(pad84)); return *this; }
};

extern "C" unsigned char DAT_142ea6cf8[];
extern "C" __m128 DAT_142de1f50;
void hkbNode_ctor(void*, int);

void* BSTweenerModifier_ctor(Object* apArg1)
{
    
    
    hkbNode_ctor(apArg1, 0x7c);
    apArg1->m50 = 1;
    int zeroInt;
    {
      __m128 rotation;
      rotation = DAT_142de1f50;
      apArg1->m0 = DAT_142ea6cf8;
    
      {
        __m128 zero = _mm_setzero_ps();
        apArg1->m59 = 1;
        apArg1->m58 = 1;
        __m128 rw_a = zero; apArg1->m5a = 0;
    
        zeroInt = 0;
        (&apArg1->m5c)[0] = zeroInt;
        apArg1->m60 = rw_a;
        apArg1->m70 = rotation;
        (&apArg1->m80)[0] = zeroInt;
        (&apArg1->m90)[0] = rw_a;
        (&apArg1->ma0)[0] = rw_a;
        apArg1->mb0 = rw_a;
      }
    }
    (&apArg1->mc0)[0] = zeroInt;
    return apArg1;
}
}   // namespace f4m_141f762e0

// @f4 0x141f76350
// BSTweenerModifier::BSTweenerModifier   bstweenermodifier.cpp:41
namespace f4m_141f76360 {
// src: PC_PDB_2019 0x141f76360

struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkbNode { void* __ptr64 __pvtbl; };
struct hkbModifier : hkbNode {
    char pad_0x08[0x38];
    struct { char pad[3]; uint8_t m_storage; } m_type;
};
struct __declspec(align(16)) BSTweenerModifier : hkbModifier {
    char pad_0x48[0x50];
    BSTweenerModifier(hkFinishLoadedObjectFlag flag);
};
extern void __fastcall hkbNode_ctor_2(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char DAT_142ea6cf8[];

__fastcall BSTweenerModifier::BSTweenerModifier(hkFinishLoadedObjectFlag flag) {
    hkbNode_ctor_2(this, flag);
    __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(DAT_142ea6cf8));
    if (flag.m_finishing != 0) m_type.m_storage = 0x7c;
}
}   // namespace f4m_141f76360

// @f4 0x141f763f0
// BSTweenerModifier::activate   bstweenermodifier.cpp:75
namespace f4m_141f76400 {
struct FUN_141f76400_Inner {
    uint8_t unk00[0x14];
    int16_t offset;
};

struct FUN_141f76400_Mid {
    FUN_141f76400_Inner* inner;
};

struct FUN_141f76400_Outer {
    uint8_t unk00[0x30];
    FUN_141f76400_Mid* mid;
};

struct FUN_141f76400_Src {
    FUN_141f76400_Outer* outer;
};

extern "C" void BSTweenerModifier_activate(void* self, FUN_141f76400_Src* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141f76400_Outer* outer = src->outer;
    FUN_141f76400_Mid* mid = outer->mid;
    FUN_141f76400_Inner* inner = mid->inner;
    int16_t off = inner->offset;
    uint8_t* base = reinterpret_cast<uint8_t*>(inner) + off;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(base));
    _mm_store_ps(reinterpret_cast<float*>(p + 0x90), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(base + 0x10));
    std::atomic_signal_fence(std::memory_order_seq_cst);
    _mm_store_ps(reinterpret_cast<float*>(p + 0xA0), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(base + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(p + 0xB0), v2);
    *reinterpret_cast<uint32_t*>(p + 0xC0) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x80) = 0;
}
}   // namespace f4m_141f76400

// @f4 0x141f76820
// BSTweenerModifier::`scalar deleting destructor'
namespace f4m_141f76830 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSTweenerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTweenerModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 208 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f76830
