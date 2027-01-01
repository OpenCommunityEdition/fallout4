#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <Windows.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x141723be0
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141723bf0 {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141723bf0
__m128 quadCos_141723bf0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace f4m_141723bf0

// @f4 0x141723d10
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141723d20 {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl_141723d20(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141723d20
namespace hkMath {
float cos_141723d20(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_141723d20(rr));
}

}  // namespace hkMath
}   // namespace f4m_141723d20

// @f4 0x141723e50
// hkbFootIkDriver::hkbFootIkDriver   hkbfootikdriver.cpp:72
namespace f4m_141723e60 {
// addr: 0x141723e60
// src: RTTI (hkbFootIkDriver vtable and field layout)

extern void* DAT_142dc2760[];
extern __m128 DAT_143828470;
extern __m128 DAT_143828650;

struct Array_141723e60
{
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Array_141723e60() : m_data(0), m_size(0), m_capacityAndFlags((int32_t)0x80000000) {}
};

struct BitField_141723e60
{
    Array_141723e60 m_words;
    int32_t m_numBits;
    BitField_141723e60() : m_numBits(0) {}
};

struct ReferencedObject_141723e60
{
    void** vftable;                  // 00
    uint32_t m_memSizeAndRefCount;   // 08
    ReferencedObject_141723e60() : vftable(DAT_142dc2760), m_memSizeAndRefCount(0xffff0001) {}
};

class hkbFootIkDriver_141723e60 : public ReferencedObject_141723e60
{
public:
    hkbFootIkDriver_141723e60();

    Array_141723e60 m_internalLegData;   // 10
    __m128 m_errorOutTranslation;        // 20
    __m128 m_alignWithGroundRotation;    // 30
    Array_141723e60 m_prevAnkleRotLSA;   // 40
    BitField_141723e60 m_prevSetup;      // 50
    float m_worldFromModelFeedback;      // 68
    float m_prevIsFootIkEnabled;         // 6C
    bool m_isSetUp;                      // 70
    bool m_isGroundPositionValid;        // 71
    bool m_isDisabled;                   // 72
    float m_timeStep;                    // 74
    float m_worldFromModelFeedbackGain;  // 78
};

hkbFootIkDriver_141723e60::hkbFootIkDriver_141723e60()
    : m_errorOutTranslation(DAT_143828470)
    , m_alignWithGroundRotation(DAT_143828650)
{
    m_worldFromModelFeedback = 0.0f;
    m_prevIsFootIkEnabled = 0.0f;
    m_isSetUp = false;
    m_isGroundPositionValid = false;
    m_isDisabled = false;
    m_timeStep = 0.0f;
    m_worldFromModelFeedbackGain = 0.0f;
}
}   // namespace f4m_141723e60

// @f4 0x141726290
// hkbFootIkDriver::getErrorOutTranslation   hkbfootikdriver.cpp:590
namespace f4m_1417262a0 {
// src: PC_PDB_2019 0x1417262a0
// Havok/Behavior/Behavior/Driver/FootIk/hkbFootIkDriver.cpp

struct hkVector4f {
    __m128 m_quad;
};

struct hkQuaternionf {
    hkVector4f m_vec;
};

class hkbFootIkDriver {
public:
    void getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const;

    uint8_t pad00[0x20];                        // hkReferencedObject, m_internalLegData
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
};

// Copies out the vector stored at 0x20. The symbol names this getAlignWithGroundRotation, but the code reads the
// field the layout calls m_errorOutTranslation; the next function (0x1417262b0) reads m_alignWithGroundRotation.
void hkbFootIkDriver::getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const
{
    alignWithGroundRotation.m_vec.m_quad = m_errorOutTranslation.m_quad;
}
}   // namespace f4m_1417262a0

// @f4 0x1417262a0
// hkbFootIkDriver::getAlignWithGroundRotation   hkbfootikdriver.cpp:597
namespace f4m_1417262b0 {
// src: PC_PDB_2019 0x1417262b0
// Havok/Behavior/Behavior/Driver/FootIk/hkbFootIkDriver.cpp

struct hkVector4f {
    __m128 m_quad;
};

struct hkQuaternionf {
    hkVector4f m_vec;
};

class hkbFootIkDriver {
public:
    void hkbFootIkDriver_getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const;

    uint8_t pad00[0x20];                        // hkReferencedObject, m_internalLegData
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
};

// Copies out the rotation that aligns the feet with the ground.
void hkbFootIkDriver::hkbFootIkDriver_getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const
{
    alignWithGroundRotation.m_vec.m_quad = m_alignWithGroundRotation.m_vec.m_quad;
}
}   // namespace f4m_1417262b0

// @f4 0x1417262b0
// hkbFootIkDriver::getHitSomething   hkbfootikdriver.cpp:604
namespace f4m_1417262c0 {
struct Element_1417262c0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint32_t unk28;   
    uint8_t unk2c;    
    uint8_t unk2d;    
    uint8_t unk2e;    
    uint8_t unk2f;    
};

struct Container_1417262c0
{
    uint64_t unk00;               
    uint64_t unk08;               
    Element_1417262c0* elements;  
    int32_t count;                
};

bool* hkbFootIkDriver_getHitSomething(Container_1417262c0* container, bool* result)
{
    int64_t count = container->count;
    *result = false;
    for (int64_t index = 0; index < count; ++index)
    {
        if (*result)
            break;
        bool value;
        if (container->elements[index].unk20 != 0 && container->elements[index].unk2c != 0)
            value = true;
        else
            value = false;
        *result = value;
    }
    return result;
}
}   // namespace f4m_1417262c0

// @f4 0x141726300
// hkbFootIkDriver::getWorldFromModelFeedback   hkbfootikdriver.cpp:617
namespace f4m_141726310 {
struct Obj_141726310
{
    char pad[104];
    float f;
    float hkbFootIkDriver_getWorldFromModelFeedback();
};

float Obj_141726310::hkbFootIkDriver_getWorldFromModelFeedback()
{
    return f;
}
}   // namespace f4m_141726310

// @f4 0x141726310
// hkbFootIkDriver::reset   hkbfootikdriver.cpp:622
namespace f4m_141726320 {
struct hkContainerHeapAllocator {};

template <class T, class A = hkContainerHeapAllocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkVector4f
{
    __m128 m_quad;
    void setZero4() { m_quad = _mm_setzero_ps(); }
};

class hkaFootPlacementIkSolver
{
public:
    virtual ~hkaFootPlacementIkSolver();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_memSizeAndFlags;
    int m_referenceCount;
};

class hkbFootIkDriver : public hkReferencedObject
{
public:
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        char pad10[16];
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        bool m_hitSomething;
        bool m_isPlantedMS;
    };

    void reset();

    hkArray<InternalLegData> m_internalLegData;     // 0x10
    char pad20[0x48];
    float m_worldFromModelFeedback;                 // 0x68
    float m_prevIsFootIkEnabled;                    // 0x6c
    bool m_isSetUp;                                 // 0x70
    bool m_isGroundPositionValid;                   // 0x71
    bool m_isDisabled;                              // 0x72
    float m_timeStep;                               // 0x74
};

// src: PC_PDB_2019 0x141726320
void hkbFootIkDriver::reset()
{
    for (int i = 0; i < m_internalLegData.getSize(); i++)
    {
        if (m_internalLegData[i].m_footIkSolver)
        {
            delete m_internalLegData[i].m_footIkSolver;
            m_internalLegData[i].m_footIkSolver = 0;
            m_internalLegData[i].m_groundPosition.setZero4();
            m_internalLegData[i].m_verticalError = 0.0f;
            m_internalLegData[i].m_hitSomething = false;
            m_internalLegData[i].m_isPlantedMS = false;
        }
    }
    m_worldFromModelFeedback = 0.0f;
    m_prevIsFootIkEnabled = 0.0f;
    m_isSetUp = false;
    m_isGroundPositionValid = false;
    m_timeStep = 0.0f;
}
}   // namespace f4m_141726320

// @f4 0x1417263b0
// hkbFootIkDriver::setDisabled   hkbfootikdriver.cpp:651
namespace f4m_1417263c0 {
class HkbFootIkDriver;

struct HkBool
{
    char m_bool;

    operator bool() const { return m_bool != 0; }
};

struct HkVector4f
{
    float m_x, m_y, m_z, m_w;
};

struct HkQuaternionf
{
    float m_x, m_y, m_z, m_w;
};

template <typename T>
struct HkArray
{
    void* m_data;   // 0x00
    int m_size;     // 0x08
    int m_capacity; // 0x0c
};

struct HkBitField
{
    void* m_words;  // 0x00
    int m_numBits;  // 0x08
    int m_capacity; // 0x0c
    void* m_unk10;  // 0x10
};

struct HkReferencedObject
{
    void* m_unk00;  // 0x00
    void* m_unk08;  // 0x08
};

void hkbFootIkDriver_disableFootIk(HkbFootIkDriver* apDriver);

class HkbFootIkDriver : public HkReferencedObject
{
public:
    // src: PC_PDB_2019 0x1417263c0
    void setDisabled(HkBool abDisabled);

private:
    HkArray<int> m_internalLegData;              // 0x10
    HkVector4f m_errorOutTranslation;            // 0x20
    HkQuaternionf m_alignWithGroundRotation;     // 0x30
    HkArray<HkQuaternionf> m_prevAnkleRotLSA;    // 0x40
    HkBitField m_prevSetup;                      // 0x50
    float m_worldFromModelFeedback;              // 0x68
    float m_prevIsFootIkEnabled;                 // 0x6c
    HkBool m_isSetUp;                            // 0x70
    HkBool m_isGroundPositionValid;              // 0x71
    HkBool m_isDisabled;                         // 0x72
    float m_timeStep;                            // 0x74
    float m_worldFromModelFeedbackGainGain;      // 0x78
};

void HkbFootIkDriver::setDisabled(HkBool abDisabled)
{
    m_isDisabled = abDisabled;
    if (abDisabled)
        hkbFootIkDriver_disableFootIk(this);
}
}   // namespace f4m_1417263c0

// @f4 0x1417263d0
// hkbFootIkDriver::setTimestep   hkbfootikdriver.cpp:661
namespace f4m_1417263e0 {
struct Obj_1417263e0
{
    char pad[116];
    float f;
    void hkbFootIkDriver_setTimestep(float v);
};

void Obj_1417263e0::hkbFootIkDriver_setTimestep(float v)
{
    f = v;
}
}   // namespace f4m_1417263e0

// @f4 0x1417263e0
// hkbFootIkDriver::getTimestep   hkbfootikdriver.cpp:669
namespace f4m_1417263f0 {
struct Obj_1417263f0
{
    char pad[116];
    float f;
    float hkbFootIkDriver_getTimestep();
};

float Obj_1417263f0::hkbFootIkDriver_getTimestep()
{
    return f;
}
}   // namespace f4m_1417263f0

// @f4 0x141728c10
// hkbFootIkDriver::calcCentroid   hkbfootikdriver.cpp:1320
namespace f4m_141728c20 {
// src: PC_PDB_2019 0x141728c20
class hkVector4f
{
public:
    void add(const hkVector4f& a) { m_quad = _mm_add_ps(a.m_quad, m_quad); }
    __m128 m_quad;
};

class hkbFootIkDriver
{
private:
    void calcCentroid(const hkVector4f* const points, int numPoints, hkVector4f& centroid);
};

void hkbFootIkDriver::calcCentroid(const hkVector4f* const points, int numPoints, hkVector4f& centroid)
{
    centroid.m_quad = points[0].m_quad;
    for (int i = 1; i < numPoints; i++)
        centroid.add(points[i]);
    __m128 inv = _mm_set1_ps(1.0f / (float)numPoints);
    centroid.m_quad = _mm_mul_ps(inv, centroid.m_quad);
}
}   // namespace f4m_141728c20

// @f4 0x141728c70
// hkbFootIkDriver::computeError   hkbfootikdriver.cpp:1334
namespace f4m_141728c80 {
// src: PC_PDB_2019 0x141728c80
extern "C" { extern float DAT_142c48d60; }
struct Leg { char pad[0x28]; float field; char pad2[4]; };
struct Arr { Leg* data; int size; int cap; };
class hkbFootIkDriver { char pad[16]; Arr m_legs; float computeError(float); };

static inline float mn2(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&b), _mm_load_ss(&a))); }
static inline float mx2(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&b), _mm_load_ss(&a))); }
float hkbFootIkDriver::computeError(float bias) {
    Leg* d = m_legs.data;
    int n = m_legs.size;
    float hi = d[0].field;
    float lo = hi;
    for (int i = 1; i < n; ++i) {
        float v = d[i].field;
        lo = mn2(lo, v);
        hi = mx2(hi, v);
    }
    return (DAT_142c48d60 - bias) * hi + lo * bias;
}
}   // namespace f4m_141728c80

// @f4 0x141728cf0
// hkbFootIkDriver::computeAxis   hkbfootikdriver.cpp:1352
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141728d00 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

class hkbFootIkDriver
{
    static void computeAxis(hkFloat32 alignFraction, const hkVector4f& referenceAxis, hkVector4f& axisInOut);
};

// src: PC_PDB_2019 0x141728d00
void hkbFootIkDriver::computeAxis(hkFloat32 alignFraction, const hkVector4f& referenceAxis, hkVector4f& axisInOut)
{
    if (alignFraction >= 1.0f) {
        return;
    }

    hkQuaternionf rotation;
    const hkSimdFloat32 dot = axisInOut.dot<3>(referenceAxis);
    const hkSimdFloat32 parallel = hkSimdFloat32::fromFloat(0.99999f);
    if (dot.isGreater(parallel)) {
        rotation.setIdentity();
    } else if (dot.isLess(-parallel)) {
        rotation.setFlippedRotation(referenceAxis);
    } else {
        const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        const hkSimdFloat32 cosHalfSquared = half * dot + half;
        const hkSimdFloat32 invCosHalf = cosHalfSquared.sqrtInverse();
        hkVector4f cross;
        cross.setCross(referenceAxis, axisInOut);
        hkSimdFloat32 imagScale = invCosHalf * half;

        // Close to antiparallel, recover the imaginary magnitude independently of the cross length.
        if (dot.isLess(hkSimdFloat32::fromFloat(-0.999f))) {
            const hkSimdFloat32 sinHalfSquared = cosHalfSquared - dot;
            const hkSimdFloat32 invCrossLength = cross.lengthInverse<3>();
            const hkSimdFloat32 sinHalf = sinHalfSquared.sqrtInverse() * sinHalfSquared;
            imagScale = sinHalf * invCrossLength;
        }

        cross.mul(imagScale);
        rotation.m_vec.setXYZ_W(cross, invCosHalf * cosHalfSquared);
    }

    const hkFloat32 angle = alignFraction * rotation.getAngle();
    if (rotation.getAngle() > 0.0f) {
        hkVector4f rotationAxis;
        rotation.getAxis(rotationAxis);
        rotation.setAxisAngle(rotationAxis, angle);
        axisInOut.setRotatedDir(rotation, referenceAxis);
        axisInOut.normalize<3>();
    } else {
        axisInOut = referenceAxis;
    }
}
}   // namespace f4m_141728d00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1417293c0
// hkQuaternionf::hkQuaternionf   hkquaternionf.inl:59
namespace f4m_1417293d0 {
void hkQuaternionf_setAxisAngle(void*);

void* hkQuaternionf_ctor(void* apArg1)
{
    hkQuaternionf_setAxisAngle(apArg1);
    return apArg1;
}
}   // namespace f4m_1417293d0

// @f4 0x141729880
// hkbFootIkDriver::`scalar deleting destructor'
namespace f4m_141729890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkDriver_dtor(void* self);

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

hkObj* target_141729890(hkObj* self, uint32_t flags) {
    hkbFootIkDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141729890

// @f4 0x141729a70
// hkArrayBase<hkbFootIkDriver::InternalLegData>::_setSize   hkarray.inl:310
namespace f4m_141729a80 {
struct Allocator;
extern __m128 DAT_143828470;
struct Vector{__m128 value;Vector(){value=DAT_143828470;}};struct Element{Vector first,second;void* data;unsigned count;unsigned short flags,unknown2e;Element():data(0),count(0),flags(0){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{Element* data;int count,capacity;void hkArrayBase_setSize(Allocator&,int);};
void Array::hkArrayBase_setSize(Allocator& alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int status;hkArrayUtil_reserve(&status,&alloc,this,n<twice?twice:n,48);}int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace f4m_141729a80

// @f4 0x14172a6e0
// hkArray<hkbFootIkDriver::InternalLegData,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14172a6f0 {
// Reference: saved FNV hkarrayutil.cpp _setSize. Target element construction inferred from two constant vector stores and zero scalar fields.
extern const __m128 DAT_143828470;
struct Vector {__m128 value;Vector():value(DAT_143828470){}};
struct Entry {Vector first,second;unsigned __int64 field20;unsigned field28;unsigned short field2c,field2e;Entry():field20(0),field28(0),field2c(0){}};
struct Heap;extern Heap hkContainerHeapAllocator_s_alloc;struct Array;extern void hkArrayUtil_reserve(int*,Heap&,Array*,int,int);
struct Array {Entry* data;int count,capacity;void hkArray_setSize(int);};
void Array::hkArray_setSize(int total){int cap=capacity&0x3fffffff;if(cap<total){int twice=cap*2;int result;hkArrayUtil_reserve(&result,hkContainerHeapAllocator_s_alloc,this,total<twice?twice:total,sizeof(Entry));}int added=total-count;Entry* p=data+count;for(int i=0;i<added;++i)::new(p+i)Entry();count=total;}
}   // namespace f4m_14172a6f0
