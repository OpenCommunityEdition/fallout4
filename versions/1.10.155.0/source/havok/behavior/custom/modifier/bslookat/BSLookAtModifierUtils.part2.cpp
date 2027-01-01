#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14200a240
// BSLookAtModifierUtils::GetBoneAngleOffsetFwd   bslookatmodifierutils.cpp:1071
namespace f4m_14200a250 {
class hkVector4f
{
public:
	float getComponent2() const { return m_quad.m128_f32[2]; }

	__m128 m_quad;
};

class hkQuaternionf
{
public:
	hkVector4f m_vec;
};

class hkQsTransformf
{
public:
	hkVector4f m_translation;
	hkQuaternionf m_rotation;
	hkVector4f m_scale;
};

struct BSLookAtModifierBoneData
{
	void GetFwdAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
	void GetUpAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
	void GetSideAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
};

class BSLookAtModifierUtils
{
public:
	static float GetFwdPlaneAngleToTarget_f(const hkVector4f& arFwd, const hkVector4f& arUp, const hkVector4f& arSide, const hkVector4f& arAxis);
	static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
	                                  const BSLookAtModifierBoneData& arParentBoneC, const hkQsTransformf& arParentBoneMSC,
	                                  float& arAngleOffsetFwd);
};

// src: PC_PDB_2019 0x14200a250
void BSLookAtModifierUtils::GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
                                                  const BSLookAtModifierBoneData& arParentBoneC, const hkQsTransformf& arParentBoneMSC,
                                                  float& arAngleOffsetFwd)
{
	hkVector4f upAxisMS;
	hkVector4f fwdAxisMS;
	hkVector4f parentUpAxisMS;
	hkVector4f parentSideAxisMS;
	hkVector4f parentFwdAxisMS;
	arParentBoneC.GetFwdAxisMS(arParentBoneMSC, parentFwdAxisMS);
	arParentBoneC.GetUpAxisMS(arParentBoneMSC, parentUpAxisMS);
	arParentBoneC.GetSideAxisMS(arParentBoneMSC, parentSideAxisMS);
	arBoneC.GetFwdAxisMS(arBoneMSC, fwdAxisMS);
	arBoneC.GetUpAxisMS(arBoneMSC, upAxisMS);
	arAngleOffsetFwd = GetFwdPlaneAngleToTarget_f(parentFwdAxisMS, parentUpAxisMS, parentSideAxisMS, fwdAxisMS);
	if (upAxisMS.getComponent2() < 0.0f)
		arAngleOffsetFwd = -arAngleOffsetFwd;
}
}   // namespace f4m_14200a250

// @f4 0x14200b900
// `anonymous namespace'::GetBoneLimitsFwd   bslookatmodifierutils.cpp:112
namespace f4m_14200b910 {
class hkaPose;
extern const hkQsTransformf &hkaPose_calculateBoneModelSpace(const hkaPose *, int);
class hkaPose {
  char skeletonAndLocalPose[24];
  hkQsTransformf *modelPose;
  int modelSize, modelCapacity;
  unsigned *boneFlags;

public:
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    if (!(boneFlags[bone] & 2))
      return modelPose[bone];
    return hkaPose_calculateBoneModelSpace(this, bone);
  }
};
struct BSLookAtModifierBoneData {
  short boneIndex;
  char axes[54];
  float limitUp, limitDown;
  char trackingData[448];
  float angleOffset;
};
class BSLookAtModifier {
public:
  char modifierState[89];
  bool adjustLimits;
};
extern void BSLookAtModifierBoneData_GetUpAxisMS(const BSLookAtModifierBoneData *,
                          const hkQsTransformf &, hkVector4f &);
extern const BSLookAtModifierBoneData &
GetBoneParent(const BSLookAtModifier &, const BSLookAtModifierBoneData &);
extern void BSLookAtModifierUtils_GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &,
                          const hkQsTransformf &,
                          const BSLookAtModifierBoneData &,
                          const hkQsTransformf &, float &);

void GetBoneLimitsFwd_f(const BSLookAtModifier &modifier, const hkaPose &pose,
                   int boneCount, const BSLookAtModifierBoneData &bone,
                   float &upper, float &lower) {
  hkVector4f up;
  BSLookAtModifierBoneData_GetUpAxisMS(&bone, pose.getBoneModelSpace(bone.boneIndex), up);
  float upAngle = bone.limitUp * 0.01745329252f;
  float downAngle = bone.limitDown * 0.01745329252f;
  bool inverted = up(2) < 0;
  upper = inverted ? downAngle : upAngle;
  lower = inverted ? upAngle : downAngle;
  if (modifier.adjustLimits) {
    if (bone.angleOffset > 0)
      upper = hkMath::max2(upper - hkMath::fabs(bone.angleOffset), 0.0f);
    else if (bone.angleOffset < 0)
      lower = hkMath::max2(lower - hkMath::fabs(bone.angleOffset), 0.0f);
    float offset = 0;
    const BSLookAtModifierBoneData &parent = GetBoneParent(modifier, bone);
    if (parent.boneIndex >= 0 && parent.boneIndex < boneCount) {
      BSLookAtModifierUtils_GetBoneAngleOffsetFwd(bone, pose.getBoneModelSpace(bone.boneIndex), parent,
                    pose.getBoneModelSpace(parent.boneIndex), offset);
      if (offset > 0)
        upper = hkMath::max2(upper - hkMath::fabs(offset), 0.0f);
      else if (offset < 0)
        lower = hkMath::max2(lower - hkMath::fabs(offset), 0.0f);
    }
  }
}
}   // namespace f4m_14200b910

// @f4 0x14200bb80
// `anonymous namespace'::GetBoneLimitsVert   bslookatmodifierutils.cpp:154
namespace f4m_14200bb90 {
class hkaPose {
public:
  char localPose[0x18];
  hkQsTransformf *modelPose;
  char count[8];
  unsigned *flags;
  const hkQsTransformf &getBoneModelSpace(int index) const;
};
struct BSLookAtModifierBoneData {
  short boneIndex;
  char axisData[0x3e];
  float limitUp, limitDown;
  char boneData[0x200 - 0x48];
  float angleHorz, angleVert;
};
class BSLookAtModifier {
public:
  char modifierData[0x59];
  bool useBoneGains;
};
extern class hkQsTransformf const &hkaPose_calculateBoneModelSpace(hkaPose const *self,
                                                 int theBoneIdx);
extern void BSLookAtModifierBoneData_GetUpAxisMS(BSLookAtModifierBoneData const *self,
                          class hkQsTransformf const &arBoneMS,
                          class hkVector4f &arOut);
extern struct BSLookAtModifierBoneData const &
GetBoneParent(class BSLookAtModifier const &arModifierC,
              struct BSLookAtModifierBoneData const &arBoneC);
extern void BSLookAtModifierUtils_GetBoneAngleOffsetVert(struct BSLookAtModifierBoneData const &arBoneC,
                          class hkQsTransformf const &arBoneMSC,
                          struct BSLookAtModifierBoneData const &arParentBoneC,
                          class hkQsTransformf const &arParentBoneMSC,
                          float &arAngleOffsetVert);

inline const hkQsTransformf &hkaPose::getBoneModelSpace(int i) const {
  if (!(flags[i] & 2))
    return modelPose[i];
  return hkaPose_calculateBoneModelSpace(this, i);
}
inline float reduceAngle(float limit, float offset) {
  __m128i bits = _mm_castps_si128(_mm_load_ss(&offset));
  __m128 magnitude =
      _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
  float zero = 0;
  float difference = limit - _mm_cvtss_f32(magnitude);
  return _mm_cvtss_f32(
      _mm_max_ss(_mm_load_ss(&difference), _mm_load_ss(&zero)));
}
// src: PC_PDB_2019 0x14200bb90
void GetBoneLimitsVert(const BSLookAtModifier &arModifierC,
                       const hkaPose &arPoseC, int aiBoneCountC,
                       const BSLookAtModifierBoneData &arBoneC,
                       float &aVertPlaneLimitPos, float &aVertPlaneLimitNeg) {
  hkVector4f up;
  BSLookAtModifierBoneData_GetUpAxisMS(&arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex), up);
  float hi = arBoneC.limitUp * 0.017453292f,
        lo = arBoneC.limitDown * 0.017453292f;
  bool inverted = up.m_quad.m128_f32[2] < 0;
  aVertPlaneLimitPos = inverted ? lo : hi;
  aVertPlaneLimitNeg = inverted ? hi : lo;
  if (arModifierC.useBoneGains) {
    if (arBoneC.angleVert > 0)
      aVertPlaneLimitPos = reduceAngle(aVertPlaneLimitPos, arBoneC.angleVert);
    else if (arBoneC.angleHorz < 0)
      aVertPlaneLimitNeg = reduceAngle(aVertPlaneLimitNeg, arBoneC.angleVert);
    float offset = 0;
    const BSLookAtModifierBoneData &parent =
        GetBoneParent(arModifierC, arBoneC);
    if (parent.boneIndex >= 0 && parent.boneIndex < aiBoneCountC) {
      BSLookAtModifierUtils_GetBoneAngleOffsetVert(arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex),
                    parent, arPoseC.getBoneModelSpace(parent.boneIndex),
                    offset);
      if (offset > 0)
        aVertPlaneLimitPos = reduceAngle(aVertPlaneLimitPos, offset);
      else if (offset < 0)
        aVertPlaneLimitNeg = reduceAngle(aVertPlaneLimitNeg, offset);
    }
  }
}
}   // namespace f4m_14200bb90

// @f4 0x14200c1d0
// `anonymous namespace'::GetTargetInLimits   bslookatmodifierutils.cpp:275
namespace f4m_14200c1e0 {
class hkbNodeInfo;

// hkbBindable members are not known; neutral scalars keep hkbNode's fields at their real offsets.
class hkbBindable : public hkReferencedObject
{
public:
	uint64_t uiUnknown10;   // meaning unknown
	uint64_t uiUnknown18;   // meaning unknown
	uint64_t uiUnknown20;   // meaning unknown
	uint64_t uiUnknown28;   // meaning unknown
};

class hkbNode : public hkbBindable
{
public:
	hkUlong m_userData;          // +0x30
	hkStringPtr m_name;          // +0x38
	hkUint16 m_id;               // +0x40
	hkInt8 m_cloneState;         // +0x42 (hkEnum<CloneState, signed char>)
	hkUint8 m_type;              // +0x43 (hkEnum<hkbNodeType, unsigned char>)
	hkbNodeInfo* m_nodeInfo;     // +0x48
};

class hkbModifier : public hkbNode
{
public:
	hkBool m_enable;        // +0x50
};

// Member names and offsets from the class reflection data in the game.
struct BSLookAtModifierBoneData
{
	hkInt16 m_index;                         // +0x000
	hkVector4f m_fwdAxisLS;                  // +0x010
	hkVector4f m_upAxisLS;                   // +0x020
	hkBool m_specifyAxesByColor;             // +0x030
	hkInt8 m_forwardAxisColor;               // +0x031 (enum stored as int8)
	hkInt8 m_upAxisColor;                    // +0x032 (enum stored as int8)
	float m_limitAngleDegrees;               // +0x034
	float m_limitAngleDegreesLeft;           // +0x038
	float m_limitAngleDegreesRight;          // +0x03C
	float m_limitAngleDegreesUp;             // +0x040
	float m_limitAngleDegreesDown;           // +0x044
	float m_onGain;                          // +0x048
	float m_offGain;                         // +0x04C
	float m_onLeadIn;                        // +0x050
	float m_offLeadIn;                       // +0x054
	hkBool m_rotateAboutAxes;                // +0x058
	hkBool m_enabled;                        // +0x059
	hkBool m_drawDebugInfo;                  // +0x05A
	hkVector4f m_axisFwdLS;                  // +0x060
	hkVector4f m_axisUpLS;                   // +0x070
	hkVector4f m_axisSideLS;                 // +0x080
	hkVector4f m_currentFwdAxisLS;           // +0x090
	hkQuaternionf m_currentRotMS;            // +0x0A0
	float m_currentGain;                     // +0x0B0
	hkQsTransformf m_defaultRefTransformMS;  // +0x0C0
	hkQsTransformf m_defaultRefTransformLS;  // +0x0F0
	float m_defaultOffsetFwd;                // +0x120
	float m_defaultOffsetVert;               // +0x124
	hkQsTransformf m_customRefTransformMS;   // +0x130
	hkQsTransformf m_customRefTransformLS;   // +0x160
	float m_customOffsetFwd;                 // +0x190
	float m_customOffsetVert;                // +0x194
	hkQsTransformf m_currentRefTransformMS;  // +0x1A0
	hkQsTransformf m_currentRefTransformLS;  // +0x1D0
	float m_currentOffsetFwd;                // +0x200
	float m_currentOffsetVert;               // +0x204
};

// Fields after m_limitAngleThresholdDegrees are left out: this function does not use them.
class BSLookAtModifier : public hkbModifier
{
public:
	hkBool m_additive;                                                   // +0x058
	hkBool m_clampAdditive;                                              // +0x059
	hkInt8 m_target;                                                     // +0x05A (hkEnum<TARGET, signed char>)
	hkBool m_HeadTrackingOn1;                                            // +0x05B
	hkBool m_HeadTrackingOn2;                                            // +0x05C
	hkInt8 m_characterType;                                              // +0x05D (hkEnum<CHARACTER_TYPE, signed char>)
	BSLookAtModifierBoneData m_rootBone;                                 // +0x060
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;    // +0x270
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones; // +0x280
	hkBool m_useIndividualLimitAngles;                                   // +0x290
	float m_limitAngleThresholdDegrees;                                  // +0x294
};

namespace BSLookAtModifierUtils
{
	struct TargetAngles
	{
		float ForwardPlane;
		float VerticalPlane;
	};

	struct LimitAngles
	{
		float Total;
		float FwdNeg;
		float FwdPos;
		float VertNeg;
		float VertPos;
	};
}

namespace
{
// src: PC_PDB_2019 0x14200c1e0
void GetTargetInLimits(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC, hkBool& arbTargetInLimits, hkBool& arbTargetOutsideLimitsAndThreshold)
{
	if (arModifierC.m_useIndividualLimitAngles)
	{
		float fForward = arTargetAnglesTotalC.ForwardPlane;
		float fVertical = arTargetAnglesTotalC.VerticalPlane;

		arbTargetInLimits = fForward > 0.0f ? fForward <= arLimitAnglesTotalC.FwdPos : hkMath::fabs(fForward) <= arLimitAnglesTotalC.FwdNeg;
		arbTargetInLimits = arbTargetInLimits && (fVertical > 0.0f ? fVertical <= arLimitAnglesTotalC.VertPos : hkMath::fabs(fVertical) <= arLimitAnglesTotalC.VertNeg);

		float fThreshold = arModifierC.m_limitAngleThresholdDegrees * 0.017453292f;

		arbTargetOutsideLimitsAndThreshold = fForward > 0.0f ? fForward > fThreshold + arLimitAnglesTotalC.FwdPos : hkMath::fabs(fForward) > fThreshold + arLimitAnglesTotalC.FwdNeg;
		arbTargetOutsideLimitsAndThreshold = arbTargetOutsideLimitsAndThreshold || (fVertical > 0.0f ? fVertical > fThreshold + arLimitAnglesTotalC.VertPos : hkMath::fabs(fVertical) > fThreshold + arLimitAnglesTotalC.VertNeg);
	}
	else
	{
		arbTargetInLimits = arTargetAnglesTotalC.ForwardPlane <= arLimitAnglesTotalC.Total;
		arbTargetOutsideLimitsAndThreshold = arTargetAnglesTotalC.ForwardPlane > arModifierC.m_limitAngleThresholdDegrees * 0.017453292f + arLimitAnglesTotalC.Total;
	}
}
}
}   // namespace f4m_14200c1e0

// @f4 0x14200c330
// `anonymous namespace'::GetBoneTargetAngles   bslookatmodifierutils.cpp:309
namespace f4m_14200c340 {
class hkaPose;
struct BSLookAtModifierBoneData {
  char m_axes[0x34];
  float m_limitAngleDegrees;
  char m_gains[0x21];
  bool m_enabled;
  char m_transforms[0x1b6];
};
class BSLookAtModifier {
public:
  char m_modifierState[0x270];
  hkArray<BSLookAtModifierBoneData> m_bones;
  hkArray<BSLookAtModifierBoneData> m_eyeBones;
  bool m_useIndividualLimitAngles;
};
namespace BSLookAtModifierUtils {
struct TargetAngles {
  float ForwardPlane, VerticalPlane;
};
struct LimitAngles {
  float Total, FwdNeg, FwdPos, VertNeg, VertPos;
};
} // namespace BSLookAtModifierUtils
using namespace BSLookAtModifierUtils;
extern void GetBoneLimitsFwd_f(const BSLookAtModifier &, const hkaPose &, int,
                          const BSLookAtModifierBoneData &, float &, float &);
extern void GetBoneLimitsVert_f(const BSLookAtModifier &, const hkaPose &, int,
                          const BSLookAtModifierBoneData &, float &, float &);

// src: PC_PDB_2019 0x14200c340
void GetBoneTargetAngles(const BSLookAtModifier &arModifierC,
                         const hkaPose &arPoseC, int aiBoneCountC,
                         TargetAngles arTargetAnglesTotalC,
                         const LimitAngles &arLimitAnglesTotalC,
                         TargetAngles *arTargetAnglesA, int aiBoneStartIndex) {
  for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i) {
    const BSLookAtModifierBoneData &bone = arModifierC.m_bones[i];
    if (!bone.m_enabled)
      continue;
    if (arModifierC.m_useIndividualLimitAngles) {
      float forward = arTargetAnglesTotalC.ForwardPlane;
      float vertical = arTargetAnglesTotalC.VerticalPlane;
      float limit = forward > 0.0f ? arLimitAnglesTotalC.FwdPos
                                   : arLimitAnglesTotalC.FwdNeg;
      if (limit != 0.0f) {
        float fwdPlaneLimitPos, fwdPlaneLimitNeg;
        GetBoneLimitsFwd_f(arModifierC, arPoseC, aiBoneCountC, bone,
                      fwdPlaneLimitPos, fwdPlaneLimitNeg);
        float scale =
            (forward > 0.0f ? fwdPlaneLimitPos : fwdPlaneLimitNeg) / limit;
        arTargetAnglesA[i].ForwardPlane =
            hkMath::clamp(forward * scale, -fwdPlaneLimitNeg, fwdPlaneLimitPos);
      }
      limit = vertical > 0.0f ? arLimitAnglesTotalC.VertPos
                              : arLimitAnglesTotalC.VertNeg;
      if (limit != 0.0f) {
        float vertPlaneLimitPos, vertPlaneLimitNeg;
        GetBoneLimitsVert_f(arModifierC, arPoseC, aiBoneCountC, bone,
                      vertPlaneLimitPos, vertPlaneLimitNeg);
        float scale =
            (vertical > 0.0f ? vertPlaneLimitPos : vertPlaneLimitNeg) / limit;
        arTargetAnglesA[i].VerticalPlane = hkMath::clamp(
            vertical * scale, -vertPlaneLimitNeg, vertPlaneLimitPos);
      }
    } else if (arLimitAnglesTotalC.Total != 0.0f) {
      float limit = bone.m_limitAngleDegrees * 0.01745329252f;
      arTargetAnglesA[i].ForwardPlane =
          hkMath::clamp((limit / arLimitAnglesTotalC.Total) *
                            arTargetAnglesTotalC.ForwardPlane,
                        0.0f, limit);
    }
  }
}
}   // namespace f4m_14200c340

// @f4 0x14200c9e0
// `anonymous namespace'::DrawDebugBoneLimitsCone   bslookatmodifierutils.cpp:453
namespace f4m_14200c9f0 {
class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

struct BSLookAtModifierBoneData
{
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    signed char m_forwardAxisColor;
    signed char m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;

    void GetFwdAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
    void GetUpAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
    void GetSideAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
};

extern hkDebugDisplay* hkSingleton_s_instance;
extern int hkDebugDisplayProcess_m_tag;

namespace
{
// src: PC_PDB_2019 0x14200c9f0
void DrawDebugBoneLimitsCone(BSLookAtModifierBoneData const& arBoneDataC, hkQsTransformf const& arCharacterWorldFromModelC, hkQsTransformf const& arBoneTransMSC)
{
    hkVector4f bonePosWS;
    bonePosWS._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePosWS.add(arCharacterWorldFromModelC.m_translation);

    hkVector4f boneFwdAxisMS;
    hkVector4f boneUpAxisMS;
    hkVector4f boneSideAxisMS;
    arBoneDataC.GetFwdAxisMS(arBoneTransMSC, boneFwdAxisMS);
    arBoneDataC.GetUpAxisMS(arBoneTransMSC, boneUpAxisMS);
    arBoneDataC.GetSideAxisMS(arBoneTransMSC, boneSideAxisMS);

    hkVector4f boneFwdAxisWS;
    hkVector4f boneUpAxisWS;
    hkVector4f boneSideAxisWS;
    boneFwdAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneFwdAxisMS);
    boneUpAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneUpAxisMS);
    boneSideAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneSideAxisMS);

    const bool flip = boneUpAxisMS(2) < 0.0f;
    hkQuaternionf q;

    hkVector4f limitAxisUpMS;
    q.setAxisAngle(boneUpAxisWS, (flip ? -arBoneDataC.m_limitAngleDegreesLeft : arBoneDataC.m_limitAngleDegreesLeft) * 0.017453292f);
    limitAxisUpMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisUpMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisUpMS);
    hkVector4f limitAxisEndPosUpWS;
    limitAxisEndPosUpWS.setAddMul(bonePosWS, limitAxisUpMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisDownMS;
    q.setAxisAngle(boneUpAxisWS, (flip ? arBoneDataC.m_limitAngleDegreesRight : -arBoneDataC.m_limitAngleDegreesRight) * 0.017453292f);
    limitAxisDownMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisDownMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisDownMS);
    hkVector4f limitAxisEndPosDownWS;
    limitAxisEndPosDownWS.setAddMul(bonePosWS, limitAxisDownMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisLeftMS;
    q.setAxisAngle(boneSideAxisWS, (flip ? -arBoneDataC.m_limitAngleDegreesUp : arBoneDataC.m_limitAngleDegreesUp) * 0.017453292f);
    limitAxisLeftMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisLeftMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisLeftMS);
    hkVector4f limitAxisEndPosLeftWS;
    limitAxisEndPosLeftWS.setAddMul(bonePosWS, limitAxisLeftMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisRightMS;
    q.setAxisAngle(boneSideAxisWS, (flip ? arBoneDataC.m_limitAngleDegreesDown : -arBoneDataC.m_limitAngleDegreesDown) * 0.017453292f);
    limitAxisRightMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisRightMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisRightMS);
    hkVector4f limitAxisEndPosRightWS;
    limitAxisEndPosRightWS.setAddMul(bonePosWS, limitAxisRightMS, hkSimdFloat32(50.0f));

    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPosUpWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPosDownWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPosLeftWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(bonePosWS, limitAxisEndPosRightWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPosUpWS, limitAxisEndPosLeftWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPosLeftWS, limitAxisEndPosDownWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPosDownWS, limitAxisEndPosRightWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_s_instance->displayLine(limitAxisEndPosRightWS, limitAxisEndPosUpWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
}
}
}   // namespace f4m_14200c9f0
