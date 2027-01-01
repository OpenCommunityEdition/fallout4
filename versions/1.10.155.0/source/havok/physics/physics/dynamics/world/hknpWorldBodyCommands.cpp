#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include "hknpSolverInfo.h"
#include <algorithm>

// @f4 0x1414b2b10
// hkMath::quadAsin   hkssemathfuncs.inl:1831
namespace f4m_1414b2b20 {
// src: PC_PDB_2019 0x1414b2b20 (hkMath::quadAsin, a copy inlined into hknpWorldBodyCommands.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_f;   // linearLimit
extern const __m128 coeff4_f;   // coeff4
extern const __m128 coeff3_f;   // coeff3
extern const __m128 coeff2_f;   // coeff2
extern const __m128 coeff1_f;   // coeff1
extern const __m128 coeff0_f;   // coeff0

namespace hkMath
{
    __m128 quadAsin_1414b2b20(__m128 xx);
}

__m128 hkMath::quadAsin_1414b2b20(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_f);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_f, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_f), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_f), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace f4m_1414b2b20

// @f4 0x1414b2c10
// hkMath::asin   hkssemathfuncs.inl:2138
namespace f4m_1414b2c20 {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_f;
extern const __m128 coeff4_f;
extern const __m128 coeff3_f;
extern const __m128 coeff2_f;
extern const __m128 coeff1_f;
extern const __m128 coeff0_f;

// hkMath::asin  // src: PC_PDB_2019 0x1414b2c20
float hkMath_asin(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, rr);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, rr);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_f);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);

    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_f, z);
    zz = _mm_add_ps(coeff3_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_f, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_f, zz);
    zz = _mm_mul_ps(zz, z);

    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);

    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_cvtss_f32(_mm_xor_ps(zz, sign));
}
}   // namespace f4m_1414b2c20

// @f4 0x1414b2d20
// hknpWorld::getBodyAabb   hknpworldbodycommands.cpp:77
namespace f4m_1414b2d30 {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    uint64_t unk00;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

struct hknpBody {
    hkVector4 unk00;
    hkVector4 unk10;
    hkVector4 unk20;
    hkVector4 unk30;
    hkVector4 unk40;
    hkAabb16 m_aabb;
    __m128 unk60;
    __m128 unk70;
    __m128 unk80;
};

struct hknpBodyManager {
    uint64_t unk00; uint64_t unk08;
    hknpBody* m_bodies;
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.value()]; }
};

class hkIntSpaceUtil {
public:
    hkVector4 m_bitOffsetLow;
    hkVector4 m_bitOffsetHigh;
    hkVector4 m_bitScale;
    hkVector4 m_bitScaleInv;
    hkAabb m_aabb;
    void restoreAabb(const hkAabb16& aabbIn, hkAabb& aabbOut) const {
        hkIntVector zero; zero.setZero();
        hkIntVector iv; iv.load<4>((const hkUint32*)&aabbIn);
        hkIntVector lo; lo.setCombineHead16To32(zero, iv);
        hkIntVector hi; hi.setCombineTail16To32(zero, iv);
        hkVector4 fmin; lo.convertS32ToF32(fmin);
        hkVector4 fmax; hi.convertS32ToF32(fmax);
        fmin.mul(m_bitScaleInv);
        fmax.mul(m_bitScaleInv);
        fmin.sub(m_bitOffsetLow);
        fmax.sub(m_bitOffsetLow);
        aabbOut.m_min = fmin;
        aabbOut.m_max = fmax;
    }
};

struct hknpReadAccessScope {
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld {
public:
    void* vtbl00;
    uint64_t unk08;
    hknpBodyManager m_bodyManager;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0;
    uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120;
    uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t unk168; uint64_t unk170; uint64_t unk178;
    hkIntSpaceUtil m_intSpaceUtil;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8;
    uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318;
    uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398;
    uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8;
    uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458;
    uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498;
    uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8;
    uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518;
    uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558;
    uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8;
    uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618;
    uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658;
    uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x1414b2d30
void hknpWorld::getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const {
    hknpReadAccessScope scope(m_threadSafetyCheck);
    const hknpBody& body = m_bodyManager.getBody(bodyId);
    m_intSpaceUtil.restoreAabb(body.m_aabb, aabbOut);
}
}   // namespace f4m_1414b2d30

// @f4 0x1414b3810
// hknpWorld::setBodyLinearVelocity   hknpworldbodycommands.cpp:870
namespace f4m_1414b3820 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b3820
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b3820
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b3820
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpBodyId m_motionId;     // 0x68
	char m_unknown06c[0x24];
};

// src: PC_PDB_2019 0x1414b3820
class hknpMotion
{
	public:
		char m_unknown000[0x40];
		hkVector4f m_linearVelocity;   // 0x40
		char m_unknown050[0x30];
};

// src: PC_PDB_2019 0x1414b3820
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b3820
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b3820
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b3820
		void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b3820
void hknpWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f velocityChange;
		velocityChange.setSub(linearVelocity, motion.m_linearVelocity);
		velocityChange.setAbs(velocityChange);

		if ( !velocityChange.lessEqual(hkVector4f::getConstant<HK_QUADREAL_EPS>()).allAreSet(hkVector4ComparisonMask::MASK_XYZ) )
		{
			if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
				activateBody(bodyId);

			motion.m_linearVelocity.setXYZ_0(linearVelocity);
			hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
			m_signals.m_bodyChanged.fire(this, bodyId);
		}
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b3820

// @f4 0x1414b3b30
// hknpWorld::setBodyVelocity   hknpworldbodycommands.cpp:801
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414b3b40 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    DYNAMIC = 2,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (static_cast<unsigned char>(selected) &
            static_cast<unsigned char>(selected)) != 0;
  }
  char collisionState[0x24];
  int m_motionId;
  char motionState[0x24];
};
static __forceinline void addQuaternionAxisTerm(hkVector4f &result,
                                                hkVector4f axis,
                                                const hkVector4f &direction) {
  result.addMul(axis, axis.dot<3>(direction));
}
class hknpMotion {
public:
  hkVector4f m_centerOfMass;
  hkQuaternionf m_orientation;
  char massProperties[32];
  hkVector4f m_linearVelocity, m_angularVelocity;
  char motionState[32];
  void setAngularVelocity(const hkVector4f &angularVelocity) {
    const hkQuaternionf &orientation = m_orientation;
    const hkVector4f &imag = orientation.getImag();
    hkVector4f result, cross;
    hkSimdFloat32 real = imag.getComponent<3>();
    result.setMul(angularVelocity,
                  real * real -
                      hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    addQuaternionAxisTerm(result, imag, angularVelocity);
    cross.setCross(angularVelocity, imag);
    result.addMul(cross, real);
    m_angularVelocity.setAdd(result, result);
  }
  hkVector4f getAngularVelocity() const {
    hkVector4f velocity;
    velocity._setRotatedDir(m_orientation, m_angularVelocity);
    return velocity;
  }
};
class hknpWorld {
public:
  char worldState[0x20];
  hknpBody *m_bodies;
  char bodyManager[0xb8];
  hknpMotion *m_motions;
  char motionManager[0x450];
  char m_bodyVelocityChanged[0x158];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void activateBody(hknpBodyId);
  void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
};
extern void hknpWorld_updateBodyAabbOfAcceleratedMotion_f(hknpWorld *, hknpBodyId, const hknpMotion &);
extern void hkSignal2_fire(void *, hknpWorld *, hknpBodyId);

// src: PC_PDB_2019 0x1414b3b40
void hknpWorld::setBodyVelocity(hknpBodyId bodyId,
                                const hkVector4f &linearVelocity,
                                const hkVector4f &angularVelocity) {
  m_threadSafetyCheck.acquireWriteAccess();
  m_threadSafetyCheck.acquireReadAccess();
  m_threadSafetyCheck.releaseReadAccess();
  m_threadSafetyCheck.acquireReadAccess();
  const hknpBody &body = m_bodies[static_cast<int>(bodyId.value())];
  m_threadSafetyCheck.releaseReadAccess();
  if (body.m_flags.get() & hknpBody::DYNAMIC) {
    int motionId = body.m_motionId;
    m_threadSafetyCheck.acquireWriteAccess();
    hknpMotion &motion = m_motions[motionId];
    m_threadSafetyCheck.releaseWriteAccess();
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (!linearVelocity.allEqual<3>(motion.m_linearVelocity, epsilon) ||
        !angularVelocity.allEqual<3>(motion.getAngularVelocity(), epsilon)) {
      if (!body.testFlags(hknpBody::ACTIVE_OR_STATIC))
        activateBody(bodyId);
      motion.m_linearVelocity.setXYZ_0(linearVelocity);
      motion.setAngularVelocity(angularVelocity);
      hknpWorld_updateBodyAabbOfAcceleratedMotion_f(this, bodyId, motion);
      hkSignal2_fire(m_bodyVelocityChanged, this, bodyId);
    }
  }
  m_threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b3b40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b3d60
// hknpWorld::setBodyVelocityAt   hknpworldbodycommands.cpp:1174
namespace f4m_1414b3d70 {
struct hknpBodyId
{
    int value;
};

struct hknpThreadSafetyCheck
{
    unsigned char data;
};

struct hknpBody
{
    uint8_t pad0[0x40];
    int flags;
    uint8_t pad44[0x24];
    int motionId;
};

struct hknpMotion
{
    unsigned char data;
};

struct hknpWorld
{
    unsigned char pad0[0x20];
    hknpBody* bodies;
    unsigned char pad28[0xb8];
    hknpMotion* motions;
    unsigned char pade8[0x450];
    unsigned char signal;
    unsigned char pad539[0x157];
    hknpThreadSafetyCheck threadSafetyCheck;
};

extern "C" void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check);
extern "C" void hknpWorld_activateBody(hknpWorld* world, hknpBodyId bodyId);
extern "C" void hknpWorld_updateBodyAabbOfAcceleratedMotion_f(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);
extern "C" void hkSignal2_fire(void* signal, hknpWorld* world, hknpBodyId bodyId);
extern "C" void hknpMotion_setPointVelocity(hknpMotion* motion, const void* velocity, const void* position);

void hknpWorld_setBodyVelocityAt(hknpWorld* world, hknpBodyId bodyId, const void* velocity, const void* position)
{
    hknpThreadSafetyCheck* check = &world->threadSafetyCheck;
    hknpThreadSafetyCheck_acquireWriteAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    hknpThreadSafetyCheck_releaseReadAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    __int64 index = bodyId.value;
    hknpBody* body = (hknpBody*)((__int64)world->bodies + ((index + index * 8) << 4));
    hknpThreadSafetyCheck_releaseReadAccess(check);
    int flags = (&body->flags)[0];
    if ((flags & 2) != 0)
    {
        uint32_t activateFlags = flags & 9;
        if (0 == activateFlags)
        {
            hknpWorld_activateBody(world, bodyId);
        }
        __int64 motionIndex = body->motionId;
        hknpThreadSafetyCheck_acquireWriteAccess(check);
        hknpMotion* motion = (hknpMotion*)((__int64)world->motions + (motionIndex << 7));
        hknpThreadSafetyCheck_releaseWriteAccess(check);
        hknpMotion_setPointVelocity(motion, velocity, position);
        hknpWorld_updateBodyAabbOfAcceleratedMotion_f(world, bodyId, *motion);
        hkSignal2_fire(&world->signal, world, bodyId);
    }
    hknpThreadSafetyCheck_releaseWriteAccess(check);
}
}   // namespace f4m_1414b3d70

// @f4 0x1414b3e50
// hknpWorld::applyBodyLinearImpulse   hknpworldbodycommands.cpp:1096
namespace f4m_1414b3e60 {
struct Tag {};
struct Object;
struct Object2;
struct Object3;

struct hknpBodyId
{
    int value;
};

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0xb8];
    void* me0;
    uint8_t pade8[0x450];
    uint8_t m538;
    uint8_t pad539[0x157];
    unsigned char m690;
};

struct Object2
{
    uint8_t pad0[0x40];
    int32_t m40;
    uint8_t pad44[0x24];
    int m68;
};

struct Object3
{
    uint8_t pad0[0x20];
    double m20;
    uint8_t pad28[0x18];
    __m128 m40;
};

void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void* hknpThreadSafetyCheck_releaseReadAccess(void*);
void* hknpThreadSafetyCheck_acquireWriteAccess(void*);
void* hknpThreadSafetyCheck_releaseWriteAccess(void*);
void* hknpWorld_updateBodyAabbOfAcceleratedMotion_f(Object*, hknpBodyId, const Object3&);
void* hkSignal2_fire(void*, Object*, hknpBodyId);
void* hknpWorld_activateBody(Object*, hknpBodyId);

void hknpWorld_applyBodyLinearImpulse(Object* apArg1, hknpBodyId bodyId, const void* apArg3, Tag)
{
    unsigned char* check = &apArg1->m690;
    hknpThreadSafetyCheck_acquireWriteAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    hknpThreadSafetyCheck_releaseReadAccess(check);
    hknpThreadSafetyCheck_acquireReadAccess(check);
    Object2* value5 = (Object2*)((uint8_t*)apArg1->m20 + (int64_t)bodyId.value * 144);
    hknpThreadSafetyCheck_releaseReadAccess(check);
    if (((&value5->m40)[0] & 2) != 0)
    {
        if (0 == (value5->m40 & 9u))
        {
            hknpWorld_activateBody(apArg1, bodyId);
        }
        auto t1 = (&value5->m68)[0];
        hknpThreadSafetyCheck_acquireWriteAccess(check);
        __int64 value8 = (__int64)t1;
        auto t3 = (uint8_t*)apArg1->me0;
        Object3* value10 = (Object3*)(t3 + (value8 << 7));
        hknpThreadSafetyCheck_releaseWriteAccess(check);
        __m128i xmm0 = _mm_castpd_si128(_mm_load_sd(&value10->m20));
        __m128i xmm1 = _mm_setzero_si128();
        xmm1 = _mm_unpacklo_epi16(xmm1, xmm0);
        __m128 result = _mm_castsi128_ps(xmm1);
        result = _mm_shuffle_ps(result, result, 0xff);
        result = _mm_mul_ps(result, *(__m128*)apArg3);
        result = _mm_add_ps(result, value10->m40);
        value10->m40 = result;
        hknpWorld_updateBodyAabbOfAcceleratedMotion_f(apArg1, bodyId, *value10);
        hkSignal2_fire(&apArg1->m538, apArg1, bodyId);
    }
    hknpThreadSafetyCheck_releaseWriteAccess(check);
}
}   // namespace f4m_1414b3e60

// @f4 0x1414b3f50
// hknpWorld::applyBodyAngularImpulse   hknpworldbodycommands.cpp:1122
namespace f4m_1414b3f60 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b3f60
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b3f60
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpBodyId m_motionId;     // 0x68
	char m_unknown06c[0x24];
};

// src: reasoned: fields at the offsets the body commands read
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		char m_unknown028[0x18];
		hkVector4f m_linearVelocity;              // 0x40
		hkVector4f m_angularVelocity;             // 0x50
		char m_unknown060[0x20];
};

// src: PC_PDB_2019 0x1414b3f60
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b3f60
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b3f60
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b3f60
		void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b3f60
void hknpWorld::applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse turns into a world-space angular velocity change.
		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, angularImpulse);
		angularVelocityChange.mul(inverseInertia);
		motion.m_angularVelocity.add(angularVelocityChange);

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b3f60

// @f4 0x1414b40d0
// hknpWorld::applyBodyImpulseAt   hknpworldbodycommands.cpp:1148
namespace f4m_1414b40e0 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b40e0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpMotionId m_motionId;   // 0x68
	char m_unknown06c[0x24];
};

// src: reasoned: fields at the offsets the body commands read
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		char m_unknown028[0x18];
		hkVector4f m_linearVelocity;              // 0x40
		hkVector4f m_angularVelocity;             // 0x50
		char m_unknown060[0x20];
};

// src: PC_PDB_2019 0x1414b40e0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b40e0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b40e0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b40e0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b40e0
		void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b40e0
void hknpWorld::applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpMotionId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse applied away from the centre of mass changes the linear and
		// the angular velocity of the motion.
		// Q14: the unit keeps its own copy of the impulse and reads the parameter once.
		hkVector4f const appliedImpulse = impulse;

		hkVector4f relativePosition;
		relativePosition.setSub(position, motion.m_centerOfMassAndMassFactor);

		hkVector4f torque;
		torque.setCross(relativePosition, appliedImpulse);

		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, torque);
		angularVelocityChange.mul(inverseInertia);
		angularVelocityChange.add(motion.m_angularVelocity);

		hkVector4f linearVelocityChange;
		linearVelocityChange.setMul(impulse, inverseInertia.getComponent<3>());
		linearVelocityChange.add(motion.m_linearVelocity);

		linearVelocityChange.zeroComponent<3>();
		motion.m_linearVelocity = linearVelocityChange;

		angularVelocityChange.zeroComponent<3>();
		motion.m_angularVelocity = angularVelocityChange;

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b40e0

// @f4 0x1414b4fa0
// hknpWorld::setBodyCenterOfMass   hknpworldbodycommands.cpp:1200
namespace f4m_1414b4fb0 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b4fb0
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		char m_unknown010[0x70];
};

// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;             // 0x00
	unsigned int m_flags;                 // 0x40
	char m_unknown044[0x20];
	hknpBodyId m_nextAttachedBodyId;      // 0x64
	hknpBodyId m_motionId;                // 0x68
	char m_unknown06c[0x24];

	void setBodyToMotionTranslation(const hkVector4f& translation);
	void updateComCenteredBoundingRadius(const hknpMotion& motion);
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b4fb0
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b4fb0
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b4fb0
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b4fb0
		void setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b4fb0
void hknpWorld::setBodyCenterOfMass(hknpBodyId bodyId, const hkVector4f& centerOfMass)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		motion.m_centerOfMassAndMassFactor.setXYZ(centerOfMass);

		hknpBodyId attachedId = bodyId;
		do
		{
			hknpBody& attachedBody = m_bodyManager.m_bodies[attachedId.m_value];

			hkVector4f translationDelta;
			translationDelta.setSub(motion.m_centerOfMassAndMassFactor, attachedBody.m_transform.getTranslation());

			// The body rotation's columns turn into the rows of the inverse rotation.
			hkVector4f rotationRow0, rotationRow1, rotationRow2;
			rotationRow0 = attachedBody.m_transform.getRotation().getColumn<0>();
			rotationRow1 = attachedBody.m_transform.getRotation().getColumn<1>();
			rotationRow2 = attachedBody.m_transform.getRotation().getColumn<2>();
			{
				const hkQuadFloat32 tempLow = _mm_unpacklo_ps(rotationRow0.m_quad, rotationRow1.m_quad);
				const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(rotationRow0.m_quad, rotationRow1.m_quad), rotationRow2.m_quad, 0xE4);
				rotationRow0.m_quad = _mm_movelh_ps(tempLow, rotationRow2.m_quad);
				rotationRow1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(rotationRow0.m_quad, tempLow), rotationRow2.m_quad, 0xD4);
				rotationRow2.m_quad = tempHigh;
			}

			hkVector4f xb, yb, zb;
			xb.setBroadcast<0>(translationDelta);
			yb.setBroadcast<1>(translationDelta);
			zb.setBroadcast<2>(translationDelta);

			hkVector4f centerOfMassLocal;
			// Centre of mass in body space: the offset from the body's origin, rotated back.
			centerOfMassLocal.setMul(xb, rotationRow0);
			centerOfMassLocal.addMul(yb, rotationRow1);
			centerOfMassLocal.addMul(zb, rotationRow2);
			attachedBody.setBodyToMotionTranslation(centerOfMassLocal);
			attachedBody.updateComCenteredBoundingRadius(motion);
			attachedId = attachedBody.m_nextAttachedBodyId;
		}
		while ( attachedId.m_value != bodyId.m_value );

		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b4fb0

// @f4 0x1414b7040
// hknpWorld_updateBodyAabbOfAcceleratedMotion   hknpworldbodycommands.cpp:27
namespace f4m_1414b7050 {
struct hknpBodyId1414b7050 {
    uint32_t value;
};

struct hknpMotion1414b7050 {
    uint8_t data[128];
};

struct hknpBody1414b7050 {
    uint8_t pad00[0x64];
    int32_t nextBodyId;
    uint8_t pad68[0x0a];
    uint8_t qualityIndex;
    uint8_t pad73[0x1d];
};

struct hknpWorld1414b7050 {
    uint8_t pad00[0x20];
    hknpBody1414b7050* bodies;
    uint8_t pad28[0x158];
    uint8_t field180;
    uint8_t pad181[0x5f];
    uint8_t field1e0;
    uint8_t pad1e1[0x14f];
    uint8_t field330;
    uint8_t pad331[0x2a7];
    void* qualityTable;
    uint8_t pad5e0[0xb0];
    uint8_t field690;
    uint8_t pad691[0x14f];
};

void hknpThreadSafetyCheck_acquireReadAccess(void* state, int32_t index, void* arg);
void hknpThreadSafetyCheck_releaseReadAccess(void* state);
void hknpMotionUtil_calcSweptBodyAabb(hknpBody1414b7050* body, hknpMotion1414b7050 const* motion, void* quality, void* tolerance, void* solverInfo, void* intSpaceUtil);

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld1414b7050* world, hknpBodyId1414b7050 bodyId, hknpMotion1414b7050 const& motion)
{
    hknpThreadSafetyCheck_acquireReadAccess(&world->field690, (int32_t)bodyId.value, (void*)&motion);
    void* qualityTable = world->qualityTable;
    hknpThreadSafetyCheck_releaseReadAccess(&world->field690);

    int32_t current = (int32_t)bodyId.value;
    do {
        hknpBody1414b7050* body = &world->bodies[current];
        hknpMotionUtil_calcSweptBodyAabb(body, &motion, (uint8_t*)qualityTable + ((uint64_t)body->qualityIndex + 2) * 16,
                      &world->field1e0, &world->field330, &world->field180);
        current = body->nextBodyId;
    } while (current != (int32_t)bodyId.value);
}
}   // namespace f4m_1414b7050

// @f4 0x1414b7ac0
// hkInplaceArray<hknpBodyId,32,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId,32,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1414b7ad0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414b7ad0

// @f4 0x1414b7c30
// hknpMotion::_applyAngularImpulse   hknpmotion.inl:218
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414b7c40 {
#define g_vectorfConstants g_vectorfConstants_f

class hknpMotion
{
public:
    void _applyAngularImpulse(const hkVector4f& angImpulseWorld);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174eeb0
void hknpMotion::_applyAngularImpulse(const hkVector4f& angImpulseWorld)
{
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f localImpulse;
    localImpulse._setRotatedInverseDir(m_orientation, angImpulseWorld);
    localImpulse.mul(invInertia);
    m_angularVelocity.add(localImpulse);
}
}   // namespace f4m_1414b7c40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b7cf0
// hknpMotion::_applyPointImpulse   hknpmotion.inl:172
namespace f4m_1414b7d00 {
extern "C" {
extern const __m128 DAT_143828570;
}

class hknpMotion {
public:
    void _applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    uint8_t m_pad28[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b7d00
void hknpMotion::_applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position) {
    hkVector4f invInertia;
    invInertia.load<4>(m_inverseInertia);

    hkVector4f relPos;
    relPos.setSub(position, m_centerOfMassAndMassFactor);

    hkVector4f angImp;
    angImp.setCross(relPos, impulse);

    hkVector4f q = m_orientation.m_vec;
    hkSimdFloat32 qReal = q.getComponent<3>();
    hkVector4f qImag2;
    qImag2.m_quad = _mm_sub_ps(_mm_mul_ps(qReal.m_real, qReal.m_real), DAT_143828570);

    hkSimdFloat32 dot = q.dot<3>(angImp);
    hkVector4f crossVQ;
    crossVQ.setCross(angImp, q);

    hkVector4f localAngImp;
    localAngImp.setMul(dot, q);
    localAngImp.addMul(qImag2, angImp);
    localAngImp.addMul(crossVQ, qReal);
    localAngImp.add(localAngImp);

    hkSimdFloat32 invMass = invInertia.getComponent<3>();
    hkVector4f newLinVel;
    newLinVel.setAddMul(m_linearVelocity, impulse, invMass);

    hkVector4f newAngVel;
    newAngVel.setAddMul(m_angularVelocity, localAngImp, invInertia);

    newLinVel.zeroComponent<3>();
    newAngVel.zeroComponent<3>();

    m_linearVelocity = newLinVel;
    m_angularVelocity = newAngVel;
}
}   // namespace f4m_1414b7d00

// @f4 0x1414b7de0
// hkArrayBase<hknpBodyManager::ScheduledBodyChange>::_expandOne   hkarray.inl:361
namespace f4m_1414b7df0 {
struct Element_1414b7df0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Object_1414b7df0
{
    Element_1414b7df0* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lockBase, Object_1414b7df0* array, uint32_t allocatorTag);

Element_1414b7df0* hkArrayBase_expandOne(Object_1414b7df0* array, void* lockBase)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lockBase, array, 0xc);

    int64_t index = array->size;
    Element_1414b7df0* element = array->data + index;
    ++array->size;
    return element;
}
}   // namespace f4m_1414b7df0

// @f4 0x1414b7e30
// hkSignal2<hknpWorld *,hknpBodyId>::_fire   hksignalslots.hxx:124
namespace f4m_1414b7e40 {
class hknpWorld;

struct hknpBodyId {
    uint32_t m_serial;
};

class hkSlotBase
{
public:
    virtual void Destroy(int mode);
    virtual void Slot1();
    virtual void Fire(hknpWorld* world, hknpBodyId bodyId);

    uintptr_t m_next;
};

template <class A, class B>
class hkSignal2
{
public:
    void _fire(A p0, B p1);

    uintptr_t m_slots;
};

// src: PC_PDB_2019 0x1414b7e40
template <>
void hkSignal2<hknpWorld*, hknpBodyId>::_fire(hknpWorld* p0, hknpBodyId p1)
{
    m_slots &= ~(uintptr_t)2;
    m_slots |= 1;
    uintptr_t current = m_slots & ~(uintptr_t)3;
    uintptr_t* link = &m_slots;
    while (current)
    {
        hkSlotBase* slot = (hkSlotBase*)current;
        uintptr_t next = slot->m_next & ~(uintptr_t)3;
        if ((*(uint8_t*)&slot->m_next & 3) != 0)
        {
            slot->Destroy(1);
            *link = (*link & 3) | next;
        }
        else
        {
            slot->Fire(p0, p1);
            if ((*(uint8_t*)&slot->m_next & 3) != 0)
            {
                slot->Destroy(1);
                *link = (*link & 3) | next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        current = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414b7e40

// @f4 0x1414b7f10
// hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>::_fire   hksignalslots.hxx:124
namespace f4m_1414b7f20 {
class hknpWorld;
class hknpShape;
template <class T> class hkRefPtr { public: T* m_pntr; };
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2);

    uintptr_t m_next;   // 0x08 (low bits: flags)
    bool IsFlagged() const { return ((uint32_t)m_next & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b7f20
template <>
void hkSignal3<hknpWorld*, hknpBodyId, hkRefPtr<hknpShape const>&>::_fire(hknpWorld* p0, hknpBodyId p1, hkRefPtr<hknpShape const>& p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414b7f20

// @f4 0x1414b7ff0
// hkSignal3<hknpWorld *,hknpBodyId,bool>::_fire   hksignalslots.hxx:124
namespace f4m_1414b8000 {
class hknpWorld;
struct hknpBodyId { uint32_t m_serial; };

class hkSlotBase
{
public:
    virtual ~hkSlotBase();
    virtual void Dummy1();
    virtual void fire(hknpWorld* p0, hknpBodyId p1, bool p2);

    union
    {
        uintptr_t m_next;   // 0x08 (low bits: flags)
        uint8_t m_nextFlags;
    };
    bool IsFlagged() const { return (m_nextFlags & 3) != 0; }
};

template <class A, class B, class C>
class hkSignal3
{
public:
    void _fire(A p0, B p1, C p2);

    uintptr_t m_slots;      // low bits: flags
};

// src: PC_PDB_2019 0x1414b8000
template <>
void hkSignal3<hknpWorld*, hknpBodyId, bool>::_fire(hknpWorld* p0, hknpBodyId p1, bool p2)
{
    m_slots = (m_slots & ~(uintptr_t)2) | 1;
    uintptr_t* link = &m_slots;
    hkSlotBase* slot = (hkSlotBase*)(m_slots & ~(uintptr_t)3);
    while (slot)
    {
        hkSlotBase* next = (hkSlotBase*)(slot->m_next & ~(uintptr_t)3);
        if (slot->IsFlagged())
        {
            delete slot;
            *link = (*link & 3) | (uintptr_t)next;
        }
        else
        {
            slot->fire(p0, p1, p2);
            if (slot->IsFlagged())
            {
                delete slot;
                *link = (*link & 3) | (uintptr_t)next;
            }
            else
            {
                link = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~(uintptr_t)3;
}
}   // namespace f4m_1414b8000

// @f4 0x1414b80d0
// hknpMotion::_getAngularVelocity   hknpmotion.inl:167
namespace f4m_1414b80e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 value;
};

struct hknpMotion
{
    uint8_t unknown000[0x10];
    hkVector4f angular;
    uint8_t unknown020[0x30];
    hkVector4f angular2;
};

extern "C" const __m128 DAT_143828570;

void hknpMotion_getAngularVelocity(const hknpMotion* object, hkVector4f& result)
{
    __m128 angular = object->angular.value;
    __m128 inertia = object->angular2.value;

    __m128 inertiaCross = inertia;
    __m128 angularCross = angular;
    __m128 product = inertia;

    angularCross = _mm_shuffle_ps(angularCross, angular, _MM_SHUFFLE(3, 0, 2, 1));
    product = _mm_mul_ps(product, angular);
    inertiaCross = _mm_shuffle_ps(inertiaCross, inertia, _MM_SHUFFLE(3, 0, 2, 1));

    __m128 sum = product;
    __m128 w = angular;

    angularCross = _mm_mul_ps(angularCross, inertia);
    sum = _mm_shuffle_ps(sum, product, _MM_SHUFFLE(1, 1, 1, 1));
    w = _mm_shuffle_ps(w, angular, _MM_SHUFFLE(3, 3, 3, 3));

    inertiaCross = _mm_mul_ps(inertiaCross, angular);
    inertiaCross = _mm_sub_ps(inertiaCross, angularCross);

    __m128 first = product;
    first = _mm_shuffle_ps(first, product, _MM_SHUFFLE(0, 0, 0, 0));
    product = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2));

    sum = _mm_add_ps(sum, first);

    __m128 wSquared = w;
    wSquared = _mm_mul_ps(wSquared, w);

    inertiaCross = _mm_shuffle_ps(inertiaCross, inertiaCross, _MM_SHUFFLE(3, 0, 2, 1));
    sum = _mm_add_ps(sum, product);

    wSquared = _mm_sub_ps(wSquared, DAT_143828570);
    sum = _mm_mul_ps(sum, angular);
    inertiaCross = _mm_mul_ps(inertiaCross, w);

    wSquared = _mm_mul_ps(wSquared, inertia);
    sum = _mm_add_ps(sum, wSquared);
    sum = _mm_add_ps(sum, inertiaCross);
    sum = _mm_add_ps(sum, sum);

    result.value = sum;
}
}   // namespace f4m_1414b80e0

// @f4 0x1414b8150
// hkArrayBase<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> >::_pushBack   hkarray.inl:274
namespace f4m_1414b8160 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpIslandIdDiscriminant
{
};

// src: PC_PDB_2019 0x1414b8160
template <>
void hkArrayBase<hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 0xFFFFu, hknpIslandIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1414b8160

// @f4 0x1414b81a0
// hkArrayBase<hknpBodyIdPair>::_reserve   hkarray.inl:76
namespace f4m_1414b81b0 {
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_1414b81b0
{
    uint32_t value;
};

struct HashTable_1414b81b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1414b1e40*,void*,HashTable_1414b1e40*,int,int);

HashSlot_1414b81b0* hkArrayBase_reserve(HashTable_1414b81b0* table, HashSlot_1414b81b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414b1e40*)slot, key, (HashTable_1414b1e40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414b81b0

// @f4 0x1414b81f0
// hkQuaternionf::_set   hkquaternionf.inl:328
namespace f4m_1414b8200 {
struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK
struct Rot3f {
    Vec4f column0;
    Vec4f column1;
    Vec4f column2;

    float operator()(int row, int col) const
    {
        return (&column0.x)[col * 4 + row];
    }
};

__declspec(align(16)) struct Quat4f {
    float x;
    float y;
    float z;
    float w;
};

// src: Havok 2014.1.0 SDK (hkMath::sqrt)
static float hkSqrt(const float r)
{
    const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
    return _mm_cvtss_f32(s);
}

// Sets the quaternion from an orthonormal rotation matrix.
// src: Havok 2014.1.0 SDK (hkQuaternion_setFromRotationFpu)
void hkQuaternionf_set(Quat4f* quaternion, const Rot3f* r)
{
    const float trace = (*r)(0, 0) + (*r)(1, 1) + (*r)(2, 2);
    const float half = 0.5f;

    __declspec(align(16)) float v[4];
    if (trace > 0.0f) {
        float s = hkSqrt(trace + 1.0f);
        float t = half / s;
        v[0] = ((*r)(2, 1) - (*r)(1, 2)) * t;
        v[1] = ((*r)(0, 2) - (*r)(2, 0)) * t;
        v[2] = ((*r)(1, 0) - (*r)(0, 1)) * t;
        v[3] = half * s;
    } else {
        const int next[] = {1, 2, 0};
        int i = 0;

        if ((*r)(1, 1) > (*r)(0, 0))
            i = 1;
        if ((*r)(2, 2) > (*r)(i, i))
            i = 2;

        int j = next[i];
        int k = next[j];

        float s = hkSqrt((*r)(i, i) - ((*r)(j, j) + (*r)(k, k)) + 1.0f);
        float t = half / s;

        v[i] = half * s;
        v[3] = ((*r)(k, j) - (*r)(j, k)) * t;
        v[j] = ((*r)(j, i) + (*r)(i, j)) * t;
        v[k] = ((*r)(k, i) + (*r)(i, k)) * t;
    }

    _mm_store_ps(&quaternion->x, _mm_load_ps(v));
}
}   // namespace f4m_1414b8200

// @f4 0x1414b8380
// hknpMotion::_setAngularVelocity   hknpmotion.inl:238
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414b8390 {
#define g_vectorfConstants g_vectorfConstants_f

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};







struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};



class hknpMotion { public:
    void _setAngularVelocity(hkVector4f const&);
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x1414b8390
void hknpMotion::_setAngularVelocity(hkVector4f const& angVelocity){
 m_angularVelocity._setRotatedInverseDir(m_orientation,angVelocity);
}
}   // namespace f4m_1414b8390
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b8400
// hkVector4f::_setRotatedInverseDir   hkvector4f.inl:29
namespace f4m_1414b8410 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkVector4f::*force_emit)(hkQuaternionfParameter, hkVector4fParameter) = &hkVector4f::_setRotatedInverseDir;
}   // namespace f4m_1414b8410

// @f4 0x1414b8480
// hkArrayBase<hknpBodyIdPair>::_setSize   hkarray.inl:310
namespace f4m_1414b8490 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1414b8490 (void hkArrayBase<struct hknpBodyIdPair>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

struct hknpBodyIdPair
{
    uint8_t unknown000[0x8];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpBodyIdPair>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1414b8490

// @f4 0x1414b84e0
// hknpWorld::accessMotionUnchecked   hknpworld.inl:279
namespace f4m_1414b84f0 {
struct hknpMotionId
{
    int m_value;
};

struct hknpMotion
{
    unsigned char m_data[128];
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_c8[0xc8];
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager) - sizeof(hknpMotionManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpMotion& accessMotionUnchecked(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414b84f0
hknpMotion& hknpWorld::accessMotionUnchecked(hknpMotionId motionId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    return m_motionManager.m_motions[motionId.m_value];
}
}   // namespace f4m_1414b84f0

// @f4 0x1414b8730
// hknpWorld::areConsistencyChecksEnabled   hknpworld.inl:498
namespace f4m_1414b8740 {
struct Object;

struct Object
{
    uint8_t pad0[0x690];
    unsigned char m690; // +0x690
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

int hknpWorld_areConsistencyChecksEnabled(Object* apArg1)
{
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m690);
    hknpThreadSafetyCheck_releaseReadAccess(&apArg1->m690);
    return 0;
}
}   // namespace f4m_1414b8740

// @f4 0x1414b8770
// hknpMotionUtil::calcStaticBodyAabb   hknpmotionutil.inl:115
namespace f4m_1414b8780 {
// addr: 0x1414b8780
// src: reasoned name

class Provider1414b8780
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void Prepare(void* arg);
};

struct Object1414b8780
{
    char pad[0x48];
    Provider1414b8780* provider;
};

extern "C" __m128 DAT_143828570;

void hknpMotionUtil_calcStaticBodyAabb(Object1414b8780* object, const __m128* source, __m128* target)
{
    object->provider->Prepare(object);
    __m128 delta = _mm_mul_ps(*source, DAT_143828570);
    __m128 upper = _mm_add_ps(target[1], delta);
    __m128 lower = _mm_sub_ps(target[0], delta);
    target[1] = upper;
    target[0] = lower;
}
}   // namespace f4m_1414b8780

// @f4 0x1414b88e0
// hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414b88f0 {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12_1414b88f0
{
    float v[3];
};

struct Array_1414b88f0
{
    Elem12_1414b88f0* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

Elem12_1414b88f0* hkArray_expandOne(Array_1414b88f0* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Elem12_1414b88f0));
    return &array->m_data[array->m_size++];
}
}   // namespace f4m_1414b88f0

// @f4 0x1414b8930
// hkSignal2<hknpWorld *,hknpBodyId>::fire   hksignalslots.hxx:120
namespace f4m_1414b8940 {
struct Arg2_1414b8940 { uint32_t v; };

struct SignalSlot_1414b8940 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b8940() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2_1414b8940 arg1) = 0;
};

struct Signal_1414b8940 {
    uintptr_t slots;

    void Fire(void* arg0, Arg2_1414b8940 arg1);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8940
void Signal_1414b8940::Fire(void* arg0, Arg2_1414b8940 arg1) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b8940* cur = reinterpret_cast<SignalSlot_1414b8940*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b8940* next = reinterpret_cast<SignalSlot_1414b8940*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg0, arg1);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b8940

// @f4 0x1414b8a10
// hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>::fire   hksignalslots.hxx:120
namespace f4m_1414b8a20 {
struct Arg2_1414b8a20 { uint32_t v; };

struct SignalSlot_1414b8a20 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b8a20() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2_1414b8a20 arg1, void* arg2) = 0;
};

struct Signal_1414b8a20 {
    uintptr_t slots;

    void Fire(void* arg0, Arg2_1414b8a20 arg1, void* arg2);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8a20
void Signal_1414b8a20::Fire(void* arg0, Arg2_1414b8a20 arg1, void* arg2) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b8a20* cur = reinterpret_cast<SignalSlot_1414b8a20*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b8a20* next = reinterpret_cast<SignalSlot_1414b8a20*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg0, arg1, arg2);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b8a20

// @f4 0x1414b8af0
// hkSignal3<hknpWorld *,hknpBodyId,bool>::fire   hksignalslots.hxx:120
namespace f4m_1414b8b00 {
struct Arg2_1414b8b00 { uint32_t v; };

struct SignalSlot_1414b8b00 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_1414b8b00() {}
    virtual void pad1() = 0;
    virtual void Call(void* arg0, Arg2_1414b8b00 arg1, bool arg2) = 0;
};

struct Signal_1414b8b00 {
    uintptr_t slots;

    void Fire(void* arg0, Arg2_1414b8b00 arg1, bool arg2);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x1414b8b00
void Signal_1414b8b00::Fire(void* arg0, Arg2_1414b8b00 arg1, bool arg2) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_1414b8b00* cur = reinterpret_cast<SignalSlot_1414b8b00*>(slots & ~3ull);
    while (cur) {
        SignalSlot_1414b8b00* next = reinterpret_cast<SignalSlot_1414b8b00*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg0, arg1, arg2);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_1414b8b00

// @f4 0x1414b8c00
// hkQuaternionf::getAngle   hkquaternionf.inl:191
namespace f4m_1414b8c10 {
class hkSimdFloat32 {
public:
    hkSimdFloat32() {}
    float getReal() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};
class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf {
public:
    hkSimdFloat32 getAngleSr() const;
    float getAngle() const;
    hkVector4f m_vec;
};

// src: PC_PDB_2019 0x1414b8c10
float hkQuaternionf::getAngle() const {
    return getAngleSr().getReal();
}
}   // namespace f4m_1414b8c10

// @f4 0x1414b8ca0
// hknpWorld::getBodyQualityLibrary   hknpworld.inl:364
namespace f4m_1414b8cb0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpBodyQualityLibrary
{
public:
    unsigned char m_pad_0000[544];
};

class hknpWorld
{
public:
    hknpBodyQualityLibrary const* getBodyQualityLibrary() const;

    unsigned char m_pad_0000[0x5D8];                         // +0x000
    hknpBodyQualityLibrary* m_qualityLibrary;                                                     // +0x5D8
    unsigned char m_pad_x[0x690 - 0x5E0];                    // +0x5E0
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x1414b8cb0
hknpBodyQualityLibrary const* hknpWorld::getBodyQualityLibrary() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_qualityLibrary;
}
}   // namespace f4m_1414b8cb0

// @f4 0x1414b8d80
// hknpShape::getMassProperties   hknpshape.inl:112
namespace f4m_1414b8d90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

Object2* hkRefCountedProperties_accessProperty(void*, int, void*);
void hkCompressedMassProperties_unpack(void*, void*);

void* hknpShape_getMassProperties(Object* apArg1, Object3* apArg2, void* apArg3)
{
    if (apArg1->m20 != 0)
    {
        Object2* result = hkRefCountedProperties_accessProperty(apArg1->m20, 0xf100, apArg3);
        if (result != 0)
        {
            hkCompressedMassProperties_unpack(&result->m10, apArg3);
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1414b8d90

// @f4 0x1414b8de0
// hknpShape::getMassProperties   hknpshape.inl:123
namespace f4m_1414b8df0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

Object2* hkRefCountedProperties_accessProperty(void*, int, void*);
void hkCompressedMassProperties_unpack_2(void*, void*);

void* hknpShape_getMassProperties_2(Object* apArg1, Object3* apArg2, void* apArg3)
{
    if (apArg1->m20 != 0)
    {
        Object2* result = hkRefCountedProperties_accessProperty(apArg1->m20, 0xf100, apArg3);
        if (result != 0)
        {
            hkCompressedMassProperties_unpack_2(&result->m10, apArg3);
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1414b8df0

// @f4 0x1414b8e60
// hknpWorld::getSimulatedBody   hknpworld.inl:148
namespace f4m_1414b8e70 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId { int m_serialAndIndex; };

class hknpBody
{
public:
    char pad[0x90];
};

class hknpWorld
{
public:
    const hknpBody& getSimulatedBody(hknpBodyId bodyId) const;

    char pad0[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1414b8e70
const hknpBody& hknpWorld::getSimulatedBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
    return m_bodies[bodyId.m_serialAndIndex];
}
}   // namespace f4m_1414b8e70

// @f4 0x1414b8ee0
// hknpMotion::hasInfiniteMass   hknpmotion.inl:149
namespace f4m_1414b8ef0 {
int hkString_memCmp(void* source, void* dest, uint32_t size);

bool hknpMotion_hasInfiniteMass(char* self)
{
    uint64_t value = 0;
    int result = hkString_memCmp(self + 0x20, &value, 8);
    return result == 0;
}
}   // namespace f4m_1414b8ef0

// @f4 0x1414b8f50
// hkQuaternion_setFromRotationFpu   hkquaternionf.inl:277
#pragma push_macro("hkQuaternion_setFromRotationFpu")
namespace f4m_1414b8f60 {
// Keep the shared header's inline copy of this helper out of the way so the
// out-of-line definition below is the one that carries the real name.
#define hkQuaternion_setFromRotationFpu hkQuaternion_setFromRotationFpu_hdr
#undef hkQuaternion_setFromRotationFpu

// src: PC_PDB_2019 0x1414b8f60

void hkQuaternion_setFromRotationFpu(const hkRotationf& r, hkVector4f& vec)
{
    const hkFloat32 trace = r(0,0) + r(1,1) + r(2,2);
    const hkFloat32 half = hkFloat32(0.5f);
    __declspec(align(16)) hkFloat32 v[4];
    if( trace > hkFloat32(0) )
    {
        hkFloat32 s = hkMath::sqrt( trace + hkFloat32(1) );
        hkFloat32 t = half / s;
        v[0] = (r(2,1)-r(1,2)) * t;
        v[1] = (r(0,2)-r(2,0)) * t;
        v[2] = (r(1,0)-r(0,1)) * t;
        v[3] = half * s;
    }
    else
    {
        const int next[] = {1,2,0};
        int i=0;
        if(r(1,1) > r(0,0)) i=1;
        if(r(2,2) > r(i,i)) i=2;
        int j = next[i];
        int k = next[j];
        hkFloat32 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkFloat32(1));
        hkFloat32 t = half / s;
        v[i] = half * s;
        v[3] = (r(k,j)-r(j,k)) * t;
        v[j] = (r(j,i)+r(i,j)) * t;
        v[k] = (r(k,i)+r(i,k)) * t;
    }
    vec.load<4>(v);
}
}   // namespace f4m_1414b8f60
#pragma pop_macro("hkQuaternion_setFromRotationFpu")

// @f4 0x1414b9120
// hknpWorld::isDeactivationEnabled   hknpworld.inl:208
namespace f4m_1414b9130 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpWorld
{
public:
    unsigned int isDeactivationEnabled() const;

    unsigned char m_pad_0000[0x498];                        // +0x000
    unsigned char m_deactivationEnabled;                    // +0x498
    unsigned char m_pad_0499[0x690 - 0x499];                // +0x499
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x1414b9130
unsigned int hknpWorld::isDeactivationEnabled() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_deactivationEnabled != 0;
}
}   // namespace f4m_1414b9130

// @f4 0x1414b91f0
// hknpShape::isMutable   hknpshape.inl:183
namespace f4m_1414b9200 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7();
};


bool hknpShape_isMutable(Object* apArg1)
{
    return (apArg1->vf7() != 0);
}
}   // namespace f4m_1414b9200

// @f4 0x1414b9240
// hknpDeactivationManager::markIslandForActivation   hknpdeactivationmanager.inl:70
namespace f4m_1414b9250 {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void markIslandForActivation(hknpIslandId islandId);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};



// src: PC_PDB_2019 0x1414b9250
void hknpDeactivationManager::markIslandForActivation(hknpIslandId islandId)
{
    hknpIslandId current = m_deactivatedIslands[islandId.value()]->m_headConnectedIslandId;
    do {
        hknpDeactivatedIsland* island = m_deactivatedIslands[current.value()];
        if (!island->m_isMarkedForActivation) {
            hkArray<hknpIslandId>& markedIslands = m_islandsMarkedForActivation;
            const int capacity = markedIslands.getCapacity();
            island->m_isMarkedForActivation = true;
            if (markedIslands.getSize() == capacity)
                hkArrayUtil::_reserveMore(hkContainerHeapAllocator().get(&markedIslands), &markedIslands, sizeof(current));
            markedIslands.pushBackUnchecked(current);
        }
        current = island->m_nextConnectedIslandId;
    } while (current.isValid());
}
}   // namespace f4m_1414b9250

// @f4 0x1414b9310
// hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414b9320 {
// src: PC_PDB_2019 0x1414b9320
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hknpIslandIdDiscriminant;

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned short, 65535u, hknpIslandIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_1414b9320

// @f4 0x1414b9390
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414b93a0 {
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_1414b93a0
{
    uint32_t value;
};

struct HashTable_1414b93a0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1414b1e40*,void*,HashTable_1414b1e40*,int,int);

HashSlot_1414b93a0* hkArray_reserve(HashTable_1414b93a0* table, HashSlot_1414b93a0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414b1e40*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1414b1e40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414b93a0

// @f4 0x1414b9440
// hkQuaternionf::setAndNormalize   hkquaternionf.inl:354
namespace f4m_1414b9450 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQuaternionf::*force_emit)(const hkRotationf&) = &hkQuaternionf::setAndNormalize;
}   // namespace f4m_1414b9450

// @f4 0x1414b9610
// hknpDeactivationManager::setBodyDeactivation   hknpdeactivationmanager.inl:17
namespace f4m_1414b9620 {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};



// src: PC_PDB_2019 0x1414b9620
void hknpDeactivationManager::setBodyDeactivation(hknpBodyId bodyId, bool enableDeactivation)
{
    const hknpBody& body = m_world->getBody(bodyId);
    if (body.m_flags.anyIsSet(2)) {
        if (enableDeactivation) {
            if (m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks == 0xff)
                m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0;
        } else {
            m_deactivationStates[static_cast<int>(body.m_motionId.value())].m_numDeactivationChecks = 0xff;
            if (!body.m_flags.anyIsSet(8)) {
                hknpIslandId islandId = m_deactivatedIslands[static_cast<unsigned short>(body.m_indexIntoActiveListOrDeactivatedIslandId)]->m_headConnectedIslandId;
                do {
                    hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
                    if (!island->m_isMarkedForActivation) {
                        island->m_isMarkedForActivation = true;
                        m_islandsMarkedForActivation.pushBack(islandId);
                    }
                    islandId = island->m_nextConnectedIslandId;
                } while (islandId.isValid());
            }
        }
    }
}
}   // namespace f4m_1414b9620

// @f4 0x1414b98b0
// hknpBodyManager::setScheduledBodyFlags   hknpbodymanager.inl:203
namespace f4m_1414b98c0 {
struct hknpBodyId
{
    uint32_t value;
};

struct hkFlags_ScheduledBodyFlagsEnum
{
    uint16_t value;
};

struct hknpBodyManager_ScheduledBodyChange
{
    uint32_t bodyId;
    uint16_t flags;
    uint8_t pad06[2];
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);
extern "C" void hknpBodyManager_ScheduledBodyChange_clear(hknpBodyManager_ScheduledBodyChange*);

struct hknpBodyManager
{
    uint8_t pad00[0x88];
    hknpBodyManager_ScheduledBodyChange* m_scheduledBodyChanges;
    uint32_t m_scheduledBodyChangesCount;
    uint32_t m_scheduledBodyChangesCapacityAndFlags;
    uint32_t m_peakBodyIndex;
    uint8_t pad98[8];
    hknpBodyId* m_bodyIdToCellIndexMap;

    void setScheduledBodyFlags(hknpBodyId bodyId, hkFlags_ScheduledBodyFlagsEnum flags);
};

// src: PC_PDB_2019 0x1414b98c0
void hknpBodyManager::setScheduledBodyFlags(hknpBodyId bodyId, hkFlags_ScheduledBodyFlagsEnum flags)
{
    hknpBodyId* map = *(hknpBodyId**)((uint8_t*)this + 0x98);
    int64_t bodyIndex = (int64_t)(int32_t)bodyId.value;
    hknpBodyId* entry = &map[bodyIndex];
    int32_t changeIndex = (int32_t)entry->value;

    if (changeIndex != 0x7fffffff)
    {
        int64_t scaled = (int64_t)changeIndex + (int64_t)changeIndex * 2;
        hknpBodyManager_ScheduledBodyChange* changes = *(hknpBodyManager_ScheduledBodyChange**)((uint8_t*)this + 0x88);
        ((hknpBodyManager_ScheduledBodyChange*)((uint8_t*)changes + scaled * 4))->flags |= flags.value;
        return;
    }

    entry->value = *(uint32_t*)((uint8_t*)this + 0x90);

    hknpBodyManager_ScheduledBodyChange* changes = (hknpBodyManager_ScheduledBodyChange*)((uint8_t*)this + 0x88);
    int32_t count = *(int32_t*)((uint8_t*)changes + 8);

    if (count == (*(uint32_t*)((uint8_t*)changes + 12) & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, changes, 12);

    int64_t count64 = (int64_t)(int32_t)*(int32_t*)((uint8_t*)changes + 8);
    int64_t scaled = count64 + count64 * 2;
    hknpBodyManager_ScheduledBodyChange* change = (hknpBodyManager_ScheduledBodyChange*)((uint8_t*)*(hknpBodyManager_ScheduledBodyChange**)changes + scaled * 4);
    *(int32_t*)((uint8_t*)changes + 8) = (int32_t)(count64 + 1);
    hknpBodyManager_ScheduledBodyChange_clear(change);
    change->bodyId = bodyId.value;
    change->flags |= flags.value;
}
}   // namespace f4m_1414b98c0

// @f4 0x1414b9970
// hknpBody::setShape   hknpbody.inl:126
namespace f4m_1414b9980 {
// hkReferencedObject reference counting is on (a bool set when the memory system is multithreaded-safe)
extern bool hknpBody_s_isShapeReferenceCountingEnabled;

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void addReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled && m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: PC_PDB_2019 (hknpShape)
class hknpShape : public hkReferencedObject
{
public:
    virtual void Unk04();
    virtual int calcSize() const;   // slot 5

    unsigned short m_flags;         // 10
};

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
        FORCE_NARROW_PHASE_PPU = 1
    };

    void setShape(const hknpShape* shape);

    float m_transform[16];                  // 00 hkTransformf
    unsigned int m_flags;                   // 40
    unsigned int m_collisionFilterInfo;     // 44
    const hknpShape* m_shape;               // 48
    unsigned short m_aabb[8];               // 50 hkAabb16
    unsigned int m_id;                      // 60
    unsigned int m_nextAttachedBodyId;      // 64
    unsigned int m_motionId;                // 68
    unsigned int m_broadPhaseId;            // 6c
    unsigned short m_materialId;            // 70
    unsigned char m_qualityId;              // 72
    unsigned char m_timAngle;               // 73
    unsigned short m_maxTimDistance;        // 74
    unsigned short m_maxContactDistance;    // 76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    unsigned short m_radiusOfComCenteredBoundingSphere;        // 7c hkHalf
    unsigned char m_spuFlags;               // 7e
    unsigned char m_shapeSizeDiv16;         // 7f
};

// src: PC_PDB_2019 0x1414b9980 (Havok/Physics/Physics/Dynamics/World/hknpWorldBodyCommands.cpp)
// Replaces the body's shape, keeping the reference counts, and records the shape's size for the SPU.
void hknpBody::setShape(const hknpShape* shape)
{
    const hknpShape* oldShape = m_shape;
    m_shape = shape;
    if (shape)
    {
        shape->addReference();
        int shapeSize = shape->calcSize();
        m_shapeSizeDiv16 = (unsigned char)(shapeSize >> 4);
        // large shapes, and shapes with flag 0x400 (its name is not known), are not handled on the SPU
        if (shapeSize > 0x800 || (shape->m_flags & 0x400))
            m_spuFlags |= FORCE_NARROW_PHASE_PPU;
    }
    else
    {
        m_shapeSizeDiv16 = 0;
    }
    if (oldShape)
        oldShape->removeReference();
}
}   // namespace f4m_1414b9980

// @f4 0x1414b9a50
// hkArray<hknpBodyIdPair,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1414b9a60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1414b9a60 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1414b9a60 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414b9a60
template <>
void hkArray<Elem_1414b9a60, Alloc_1414b9a60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1414b9a60::get(), this, newCap, static_cast<int>(sizeof(Elem_1414b9a60)));
    }
    m_size = n;
}
}   // namespace f4m_1414b9a60
