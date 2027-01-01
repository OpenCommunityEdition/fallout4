#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f6aae0
// hkMath::acos   hkssemathfuncs.inl:2156
namespace f4m_141f6aaf0 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 hkMath_hkSse_signMask;   // 0x80000000 in every lane (sign mask)
extern const __m128 hkMath_hkSse_piOver2;   // pi/2 in every lane
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f in every lane
extern const __m128 linearLimit_f;   // linearLimit: below it hkMath_acos(x) == pi/2 - x
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0
}

namespace hkMath {
__m128 hkMath_acos(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(hkMath_hkSse_signMask, v);              // |r|
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linear = _mm_cmplt_ps(x, linearLimit_f);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &coeff4_f);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(hkMath_hkSse_piOver2, asin);                    // hkMath_acos = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_141f6aaf0

// @f4 0x141f6ac60
// BSLimbIKModifier::BSLimbIKModifier   bslimbikmodifier.cpp:54
namespace f4m_141f6ac70 {
// The modifier's virtual table.  src: reasoned name
extern "C" char DAT_142ea54d8[];

// Initialises the base modifier.  src: reasoned name
extern "C" void hkbNode_ctor(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x3b];
    unsigned char m_b43;     // 0x43
    char pad044[0x34];
    void* m_p78;             // 0x78
};

// Initialises the limb IK modifier.
// src: reasoned name
Self* BSLimbIKModifier_ctor(Self* self, IntRef a2)
{
    hkbNode_ctor(self, a2.m_value);
    self->m_pVtbl = DAT_142ea54d8;
    self->m_p78 = NULL;
    if (a2.m_value != 0)
        self->m_b43 = 0x73;
    return self;
}
}   // namespace f4m_141f6ac70

// @f4 0x141f6c010
// BSLimbIKModifier::`scalar deleting destructor'
namespace f4m_141f6c020 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbIKModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbIKModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6c020

// @f4 0x141f6c070
// BSILimbIKModifierSingleton::CastRay   bsilimbikmodifiersingleton.h:45
namespace f4m_141f6c080 {
// src: PDB 1.10.155
struct hkBool
{
    char m_bool;
};

// src: PDB 1.10.155
struct hkVector4f
{
    float x, y, z, w;
};

// src: PDB 1.10.155
struct BSLimbIKModifierCastInfo;

// src: PDB 1.10.155
struct BSILimbIKModifierSingleton
{
    virtual void dtr();
    virtual float GetConversionScaleImpl();
    virtual hkBool* ConstructPickCacheImpl(hkBool*, BSLimbIKModifierCastInfo**, const void*, const hkVector4f*, const hkVector4f*);
    virtual hkBool* CastRayImpl(hkBool*, BSLimbIKModifierCastInfo*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
};

extern BSILimbIKModifierSingleton* BSILimbIKModifierSingleton_pInstanceS;

// BSILimbIKModifierSingleton::CastRay  // src: PDB 1.10.155
hkBool* BSILimbIKModifierSingleton_CastRay(hkBool* result, BSLimbIKModifierCastInfo* apCastInfo,
                      const hkVector4f* arFromWS, const hkVector4f* arToWS,
                      float* arHitFractionOut, hkVector4f* arNormalWSOut)
{
    result->m_bool = 0;
    if (BSILimbIKModifierSingleton_pInstanceS != nullptr)
    {
        hkBool v8;
        result->m_bool = BSILimbIKModifierSingleton_pInstanceS->CastRayImpl(&v8, apCastInfo, arFromWS,
                            arToWS, arHitFractionOut, arNormalWSOut)->m_bool;
    }
    return result;
}
}   // namespace f4m_141f6c080

// @f4 0x141f6c0d0
// BSILimbIKModifierSingleton::ConstructPickCache   bsilimbikmodifiersingleton.h:38
namespace f4m_141f6c0e0 {
// BSILimbIKModifierSingleton_ConstructPickCache: reads the byte produced by the global lookup service into the caller's flag.

struct LookupVTable {
    void* reserved[2];
    bool* (__fastcall* lookup)(void* self, void* scratch, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key);
};

struct LookupService {
    LookupVTable* vtable;
};

extern LookupService* BSILimbIKModifierSingleton_pInstanceS;

bool* BSILimbIKModifierSingleton_ConstructPickCache(bool* result, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key)
{
    *result = false;
    LookupService* service = BSILimbIKModifierSingleton_pInstanceS;
    if (service != nullptr) {
        uint64_t scratch;
        *result = *service->vtable->lookup(service, &scratch, value2, value3, value4, key);
    }
    return result;
}
}   // namespace f4m_141f6c0e0
