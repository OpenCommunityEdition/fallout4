#include <xmmintrin.h>
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"

namespace BSCustomUtils { void Wrap(float &, float, float); }
namespace BSCustomUtils { float ComputePitchOffsetBetweenVectors(const hkVector4f &, const hkVector4f &); }
namespace BSCustomUtils { float ComputeYawOffsetBetweenVectors(const hkVector4f &, const hkVector4f &); }
namespace BSCustomUtils { void DrawDebugTripod(const hkQsTransformf &, float); }

namespace {

void UnwrapForNoYawLimit(BSDirectAtModifier &arMod, hkBool aWasWrapped) {
    if (aWasWrapped)
        BSCustomUtils::Wrap(arMod.m_headingOffset, -3.1415927f, 3.1415927f);
}

void UpdateAngles(BSDirectAtModifier &arDirectAtModifier, float afValue, float afValue2) {
    arDirectAtModifier.m_headingOffset =
        (afValue - arDirectAtModifier.m_headingOffset) * arDirectAtModifier.m_currentGain + arDirectAtModifier.m_headingOffset;
    arDirectAtModifier.m_pitchOffset =
        (afValue2 - arDirectAtModifier.m_pitchOffset) * arDirectAtModifier.m_currentGain + arDirectAtModifier.m_pitchOffset;
}

void SetOutputVariables(const hkVector4f &a, const hkVector4f &b, BSDirectAtModifier &state) {
    state.m_currentHeadingOffset = state.m_headingOffset;
    state.m_currentPitchOffset = state.m_pitchOffset;
    if (state.m_offsetsCharacterRelative) {
        float dx = BSCustomUtils::ComputeYawOffsetBetweenVectors(b, a);
        dx = -dx;
        float dy = BSCustomUtils::ComputePitchOffsetBetweenVectors(b, a);
        state.m_currentHeadingOffset -= dx;
        state.m_currentPitchOffset -= dy;
    }
}

void DrawDebugVisuals(const BSDirectAtModifier &arDirectAtModifier, const hkQsTransformf &arQsTransformf) {
    if (arDirectAtModifier.m_drawDebugInfo)
        BSCustomUtils::DrawDebugTripod(arQsTransformf, 15.0f);
}

void PostModify(BSDirectAtModifier &arDirectAtModifier, const hkVector4f &arVector4f) {
    arDirectAtModifier.m_sourceBoneDirWS = arVector4f;
    arDirectAtModifier.m_firstModify = false;
}

}  // namespace
