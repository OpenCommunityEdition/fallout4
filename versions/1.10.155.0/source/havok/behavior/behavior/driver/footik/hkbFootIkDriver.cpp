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

// @f4 0x1417263f0
// hkbFootIkDriver::getInternalLegData   hkbfootikdriver.cpp:676
namespace f4m_141726400 {
struct FunHost {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

uint64_t* hkbFootIkDriver_getInternalLegData(FunHost* host) {
    return &host->field10;
}
}   // namespace f4m_141726400

// @f4 0x141726400
// hkbFootIkDriver::disableFootIk   hkbfootikdriver.cpp:514
namespace f4m_141726410 {
void hkbFootIkDriver_reset();

void hkbFootIkDriver_disableFootIk(void)
{
    hkbFootIkDriver_reset();
    return;
}
}   // namespace f4m_141726410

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

// @f4 0x1417290d0
// hkAllocateStack<bool>   hkmemoryrouter.h:372
namespace f4m_1417290e0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAllocator_1417290e0
{
    uint64_t unk00;         
    uint64_t unk08;         
    int32_t maxAllocation;  
    uint32_t unk14;         
    uint8_t* current;       
    uint8_t* limit;         
};

void* hkLifoAllocator_allocateFromNewSlab(StackAllocator_1417290e0* allocator, int32_t alignedSize);

void* hkAllocateStack_f(uint32_t size)
{
    StackAllocator_1417290e0* allocator = (StackAllocator_1417290e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (size + 0x7f) & ~0x7f;
    uint8_t* current = allocator->current;
    uint8_t* next = current + aligned;
    if (aligned > allocator->maxAllocation || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, aligned);
    allocator->current = next;
    return current;
}
}   // namespace f4m_1417290e0

// @f4 0x141729120
// hkDeallocateStack<bool>   hkmemoryrouter.h:385
namespace f4m_141729130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141729130
void hkDeallocateStack_f(bool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace f4m_141729130

// @f4 0x1417292b0
// hkLocalBuffer<bool>::hkLocalBuffer<bool>   hklocalbuffer.h:69
namespace f4m_1417292c0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x1417292c0
template <>
hkLocalBuffer<bool>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(bool)) + 127) & ~127;
    m_data = reinterpret_cast<bool*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1417292c0

// @f4 0x141729370
// hkMatrixfNm::hkMatrixfNm   hkmatrixfnm.h:113
namespace f4m_141729380 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

void hkMatrixfNm_setSize(Object*);

void* hkMatrixfNm_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    hkMatrixfNm_setSize(apArg1);
    return apArg1;
}
}   // namespace f4m_141729380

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

// @f4 0x1417294c0
// hkArray<hkbFootIkDriver::InternalLegData,hkContainerHeapAllocator>::~hkArray<hkbFootIkDriver::InternalLegData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417294d0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417294d0)

struct hkMemoryAllocator_1417294d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417294d0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1417294d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417294d0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417294d0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417294d0<Elem_1417294d0>;
}   // namespace f4m_1417294d0

// @f4 0x141729520
// hkArray<hkQuaternionf,hkContainerHeapAllocator>::~hkArray<hkQuaternionf,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141729530 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkQuaternionf { public: __m128 m_vec; };

// src: PC_PDB_2019 0x141729530
template <>
hkArray<hkQuaternionf, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141729530

// @f4 0x1417295a0
// hkLocalBuffer<bool>::~hkLocalBuffer<bool>   hklocalbuffer.h:76
namespace f4m_1417295b0 {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x1417295b0

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_dtor(hkLocalBuffer<bool>* pBuffer) {
    bool* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace f4m_1417295b0

// @f4 0x141729610
// hkMatrixfNm::~hkMatrixfNm
namespace f4m_141729620 {
// src: PC_PDB_2019 0x140060630 (twin 0x141729620)

struct hkMemoryAllocator_141729620 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141729620 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141729620 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141729620*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141729620<Elem_141729620>;
}   // namespace f4m_141729620

// @f4 0x141729770
// hkaFootPlacementIkSolver::operator new   hkafootplacementiksolver.h:54
namespace f4m_141729780 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkaFootPlacementIkSolver_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141729780

// @f4 0x1417297a0
// hkbFootIkDriver::operator delete   hkbfootikdriver.h:28
namespace f4m_1417297b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbFootIkDriver_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417297b0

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

// @f4 0x141729920
// hkArrayBase<hkbFootIkDriver::InternalLegData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141729930 {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141729930

// @f4 0x141729970
// hkArrayBase<hkQuaternionf>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141729980 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141729980

// @f4 0x1417299d0
// hkArrayBase<hkbFootIkDriver::InternalLegData>::_reserve   hkarray.inl:76
namespace f4m_1417299e0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417299e0

// @f4 0x141729a20
// hkArrayBase<hkQuaternionf>::_reserve   hkarray.inl:76
namespace f4m_141729a30 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141729a30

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

// @f4 0x141729b20
// hkArrayBase<hkQuaternionf>::_setSize   hkarray.inl:310
namespace f4m_141729b30 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_setSize_2(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141729b30

// @f4 0x141729bd0
// hkArray<hkbFootIkDriver::InternalLegData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141729be0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141729be0

// @f4 0x141729c30
// hkArray<hkQuaternionf,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141729c40 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141729c40

// @f4 0x141729cb0
// hkaPose::getBoneLocalSpace   hkapose.inl:100
namespace f4m_141729cc0 {
extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // 2.0f in each lane
extern const hkQuadFloat32 DAT_143828570; // 0.5f in each lane

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkaPose
{
    enum BoneFlag
    {
        LOCAL_DIRTY = 1,
        MODEL_DIRTY = 2
    };

    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
    const hkQsTransformf& getBoneModelSpace(int boneIdx) const;
public:
    const hkQsTransformf& getBoneLocalSpace(int boneIdx) const;

private:
    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

inline const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & MODEL_DIRTY)) {
        return m_modelPose[boneIdx];
    }
    return calculateBoneModelSpace(boneIdx);
}

static __forceinline hkQuadFloat32 reciprocal(const hkQuadFloat32& scale)
{
    const hkQuadFloat32 estimate = _mm_rcp_ps(scale);
    const hkQuadFloat32 scaledEstimate = _mm_mul_ps(scale, estimate);
    const hkQuadFloat32 correction = _mm_sub_ps(hkMath_hkSse_floatTwo, scaledEstimate);
    return _mm_mul_ps(estimate, correction);
}

static __forceinline void invertTransform(hkQsTransformf& inverse, const hkQsTransformf& transform)
{
    inverse.m_translation.setRotatedInverseDir(transform.m_rotation, transform.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(transform.m_rotation);
    inverse.m_scale.m_quad = reciprocal(transform.m_scale.m_quad);
    inverse.m_scale.zeroComponent<3>();
}

static __forceinline void rotateDirection(hkVector4f& result, const hkQuaternionf& rotation, const hkVector4f& direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    const hkSimdFloat32 realTerm = real * real - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f rotated;
    rotated.setMul(direction, realTerm);
    const hkSimdFloat32 imaginaryDot = rotation.getImag().dot<3>(direction);
    rotated.addMul(rotation.getImag(), imaginaryDot);
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    rotated.addMul(cross, real);
    result.setAdd(rotated, rotated);
}

static __forceinline void multiplyTransforms(hkQsTransformf& result, const hkQsTransformf& a, const hkQsTransformf& b)
{
    hkVector4f extraTranslation;
    rotateDirection(extraTranslation, a.m_rotation, b.m_translation);
    result.m_translation.setAdd(a.m_translation, extraTranslation);
    result.m_rotation.setMul(a.m_rotation, b.m_rotation);
    result.m_scale.setMul(a.m_scale, b.m_scale);
}

static __forceinline void setRelativeTransform(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& child)
{
    hkQsTransformf inverse;
    invertTransform(inverse, parent);
    multiplyTransforms(result, inverse, child);
}

// src: PC_PDB_2019 0x141729cc0
const hkQsTransformf& hkaPose::getBoneLocalSpace(int boneIdx) const
{
    if (!(m_boneFlags[boneIdx] & LOCAL_DIRTY)) {
        return m_localPose[boneIdx];
    }

    const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
    const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
    if (parentIdx != -1) {
        const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
        setRelativeTransform(m_localPose[boneIdx], modelFromParent, modelFromBone);
    } else {
        m_localPose[boneIdx] = modelFromBone;
    }

    m_boneFlags[boneIdx] &= ~LOCAL_DIRTY;
    return m_localPose[boneIdx];
}
}   // namespace f4m_141729cc0

// @f4 0x141729f50
// hkbCharacter::getCapabilities   hkbcharacter.inl:60
namespace f4m_141729f60 {
void hkbCharacter_clearUnsupportedBits(void* object, unsigned int* flags, void* extra);

struct Object_141729f60 {
    char unk00[0xd4];
    unsigned int flags;  // d4
};

// src: reasoned; the flags after hkbCharacter_clearUnsupportedBits updates a copy. Name unknown.
unsigned int hkbCharacter_getCapabilities(Object_141729f60* object)
{
    unsigned int flags = object->flags;
    hkbCharacter_clearUnsupportedBits(object, &flags, 0);
    return flags;
}
}   // namespace f4m_141729f60

// @f4 0x14172a010
// hkbCharacter::isCapableOf   hkbcharacter.inl:69
namespace f4m_14172a020 {
void hkbCharacter_clearUnsupportedBits(void* object, unsigned int* flags, void* extra);

struct Object_14172a020 {
    char unk00[0xd4];
    unsigned int flags;  // d4
};

// src: reasoned; true when all the mask bits are set in the flags hkbCharacter_clearUnsupportedBits computes. Name unknown.
bool hkbCharacter_isCapableOf(Object_14172a020* object, unsigned int mask)
{
    unsigned int flags = object->flags;
    hkbCharacter_clearUnsupportedBits(object, &flags, 0);
    return (flags & mask) == mask;
}
}   // namespace f4m_14172a020

// @f4 0x14172a050
// hkaPose::makeAllChildrenLocalSpace   hkapose.inl:135
namespace f4m_14172a060 {
// src: PC_PDB_2019 0x14172a060; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	void makeAllChildrenLocalSpace(int boneIdx) const;
};

// src: Havok 2014.1.0 r1 hkaPose.inl:134
void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const
{
	const int numBones = m_skeleton->m_bones.getSize();
	setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		const hkInt16 parentId = m_skeleton->m_parentIndices[i];
		if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
		{
			getBoneLocalSpace(i);
			setFlag(i, F_BONE_INTERNAL_FLAG1);
			m_modelInSync = false;
		}
	}
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		hkaPoseFlag f = m_boneFlags[i];
		if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
		{
			setFlagExplicit(f, F_BONE_MODEL_DIRTY);
			clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
			m_boneFlags[i] = f;
		}
	}
}
}   // namespace f4m_14172a060

// @f4 0x14172a370
// hkaPose::setBoneLocalSpace   hkapose.inl:190
namespace f4m_14172a380 {
// src: PC_PDB_2019 0x14172a380; Havok 2014.1.0 r1 Animation/Animation/Rig/hkaPose.h:97,101,203-240 & hkaPose.inl:86,99,134,189

class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;                 // +0x10
	hkArray<hkInt16> m_parentIndices;   // +0x18
	hkArray<hkaBone> m_bones;           // +0x28
};

class hkaPose
{
public:
	typedef hkQsTransformf hkQsTransform;
	void setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal);

private:
	const hkQsTransform& calculateBoneModelSpace(int boneIdx) const;
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransform> m_localPose;
	mutable hkArray<hkQsTransform> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4
	};

	// src: Havok 2014.1.0 r1 hkaPose.h:230-236 (HK_FORCE_INLINE)
	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag f) const { return m_boneFlags[boneIdx] & f; }
	__forceinline void setFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] |= f; }
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag f) const { m_boneFlags[boneIdx] &= ~f; }
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag f) const { return flag & f; }
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag |= f; }
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag f) const { flag &= ~f; }

	// src: Havok 2014.1.0 r1 hkaPose.h:101 (HK_FORCE_INLINE), hkaPose.inl:86
	__forceinline const hkQsTransform& getBoneModelSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
			return m_modelPose[boneIdx];
		return calculateBoneModelSpace(boneIdx);
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:97 (HK_FORCE_INLINE), hkaPose.inl:99
	__forceinline const hkQsTransform& getBoneLocalSpace(int boneIdx) const
	{
		if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
			return m_localPose[boneIdx];
		const hkQsTransform& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransform& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}

	// src: Havok 2014.1.0 r1 hkaPose.h:240 (HK_FORCE_INLINE), hkaPose.inl:134
	__forceinline void makeAllChildrenLocalSpace(int boneIdx) const
	{
		const int numBones = m_skeleton->m_bones.getSize();
		setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			const hkInt16 parentId = m_skeleton->m_parentIndices[i];
			if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
			{
				getBoneLocalSpace(i);
				setFlag(i, F_BONE_INTERNAL_FLAG1);
				m_modelInSync = false;
			}
		}
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			hkaPoseFlag f = m_boneFlags[i];
			if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
			{
				setFlagExplicit(f, F_BONE_MODEL_DIRTY);
				clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
				m_boneFlags[i] = f;
			}
		}
	}
};

// src: Havok 2014.1.0 r1 hkaPose.inl:189
void hkaPose::setBoneLocalSpace(int boneIdx, const hkQsTransform& boneLocal)
{
	makeAllChildrenLocalSpace(boneIdx);
	m_localPose[boneIdx] = boneLocal;
	m_boneFlags[boneIdx] = F_BONE_MODEL_DIRTY;
	m_modelInSync = false;
}
}   // namespace f4m_14172a380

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

// @f4 0x14172a790
// hkArray<hkQuaternionf,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14172a7a0 {
// The array this routine grows: data, element count and capacity (the top two
// capacity bits are flags).
struct ResizeTarget {
    void* data;      // 0x00
    int size;        // 0x08
    int capacity;    // 0x0c
};

// A global allocator functor object; its first word is its vtable pointer.
struct AllocatorFunctor {
    void* vtable;
};

extern "C" {
extern AllocatorFunctor hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(bool* succeeded, AllocatorFunctor* functor, ResizeTarget* array, int newCapacity, int itemSize);
}

// Resizes the array, growing its storage geometrically when the requested
// element count exceeds the current capacity.
void hkArray_setSize_2(ResizeTarget* self, int newSize)
{
    int capacity = self->capacity & 0x3fffffff;
    if (capacity < newSize) {
        int grown = capacity + capacity;
        int newCapacity = newSize < grown ? grown : newSize;
        bool succeeded;
        hkArrayUtil_reserve(&succeeded, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 16);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
}   // namespace f4m_14172a7a0
