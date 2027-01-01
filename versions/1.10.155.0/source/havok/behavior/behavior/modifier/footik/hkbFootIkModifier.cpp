#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>

// @f4 0x141ed8700
// hkMath::quadCos   hkssemathfuncs.inl:1415
namespace f4m_141ed8710 {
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

// src: PC_PDB_2019 0x141ed8710
__m128 quadCos_141ed8710(const __m128& inX) {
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
}   // namespace f4m_141ed8710

// @f4 0x141ed8830
// hkMath::cos   hkssemathfuncs.inl:2124
namespace f4m_141ed8840 {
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

__forceinline __m128 quadCosInl_141ed8840(const __m128& inX) {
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

// src: PC_PDB_2019 0x141ed8840
namespace hkMath {
float cos_141ed8840(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl_141ed8840(rr));
}

}  // namespace hkMath
}   // namespace f4m_141ed8840

// @f4 0x141ed8970
// hkbFootIkModifier::hkbFootIkModifier   hkbfootikmodifier.cpp:49
namespace f4m_141ed8980 {
// src: PC_PDB_2019 0x141ed8980 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkbFootIkGains
{
    hkbFootIkGains() : unk00((uint32_t)0x3e4ccccd), unk04((uint32_t)0x3f800000), unk08((uint32_t)0x3f800000), unk0C((uint32_t)0x3f800000), unk10((uint32_t)0x3f800000), unk14((uint32_t)0x3f800000), unk18(0), unk1C((uint32_t)0x3f800000), unk20(0), unk24(0), unk28(0), unk2C((uint32_t)0x3f000000) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    uint32_t unk18;   // 18
    uint32_t unk1C;   // 1C
    uint32_t unk20;   // 20
    uint32_t unk24;   // 24
    uint32_t unk28;   // 28
    uint32_t unk2C;   // 2C
};

struct hkArray_hkbFootIkModifier_Leg_hkContainerHeapAll_e3c2
{
    hkArray_hkbFootIkModifier_Leg_hkContainerHeapAll_e3c2() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_BD
{
    hkBool_BD() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_BE
{
    hkBool_BE() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_BF
{
    hkBool_BF() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbFootIkModifier_AlignMode_signed_c_cedd
{
    hkEnum_enum_hkbFootIkModifier_AlignMode_signed_c_cedd() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkbFootIkModifier_InternalLegData_hkCont_9fa6
{
    hkArray_hkbFootIkModifier_InternalLegData_hkCont_9fa6() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool_DC
{
    hkBool_DC() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_DD
{
    hkBool_DD() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    hkbFootIkModifier();

    hkbFootIkGains m_gains;   // 58 hkbFootIkGains
    hkArray_hkbFootIkModifier_Leg_hkContainerHeapAll_e3c2 m_legs;   // 88 hkArray<hkbFootIkModifier::Leg,hkContainerHeapAllocator>
    float m_raycastDistanceUp;   // 98
    float m_raycastDistanceDown;   // 9C
    float m_originalGroundHeightMS;   // A0
    float m_errorOut;   // A4
    float m_verticalOffset;   // A8
    unsigned int m_collisionFilterInfo;   // AC
    float m_forwardAlignFraction;   // B0
    float m_sidewaysAlignFraction;   // B4
    float m_sidewaysSampleWidth;   // B8
    hkBool m_useTrackData;   // BC hkBool
    hkBool_BD m_lockFeetWhenPlanted;   // BD hkBool
    hkBool_BE m_useCharacterUpVector;   // BE hkBool
    hkBool_BF m_keepSourceFootEndAboveGround;   // BF hkBool
    hkEnum_enum_hkbFootIkModifier_AlignMode_signed_c_cedd m_alignMode;   // C0 hkEnum<enum hkbFootIkModifier::AlignMode,signed char>
    hkArray_hkbFootIkModifier_InternalLegData_hkCont_9fa6 m_internalLegData;   // C8 hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>
    float m_prevIsFootIkEnabled;   // D8
    hkBool_DC m_isSetUp;   // DC hkBool
    hkBool_DD m_isGroundPositionValid;   // DD hkBool
};

hkbFootIkModifier::hkbFootIkModifier()
    : hkbModifier((hkbNodeType)0x67), m_gains(), m_legs(), m_raycastDistanceUp(0.5f), m_raycastDistanceDown(0.8f), m_originalGroundHeightMS(0.0f), m_errorOut(0.0f), m_verticalOffset(0.0f), m_collisionFilterInfo((unsigned int)0x3), m_forwardAlignFraction(1.0f), m_sidewaysAlignFraction(0.0f), m_sidewaysSampleWidth(0.2f), m_useTrackData(), m_lockFeetWhenPlanted(), m_useCharacterUpVector(), m_keepSourceFootEndAboveGround(), m_alignMode(), m_internalLegData(), m_prevIsFootIkEnabled(0.0f), m_isSetUp(), m_isGroundPositionValid()
{
}
}   // namespace f4m_141ed8980

// @f4 0x141ed8eb0
// hkbFootIkModifier::activate   hkbfootikmodifier.cpp:80
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ed8ec0 {
#define g_vectorfConstants g_vectorfConstants_f

class hkbContext;

struct hkbFootIkLeg {
  char m_pad0[0x78];
  float m_verticalError;
  short m_hipIndex, m_kneeIndex, m_ankleIndex;
  hkBool m_hitSomething, m_isPlantedMS, m_isOriginalAnkleTransformMSSet;
  char m_pad1[0x90 - 0x85];
};

struct hkbFootIkInternalLegData {
  hkVector4f m_groundPosition;
  void *m_footIkSolver;
  hkbFootIkInternalLegData() : m_groundPosition(hkVector4f::getZero()), m_footIkSolver(0) {}
};

class hkbFootIkModifier {
public:
  virtual void activate(const hkbContext &context);
  char m_pad0[0x88 - 8];
  hkArray<hkbFootIkLeg> m_legs;
  float m_raycastDistanceUp;
  float m_raycastDistanceDown;
  float m_originalGroundHeightMS;
  float m_errorOut;
  float m_verticalOffset;
  char m_pad1[0xc8 - 0xac];
  hkArray<hkbFootIkInternalLegData> m_internalLegData;
  float m_prevIsFootIkEnabled;
  hkBool m_isSetUp;
  hkBool m_isGroundPositionValid;
};

// src: PC_PDB_2019 0x141ed8ec0
void hkbFootIkModifier::activate(const hkbContext &context) {
  const int numLegs = m_legs.getSize();
  m_internalLegData.setSize(numLegs);
  for (int i = 0; i < numLegs; i++) {
    m_internalLegData[i].m_footIkSolver = 0;
    hkbFootIkLeg &leg = m_legs[i];
    leg.m_isPlantedMS = false;
    leg.m_hitSomething = false;
    leg.m_verticalError = 0.0f;
  }
  m_isGroundPositionValid = false;
  m_errorOut = 0.0f;
  m_verticalOffset = 0.0f;
}
}   // namespace f4m_141ed8ec0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ed9070
// hkbFootIkModifier::update   hkbfootikmodifier.cpp:104
namespace f4m_141ed9080 {
class hkbNode;
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
    char pad00[0xf0];
    void* pad;
};

struct hkbEventQueue;

struct hkbEvent
{
    int m_id;                   // 0x00
    void* m_payload;            // 0x08
    hkbNode* m_sender;          // 0x10
};

void hkQueue_enqueue(hkbEventQueue* queue, const hkbEvent* event);

class hkbCharacterOwner
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual int mapEventId(int id);     // 0x20
};

struct hkbBehaviorHolder
{
    char pad00[0xf0];
    hkbCharacterOwner* m_owner;         // 0xf0
};

struct hkbCharacter
{
    char pad00[0x80];
    hkbBehaviorGraph* m_behavior;       // 0x80
    char pad88[0xb8 - 0x88];
    hkbEventQueue* m_eventQueue;        // 0xb8
};

struct hkbContext
{
    hkbCharacter* m_character;          // 0x00
    hkbBehaviorGraph* m_rootBehavior;   // 0x08
    hkbBehaviorHolder* m_behavior;      // 0x10
    char pad18[8];
    hkbEventQueue* m_eventQueue;        // 0x20
};

struct hkbFootIkLeg
{
    char pad00[0x50];
    int m_footIkEventId;                // 0x50
    char pad54[4];
    void* m_payload;                    // 0x58
    char pad60[0x82 - 0x60];
    bool m_isTrackingOff;               // 0x82
    bool m_isTrackingOn;                // 0x83
    char pad84[0x90 - 0x84];
};

class hkbModifier
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void update(const hkbContext& context, float timestep);
    char pad08[0x88 - 0x08];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    virtual void update(const hkbContext& context, float timestep);

    hkbFootIkLeg* m_legsData;           // 0x88
    int m_legsSize;                     // 0x90
};

// src: PC_PDB_2019 0x141ed9080
void hkbFootIkModifier::update(const hkbContext& context, float timestep)
{
    hkbEventQueue* queue = context.m_eventQueue;
    if (!queue)
        queue = context.m_character->m_eventQueue;
    const int numLegs = m_legsSize;
    for (int i = 0; i < numLegs; i++)
    {
        hkbFootIkLeg& leg = m_legsData[i];
        if (leg.m_isTrackingOn && !leg.m_isTrackingOff && leg.m_footIkEventId != -1)
        {
            hkbBehaviorHolder* holder = context.m_behavior;
            hkbCharacterOwner* owner = holder->m_owner;
            hkbBehaviorGraph* root = context.m_rootBehavior;
            if (!root)
                root = context.m_character->m_behavior;
            hkbEvent event;
            hkbNode* sender = root->getNodeTemplate((const hkbNode*)this);
            event.m_id = leg.m_footIkEventId;
            event.m_payload = leg.m_payload;
            event.m_sender = sender;
            if (owner)
                event.m_id = owner->mapEventId(event.m_id);
            hkQueue_enqueue(queue, &event);
        }
    }
}
}   // namespace f4m_141ed9080

// @f4 0x141ed9180
// hkbFootIkModifier::deactivate   hkbfootikmodifier.cpp:171
namespace f4m_141ed9190 {
// src: PC_PDB_2019 0x141ed9190
class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    virtual ~hkaFootPlacementIkSolver();
};

class hkbContext;

class hkbModifier
{
public:
    virtual ~hkbModifier();
    char pad08[0x50];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    struct InternalLegData
    {
        hkVector4 m_groundPosition;                // +0x00
        hkaFootPlacementIkSolver* m_footIkSolver;  // +0x10
    };
    virtual void deactivate(const hkbContext& context);
    char pad58[0x70];
    hkArray<InternalLegData, hkContainerHeapAllocator> m_internalLegData;    // +0xc8
    float m_prevIsFootIkEnabled;                   // +0xd8
    hkBool m_isSetUp;                                // +0xdc
    hkBool m_isGroundPositionValid;                  // +0xdd
};

void hkbFootIkModifier::deactivate(const hkbContext& context)
{
    for (int i = 0; i < m_internalLegData.getSize(); i++)
    {
        if (m_internalLegData[i].m_footIkSolver)
            delete m_internalLegData[i].m_footIkSolver;
        m_internalLegData[i].m_footIkSolver = 0;
        m_internalLegData[i].m_groundPosition.setZero();
    }
    m_isSetUp = false;
    m_prevIsFootIkEnabled = 0.0f;
}
}   // namespace f4m_141ed9190

// @f4 0x141ed9240
// hkbFootIkModifier::isValid   hkbfootikmodifier.cpp:189
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ed9250 {
// src: PC_PDB_2019 0x141ed9250
// hkbFootIkModifier::isValid
#define g_vectorfConstants g_vectorfConstants_f

extern const char DAT_142dd0060[];
extern const char DAT_142dd00d0[];
extern const char DAT_142dd0120[];
extern const char DAT_142dd0180[];
extern const char DAT_142dd01e0[];

class hkbCharacter;

class hkbVariableBindingSet
{
public:
	struct Binding;

	const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbModifier
{
public:
	virtual ~hkbModifier();

	hkUint16 m_memSizeAndFlags;
	hkInt16 m_referenceCount;
	hkbVariableBindingSet* m_variableBindingSet;
	hkArray<void*> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
	hkUlong m_userData;
	hkStringPtr m_name;
	hkInt16 m_id;
	hkInt8 m_cloneState;
	hkInt8 m_type;
	void* m_nodeInfo;
	hkBool m_enable;
	hkBool m_padModifier[3];
};

struct hkbEventProperty
{
	int m_id;
	void* m_payload;
};

class hkbFootIkModifier : public hkbModifier
{
public:
	struct Leg
	{
		hkQsTransformf m_originalAnkleTransformMS;
		hkVector4f m_kneeAxisLS;
		hkVector4f m_footEndLS;
		hkbEventProperty m_ungroundedEvent;
		float m_footPlantedAnkleHeightMS;
		float m_footRaisedAnkleHeightMS;
		float m_maxAnkleHeightMS;
		float m_minAnkleHeightMS;
		float m_maxKneeAngleDegrees;
		float m_minKneeAngleDegrees;
		float m_verticalError;
		hkInt16 m_hipIndex;
		hkInt16 m_kneeIndex;
		hkInt16 m_ankleIndex;
		hkBool m_hitSomething;
		hkBool m_isPlantedMS;
		hkBool m_isOriginalAnkleTransformMSSet;
	};

	struct hkbFootIkGains
	{
		float m_onOffGain;
		float m_groundAscendingGain;
		float m_groundDescendingGain;
		float m_footPlantedGain;
		float m_footRaisedGain;
		float m_footLockingGain;
		float m_ankleRotationGain;
		float m_worldFromModelFeedbackGain;
		float m_errorUpDownBias;
		float m_alignWorldFromModelGain;
		float m_hipOrientationGain;
		float m_maxKneeAngleDifference;
	};

	virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

	hkbFootIkGains m_gains;
	hkArray<Leg> m_legs;
};

bool hkbFootIkModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
	const hkbVariableBindingSet* bindings = m_variableBindingSet;

	for (int i = 0; i < m_legs.getSize(); i++)
	{
		const Leg& leg = m_legs[i];

		char ankleMemberPath[32];
		char kneeMemberPath[32];
		char hipMemberPath[32];
		hkString::sprintf(ankleMemberPath, "legs:%d/ankleIndex", i);
		hkString::sprintf(kneeMemberPath, "legs:%d/kneeIndex", i);
		hkString::sprintf(hipMemberPath, "legs:%d/hipIndex", i);

		const bool ankleSet = leg.m_ankleIndex >= 0 || (bindings && bindings->findBindingByMemberPath(ankleMemberPath));
		const bool kneeSet = leg.m_kneeIndex >= 0 || (bindings && bindings->findBindingByMemberPath(kneeMemberPath));
		const bool hipSet = leg.m_hipIndex >= 0 || (bindings && bindings->findBindingByMemberPath(hipMemberPath));

		if (!ankleSet || !kneeSet || !hipSet)
		{
			errorString = "You must specify the three bones for each leg.";
			return false;
		}

		if (leg.m_ankleIndex >= 0 && leg.m_kneeIndex >= 0 && leg.m_hipIndex >= 0)
		{
			if (leg.m_ankleIndex == leg.m_kneeIndex || leg.m_kneeIndex == leg.m_hipIndex || leg.m_hipIndex == leg.m_ankleIndex)
			{
				errorString = DAT_142dd0060;
				return false;
			}
		}

		if (!leg.m_kneeAxisLS.isNormalized<3>())
		{
			errorString = "The kneeAxisLS must be normalized.";
			return false;
		}

		if (leg.m_minKneeAngleDegrees >= leg.m_maxKneeAngleDegrees)
		{
			errorString = DAT_142dd00d0;
			return false;
		}

		if (!(leg.m_footPlantedAnkleHeightMS >= leg.m_minAnkleHeightMS) || leg.m_footPlantedAnkleHeightMS > leg.m_maxAnkleHeightMS)
		{
			errorString = DAT_142dd0120;
			return false;
		}

		if (!(leg.m_footRaisedAnkleHeightMS >= leg.m_minAnkleHeightMS) || leg.m_footRaisedAnkleHeightMS > leg.m_maxAnkleHeightMS)
		{
			errorString = DAT_142dd0180;
			return false;
		}

		if (leg.m_footPlantedAnkleHeightMS > leg.m_footRaisedAnkleHeightMS)
		{
			errorString = DAT_142dd01e0;
			return false;
		}
	}

	return true;
}
}   // namespace f4m_141ed9250
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ed9510
// hkbFootIkModifier::cloneNode   hkbfootikmodifier.cpp:75
namespace f4m_141ed9520 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbFootIkModifier_ctor(uint64_t, uint64_t);

void hkbFootIkModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  hkbFootIkModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed9520

// @f4 0x141edabf0
// hkbFootIkModifier::alignWorldFromModelUpWithGroundNormal   hkbfootikmodifier.cpp:590
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141edac00 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkbCharacterData {
public:
  char m_pad[0x40];
  hkVector4f m_modelUpMS;
};

class hkbCharacterSetup {
public:
  char m_pad[0x40];
  hkbCharacterData *m_data;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0 };
  __forceinline const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
    const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    hkQsTransformf *p = reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return p;
  }
  __forceinline const hkQsTransformf &getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
  __forceinline hkQsTransformf &accessWorldFromModel() { return *(accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
};

class hkbFootIkModifier {
private:
  void computeGroundNormal(const hkbContext &context, const hkQsTransformf &worldFromModel,
                           const hkVector4f &raycastUp, hkVector4f &groundNormal) throw();
public:
  void alignWorldFromModelUpWithGroundNormal(const hkbContext &context, const hkVector4f &raycastUp,
                                             hkbGeneratorOutput &inOut, float alignWorldFromModelGain);
};

// src: PC_PDB_2019 0x141edac00
void hkbFootIkModifier::alignWorldFromModelUpWithGroundNormal(const hkbContext &context,
                                                              const hkVector4f &raycastUp,
                                                              hkbGeneratorOutput &inOut,
                                                              float alignWorldFromModelGain)
{
  if (alignWorldFromModelGain > 0.0f) {
    const hkQsTransformf &worldFromModel = inOut.getWorldFromModel();
    hkVector4f groundNormal = hkVector4f::getConstant<HK_QUADREAL_0>();
    computeGroundNormal(context, worldFromModel, raycastUp, groundNormal);

    hkVector4f modelUp;
    modelUp.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    modelUp.normalize<3>();

    hkSimdFloat32 eps(0.001f);
    if (!groundNormal.allEqual<3>(modelUp, eps)) {
      hkQuaternionf rot;
      hkQuaternionUtil::_computeShortestRotation(modelUp, groundNormal, rot);
      if (rot.getAngleSr().getReal() > 0.0f) {
        hkVector4f axis;
        rot.getAxis(axis);
        rot.setAxisAngle(axis, rot.getAngleSr().getReal() * alignWorldFromModelGain);
        inOut.accessWorldFromModel().m_rotation.setMul(rot, inOut.getWorldFromModel().m_rotation);
      }
    }
  }
}
}   // namespace f4m_141edac00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141edc6d0
// hkbFootIkModifier::hkbFootIkModifier   hkbfootikmodifier.cpp:67
namespace f4m_141edc6e0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

// src: RTTI.
class hkbModifier : public hkbNode_FUN_1418bb890
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    unsigned char modifierData[0x58 - 0x50];
};

struct hkArrayInternal
{
    hkArrayInternal() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: RTTI.
class hkbFootIkModifier : public hkbModifier
{
public:
    hkbFootIkModifier(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char fields[0xc8 - 0x58];
    hkArrayInternal m_internalLegData;      // 0xc8
    char tail[0xe0 - 0xd8];
};

// src: PC_PDB_2019 0x141edc6e0
hkbFootIkModifier::hkbFootIkModifier(hkFinishLoadedObjectFlag flag) throw()
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0x67;
}
}   // namespace f4m_141edc6e0

// @f4 0x141edc940
// hkArrayUtil::destruct<hkbFootIkModifier::Leg>   hkarrayutil.inl:66
namespace f4m_141edc950 {
// src: PC_PDB_2019 0x141edc950
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141edc950
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_141edc950
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141edc950()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141edc950
{
	char m_pad[0x58];
	RefHolder_141edc950 m_ref;
	char m_tail[0x30];
};

template void hkArrayUtil::destruct<Elem_141edc950>(Elem_141edc950* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141edc950

// @f4 0x141edcac0
// hkbFootIkModifier::Leg::Leg
namespace f4m_141edcad0 {
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbFootIkModifier_Leg_ctor(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    int value6 = apArg2->m50;
    apArg1->m58 = 0;
    apArg1->m50 = value6;
    void* value8 = apArg2->m58;
    if (apArg2->m58 != 0)
    {
        void* value7 = apArg2->m58;
        HkAddReference(apArg2->m58);
        value8 = value7;
    }
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = value8;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = apArg2->m68;
    apArg1->m6c = apArg2->m6c;
    apArg1->m70 = apArg2->m70;
    apArg1->m74 = apArg2->m74;
    apArg1->m78 = apArg2->m78;
    apArg1->m7c = apArg2->m7c;
    apArg1->m7e = apArg2->m7e;
    apArg1->m80 = apArg2->m80;
    apArg1->m82 = apArg2->m82;
    apArg1->m83 = apArg2->m83;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace f4m_141edcad0

// @f4 0x141edcc00
// hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>::~hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141edcc10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141edcc10)

struct hkMemoryAllocator_141edcc10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141edcc10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141edcc10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141edcc10*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141edcc10<Elem_141edcc10>;
}   // namespace f4m_141edcc10

// @f4 0x141edcc60
// hkArray<hkbFootIkModifier::Leg,hkContainerHeapAllocator>::~hkArray<hkbFootIkModifier::Leg,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141edcc70 {
// src: PC_PDB_2019 0x141edcc70
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141edcc70
{
	char m_head[88];
	hkReferencedObject* m_ref;
	char m_tail[48];

	~Elem_141edcc70()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141edcc70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141edcc70, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141edcc70

// @f4 0x141edcd50
// hkbFootIkModifier::operator new   hkbfootikmodifier.h:33
namespace f4m_141edcd60 {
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

void hkbFootIkModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141edcd60

// @f4 0x141edcd80
// hkbFootIkModifier::operator delete   hkbfootikmodifier.h:33
namespace f4m_141edcd90 {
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

void hkbFootIkModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141edcd90

// @f4 0x141edcf40
// hkbFootIkModifier::Leg::operator=
namespace f4m_141edcf50 {
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbFootIkModifier_Leg_op_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    void* value8 = apArg2->m58;
    if (apArg2->m58 != 0)
    {
        void* value7 = apArg2->m58;
        HkAddReference(apArg2->m58);
        value8 = value7;
    }
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = value8;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = apArg2->m68;
    apArg1->m6c = apArg2->m6c;
    apArg1->m70 = apArg2->m70;
    apArg1->m74 = apArg2->m74;
    apArg1->m78 = apArg2->m78;
    apArg1->m7c = apArg2->m7c;
    apArg1->m7e = apArg2->m7e;
    apArg1->m80 = apArg2->m80;
    apArg1->m82 = apArg2->m82;
    apArg1->m83 = apArg2->m83;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace f4m_141edcf50

// @f4 0x141edd0c0
// hkbFootIkModifier::`scalar deleting destructor'
namespace f4m_141edd0d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkModifier_dtor(void* self);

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

hkObj* target_141edd0d0(hkObj* self, uint32_t flags) {
    hkbFootIkModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141edd0d0

// @f4 0x141edd120
// hkArrayBase<hkbFootIkModifier::InternalLegData>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141edd130 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141edd130)

struct hkMemoryAllocator_141edd130 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141edd130 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141edd130 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141edd130& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141edd130<Elem_141edd130>;
}   // namespace f4m_141edd130

// @f4 0x141edd180
// hkArrayBase<hkbFootIkModifier::Leg>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141edd190 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141edd190
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

typedef short hkInt16;

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf   m_originalAnkleTransformMS;
        hkVector4f       m_kneeAxisLS;
        hkVector4f       m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float            m_footPlantedAnkleHeightMS;
        float            m_footRaisedAnkleHeightMS;
        float            m_maxAnkleHeightMS;
        float            m_minAnkleHeightMS;
        float            m_maxKneeAngleDegrees;
        float            m_minKneeAngleDegrees;
        float            m_verticalError;
        float            m_maxAnkleAngleDegrees;
        hkInt16          m_hipIndex;
        hkInt16          m_kneeIndex;
        hkInt16          m_ankleIndex;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           m_isOriginalAnkleTransformMSSet;
    };
};

template void hkArrayBase<hkbFootIkModifier::Leg>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141edd190

// @f4 0x141edd260
// hkArrayBase<hkbFootIkModifier::InternalLegData>::_reserve   hkarray.inl:76
namespace f4m_141edd270 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd270
{
    uint32_t value;
};

struct HashTable_141edd270
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot_141edd270* hkArrayBase_reserve(HashTable_141edd270* table, HashSlot_141edd270* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141edd270

// @f4 0x141edd2b0
// hkArrayBase<hkbFootIkModifier::Leg>::_reserve   hkarray.inl:76
namespace f4m_141edd2c0 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd2c0
{
    uint32_t value;
};

struct HashTable_141edd2c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*, void*, HashTable_141ed2640*, int, int);

HashSlot_141edd2c0* hkArrayBase_reserve_2(HashTable_141edd2c0* table, HashSlot_141edd2c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141ed2640*>(slot), key, reinterpret_cast<HashTable_141ed2640*>(table), capacity, 0x90);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141edd2c0

// @f4 0x141edd300
// hkArrayBase<hkbFootIkModifier::InternalLegData>::_setSize   hkarray.inl:310
namespace f4m_141edd310 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141edd310
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}

    __m128 m_quad;
};

// An hkVector4f constant in the game's data (the default ground position).
extern const hkVector4f DAT_143828470;

class hkaFootPlacementIkSolver;

class hkbFootIkModifier
{
public:
    struct InternalLegData
    {
        InternalLegData() : m_groundPosition(DAT_143828470), m_footIkSolver(0) {}

        hkVector4f                m_groundPosition;
        hkaFootPlacementIkSolver* m_footIkSolver;
    };
};

template void hkArrayBase<hkbFootIkModifier::InternalLegData>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141edd310

// @f4 0x141edd390
// hkArrayBase<hkbFootIkModifier::Leg>::clear   hkarray.inl:90
namespace f4m_141edd3a0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141edd3a0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

typedef short hkInt16;

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf   m_originalAnkleTransformMS;
        hkVector4f       m_kneeAxisLS;
        hkVector4f       m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float            m_footPlantedAnkleHeightMS;
        float            m_footRaisedAnkleHeightMS;
        float            m_maxAnkleHeightMS;
        float            m_minAnkleHeightMS;
        float            m_maxKneeAngleDegrees;
        float            m_minKneeAngleDegrees;
        float            m_verticalError;
        float            m_maxAnkleAngleDegrees;
        hkInt16          m_hipIndex;
        hkInt16          m_kneeIndex;
        hkInt16          m_ankleIndex;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           m_isOriginalAnkleTransformMSSet;
    };
};

template void hkArrayBase<hkbFootIkModifier::Leg>::clear();
}   // namespace f4m_141edd3a0

// @f4 0x141edd450
// hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141edd460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141edd460)

struct hkMemoryAllocator_141edd460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141edd460 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141edd460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141edd460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141edd460<Elem_141edd460>;
}   // namespace f4m_141edd460

// @f4 0x141edd4b0
// hkArray<hkbFootIkModifier::Leg,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141edd4c0 {
// src: PC_PDB_2019 0x141edd4c0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_141edd4c0
{
	char m_head[88];
	hkReferencedObject* m_ref;
	char m_tail[48];

	~Elem_141edd4c0()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141edd4c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141edd4c0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141edd4c0

// @f4 0x141edd580
// hkArrayBase<hkbFootIkModifier::Leg>::copy   hkarray.inl:99
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141edd590 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141edd590

struct hkbEventPayload : hkReferencedObject
{
};

struct hkbEventProperty
{
    int m_id;
    int m_reserved;
    hkbEventPayload* m_payload;

    __forceinline void operator=(const hkbEventProperty& other)
    {
        m_id = other.m_id;
        hkbEventPayload* newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

namespace hkbFootIkModifier
{
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees;
        float m_minKneeAngleDegrees;
        float m_verticalError;
        short m_hipIndex;
        short m_kneeIndex;
        short m_ankleIndex;
        char m_hitSomething;
        char m_isPlantedMS;
        char m_isOriginalAnkleTransformMSSet;
    };
}

void hkArrayBase_copy(hkbFootIkModifier::Leg* dst, const hkbFootIkModifier::Leg* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_141edd590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141edd890
// hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141edd8a0 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern __m128 DAT_143828470;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkbFootIkModifier
{
struct InternalLegData
{
    __m128 m_values;
    unsigned __int64 m_zero;
    unsigned __int64 m_pad;

    InternalLegData()
    {
        _mm_store_ps(reinterpret_cast<float*>(this), DAT_143828470);
        m_zero = 0;
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141edd8a0
template <>
void hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbFootIkModifier::InternalLegData));
    }
    int count = size - m_size;
    hkbFootIkModifier::InternalLegData* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbFootIkModifier::InternalLegData();
    }
    m_size = size;
}
}   // namespace f4m_141edd8a0
