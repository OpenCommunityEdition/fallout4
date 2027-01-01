#include <xmmintrin.h>
#include "havok/behavior/custom/modifier/bslookat/bslookatmodifierutils.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkdebugdisplay.h"
#include "havok/common/visualize/process/hkdebugdisplayprocess.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/object/hksingleton.h"

namespace { float GetFwdPlaneAngleToTarget(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &); }
namespace { float GetVerticalPlaneAngleToTarget(const hkVector4f &, const hkVector4f &); }
namespace { void GetBoneLimitsFwd(const BSLookAtModifier &, const hkaPose &, int, const BSLookAtModifierBoneData &, float &, float &); }
namespace { void GetBoneLimitsVert(const BSLookAtModifier &, const hkaPose &, int, const BSLookAtModifierBoneData &, float &, float &); }

namespace {

void GetBoneLimits(const BSLookAtModifier &arLookAtModifier, const hkaPose &arHkaPose, int aiValue,
                   const BSLookAtModifierBoneData &arLookAtModifierBoneData, BSLookAtModifierUtils::LimitAngles &arLimitAngles) {
    if (arLookAtModifier.m_useIndividualLimitAngles) {
        GetBoneLimitsFwd(arLookAtModifier, arHkaPose, aiValue, arLookAtModifierBoneData, arLimitAngles.FwdPos, arLimitAngles.FwdNeg);
        GetBoneLimitsVert(arLookAtModifier, arHkaPose, aiValue, arLookAtModifierBoneData, arLimitAngles.VertPos, arLimitAngles.VertNeg);
    } else {
        arLimitAngles.Total = arLookAtModifierBoneData.m_limitAngleDegrees * 0.017453292f;
    }
}

}  // namespace

void BSLookAtModifierUtils::GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &arBoneC, const hkQsTransformf &arBoneMSC,
    const BSLookAtModifierBoneData &arParentBoneC, const hkQsTransformf &arParentBoneMSC, float &arAngleOffsetFwd) {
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
    arAngleOffsetFwd = GetFwdPlaneAngleToTarget(parentFwdAxisMS, parentUpAxisMS, parentSideAxisMS, fwdAxisMS);
    if (upAxisMS.m_quad.m128_f32[2] < 0.0f)
        arAngleOffsetFwd = -arAngleOffsetFwd;
}

void BSLookAtModifierUtils::GetBoneAngleOffsetVert(const BSLookAtModifierBoneData &arLookAtModifierBoneData,
                                                   const hkQsTransformf &arQsTransformf,
                                                   const BSLookAtModifierBoneData &arLookAtModifierBoneData2,
                                                   const hkQsTransformf &arQsTransformf2, float &arValue) {
    hkVector4f kVector4f;
    arLookAtModifierBoneData2.GetFwdAxisMS(arQsTransformf2, kVector4f);
    hkVector4f kVector4f2;
    arLookAtModifierBoneData2.GetUpAxisMS(arQsTransformf2, kVector4f2);
    hkVector4f kVector4f3;
    arLookAtModifierBoneData.GetFwdAxisMS(arQsTransformf, kVector4f3);
    hkVector4f kVector4f4;
    arLookAtModifierBoneData.GetUpAxisMS(arQsTransformf, kVector4f4);
    float fVerticalPlaneAngleToTarget = GetVerticalPlaneAngleToTarget(kVector4f2, kVector4f3);
    arValue = fVerticalPlaneAngleToTarget;
    if (kVector4f4.m_quad.m128_f32[2] < 0.0f)
        arValue = -fVerticalPlaneAngleToTarget;
}

void BSLookAtModifierUtils::DrawDebugTargetLocation(const hkVector4f &arVector4f) {
    hkSingleton<hkDebugDisplay>::s_instance->displayStar(arVector4f, 10.0f, 0xFF4982B8, 0, hkDebugDisplayProcess::getProcessTagStatic());
}
