#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f777a0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_141f777b0 {
extern __m128 hkMath_hkSse_floatThree;
extern __m128 hkMath_hkSse_floatHalf;

__m128 hkMath_quadReciprocalSquareRoot(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(hkMath_hkSse_floatThree, he);
    __m128 scaledE = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141f777b0

// @f4 0x141f777d0
// BSLookAtModifierBoneData::BSLookAtModifierBoneData   bslookatmodifierbonedata.cpp:52
namespace f4m_141f777e0 {
// src: PC_PDB_2019 0x141f777e0
// BSLookAtModifierBoneData::BSLookAtModifierBoneData()
// Default state of one bone entry of the look-at modifier: forward/up axes in
// local space, per-axis color coding, symmetric angle limits, gains and the
// three identity reference transforms (default, custom, current).


typedef unsigned char hkBool;

// Identity rotation and unit scale shared by the Havok math library: the two
// constant vectors the modifier's reference transforms start from.
extern const __m128 DAT_143828650;   // (0, 0, 0, 1)
extern const __m128 DAT_143828480;   // (1, 1, 1, 1)

struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;

    hkVector4f() {}

    hkVector4f(float x, float y, float z, float w)
    {
        m_quad = _mm_set_ps(w, z, y, x);
    }

    void set(float x, float y, float z, float w)
    {
        m_quad = _mm_set_ps(w, z, y, x);
    }

    void setZero()
    {
        m_quad = _mm_setzero_ps();
    }

    void setIdentityRotation()
    {
        m_quad = DAT_143828650;
    }

    void setOnes()
    {
        m_quad = DAT_143828480;
    }
};

typedef hkVector4f hkQuaternionf;

struct __declspec(align(16)) hkQsTransformf
{
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    void setIdentity()
    {
        m_translation.setZero();
        m_rotation.setIdentityRotation();
        m_scale.setOnes();
    }
};

enum AXIS_COLOR
{
    AXIS_COLOR_RED = 1,
    AXIS_COLOR_GREEN = 2,
    AXIS_COLOR_BLUE = 3
};

class BSLookAtModifierBoneData
{
public:
    BSLookAtModifierBoneData();

    short m_index;                            // 0x000
    hkVector4f m_fwdAxisLS;                   // 0x010
    hkVector4f m_upAxisLS;                    // 0x020
    hkBool m_specifyAxesByColor;              // 0x030
    signed char m_forwardAxisColor;           // 0x031
    signed char m_upAxisColor;                // 0x032
    float m_limitAngleDegrees;                // 0x034
    float m_limitAngleDegreesLeft;            // 0x038
    float m_limitAngleDegreesRight;           // 0x03c
    float m_limitAngleDegreesUp;              // 0x040
    float m_limitAngleDegreesDown;            // 0x044
    float m_onGain;                           // 0x048
    float m_offGain;                          // 0x04c
    float m_onLeadIn;                         // 0x050
    float m_offLeadIn;                        // 0x054
    hkBool m_rotateAboutAxes;                 // 0x058
    hkBool m_enabled;                         // 0x059
    hkBool m_drawDebugInfo;                   // 0x05a
    hkVector4f m_axisFwdLS;                   // 0x060
    hkVector4f m_axisUpLS;                    // 0x070
    hkVector4f m_axisSideLS;                  // 0x080
    hkVector4f m_currentFwdAxisLS;            // 0x090
    hkQuaternionf m_currentRotMS;             // 0x0a0
    float m_currentGain;                      // 0x0b0
    hkQsTransformf m_defaultRefTransformMS;   // 0x0c0
    hkQsTransformf m_defaultRefTransformLS;   // 0x0f0
    float m_defaultOffsetFwd;                 // 0x120
    float m_defaultOffsetVert;                // 0x124
    hkQsTransformf m_customRefTransformMS;    // 0x130
    hkQsTransformf m_customRefTransformLS;    // 0x160
    float m_customOffsetFwd;                  // 0x190
    float m_customOffsetVert;                 // 0x194
    hkQsTransformf m_currentRefTransformMS;   // 0x1a0
    hkQsTransformf m_currentRefTransformLS;   // 0x1d0
    float m_currentOffsetFwd;                 // 0x200
    float m_currentOffsetVert;                // 0x204
};

BSLookAtModifierBoneData::BSLookAtModifierBoneData()
    : m_index(-1)
    , m_fwdAxisLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_upAxisLS(0.0f, 0.0f, 1.0f, 0.0f)
    , m_specifyAxesByColor(0)
    , m_forwardAxisColor(AXIS_COLOR_RED)
    , m_upAxisColor(AXIS_COLOR_GREEN)
    , m_limitAngleDegrees(180.0f)
    , m_limitAngleDegreesLeft(180.0f)
    , m_limitAngleDegreesRight(180.0f)
    , m_limitAngleDegreesUp(90.0f)
    , m_limitAngleDegreesDown(90.0f)
    , m_onGain(0.05f)
    , m_offGain(0.05f)
    , m_onLeadIn(1.0f)
    , m_offLeadIn(1.0f)
    , m_rotateAboutAxes(1)
    , m_enabled(1)
    , m_drawDebugInfo(0)
    , m_axisFwdLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_axisUpLS(0.0f, 0.0f, 1.0f, 0.0f)
    , m_axisSideLS(1.0f, 0.0f, 0.0f, 0.0f)
    , m_currentFwdAxisLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_currentGain(0.0f)
{
    m_defaultRefTransformMS.setIdentity();
    m_defaultRefTransformLS.setIdentity();
    m_defaultOffsetFwd = 0.0f;
    m_defaultOffsetVert = 0.0f;
    m_customRefTransformMS.setIdentity();
    m_customRefTransformLS.setIdentity();
    m_customOffsetFwd = 0.0f;
    m_customOffsetVert = 0.0f;
    m_currentRefTransformMS.setIdentity();
    m_currentRefTransformLS.setIdentity();
    m_currentOffsetFwd = 0.0f;
    m_currentOffsetVert = 0.0f;
}
}   // namespace f4m_141f777e0

// @f4 0x141f77960
// BSLookAtModifierBoneData::BSLookAtModifierBoneData   bslookatmodifierbonedata.cpp:75
namespace f4m_141f77970 {
extern __m128 DAT_142c4c7e0;
extern __m128 DAT_142c66a90;
extern __m128 DAT_142c68f30;
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

struct BSLookAtModifierBoneData
{
    uint8_t pad0[0x60];
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    uint8_t pada0[0x10];
    float m_currentGain;
    uint8_t padb4[0xc];
    hkQsTransformf m_defaultRefTransformMS;
    hkQsTransformf m_defaultRefTransformLS;
    float m_defaultOffsetFwd;
    float m_defaultOffsetVert;
    uint8_t pad128[0x8];
    hkQsTransformf m_customRefTransformMS;
    hkQsTransformf m_customRefTransformLS;
    float m_customOffsetFwd;
    float m_customOffsetVert;
    uint8_t pad198[0x8];
    hkQsTransformf m_currentRefTransformMS;
    hkQsTransformf m_currentRefTransformLS;
    float m_currentOffsetFwd;
    float m_currentOffsetVert;
    uint8_t pad208[0x8];
};

static inline void setIdentity(hkQsTransformf& transform)
{
    transform.m_translation.m_quad = _mm_setzero_ps();
    transform.m_rotation.m_vec.m_quad = DAT_143828650;
    transform.m_scale.m_quad = DAT_143828480;
}

BSLookAtModifierBoneData* BSLookAtModifierBoneData_ctor(BSLookAtModifierBoneData* apArg1)
{
    hkVector4f fwd(DAT_142c4c7e0);
    hkVector4f up(DAT_142c66a90);
    hkVector4f side(DAT_142c68f30);

    apArg1->m_axisFwdLS = fwd;
    apArg1->m_axisUpLS = up;
    apArg1->m_axisSideLS = side;
    (&apArg1->m_currentFwdAxisLS)[0] = fwd;
    apArg1->m_currentGain = 0.0f;

    setIdentity(apArg1->m_defaultRefTransformMS);
    setIdentity(apArg1->m_defaultRefTransformLS);
    apArg1->m_defaultOffsetFwd = 0.0f;
    apArg1->m_defaultOffsetVert = 0.0f;

    setIdentity(apArg1->m_customRefTransformMS);
    setIdentity(apArg1->m_customRefTransformLS);
    apArg1->m_customOffsetFwd = 0.0f;
    apArg1->m_customOffsetVert = 0.0f;

    setIdentity(apArg1->m_currentRefTransformMS);
    setIdentity(apArg1->m_currentRefTransformLS);
    apArg1->m_currentOffsetFwd = 0.0f;
    apArg1->m_currentOffsetVert = 0.0f;

    return apArg1;
}
}   // namespace f4m_141f77970

// @f4 0x141f77a90
// BSLookAtModifierBoneData::Init   bslookatmodifierbonedata.cpp:81
namespace f4m_141f77aa0 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_f

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};
struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS, m_upAxisLS;
    bool m_specifyAxesByColor;
    signed char m_forwardAxisColor, m_upAxisColor;
    float m_limitAngleDegrees, m_limitAngleDegreesLeft, m_limitAngleDegreesRight, m_limitAngleDegreesUp, m_limitAngleDegreesDown;
    float m_onGain, m_offGain, m_onLeadIn, m_offLeadIn;
    bool m_rotateAboutAxes, m_enabled, m_drawDebugInfo;
    hkVector4f m_axisFwdLS, m_axisUpLS, m_axisSideLS, m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
    hkQsTransformf m_defaultRefTransformMS, m_defaultRefTransformLS;
    float m_defaultOffsetFwd, m_defaultOffsetVert;
    hkQsTransformf m_customRefTransformMS, m_customRefTransformLS;
    float m_customOffsetFwd, m_customOffsetVert;
    hkQsTransformf m_currentRefTransformMS, m_currentRefTransformLS;
    float m_currentOffsetFwd, m_currentOffsetVert;
    void Init(const hkaSkeleton& arSkeletonC);
    void Reset();
};
extern void BSLookAtModifierUtils_ComputeRefPoseBoneModelSpaceTransform(const hkaSkeleton&, const BSLookAtModifierBoneData&, hkQsTransformf&);

// src: PC_PDB_2019 0x141f77aa0
void BSLookAtModifierBoneData::Init(const hkaSkeleton& arSkeletonC) {
    m_customRefTransformMS = hkQsTransformf::getIdentity();
    m_customRefTransformLS = m_customRefTransformMS;
    m_defaultRefTransformLS = arSkeletonC.m_referencePose[m_index];
    BSLookAtModifierUtils_ComputeRefPoseBoneModelSpaceTransform(arSkeletonC, *this, m_defaultRefTransformMS);
    m_currentRefTransformLS = m_defaultRefTransformLS;
    m_currentRefTransformMS = m_defaultRefTransformMS;
    if (m_specifyAxesByColor) {
        hkRotationf rot;
        rot.setIdentity();
        m_axisFwdLS = rot.getColumn(m_forwardAxisColor);
        m_axisUpLS = rot.getColumn(m_upAxisColor);
    } else {
        m_axisFwdLS = m_fwdAxisLS;
        m_axisUpLS = m_upAxisLS;
    }
    m_axisFwdLS.normalize<3>();
    m_axisUpLS.normalize<3>();
    m_axisSideLS.setCross(m_axisFwdLS, m_axisUpLS);
    m_axisSideLS.normalize<3>();
    Reset();
}
}   // namespace f4m_141f77aa0

// @f4 0x141f77d40
// BSLookAtModifierBoneData::Reset   bslookatmodifierbonedata.cpp:123
namespace f4m_141f77d50 {
// (0, 0, 0, 1)
extern const __m128 DAT_143828650;

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void setIdentity() { m_vec.m_quad = DAT_143828650; }

    hkVector4f m_vec;
};

struct BSLookAtModifierBoneData
{
    void Reset();

    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    bool m_specifyAxesByColor;
    int8_t m_forwardAxisColor;
    int8_t m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    bool m_rotateAboutAxes;
    bool m_enabled;
    bool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
};

// src: PC_PDB_2019 0x141f77d50
void BSLookAtModifierBoneData::Reset()
{
    m_currentGain = 0.0f;
    m_currentFwdAxisLS = m_axisFwdLS;
    m_currentRotMS.setIdentity();
}
}   // namespace f4m_141f77d50
