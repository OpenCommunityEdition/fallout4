#include <xmmintrin.h>
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"

namespace BSCustomUtils { void DrawDebugTripod(const hkQsTransformf &, float); }

namespace {

void UpdateAngles(BSDirectAtModifier &arDirectAtModifier, float afValue, float afValue2) {
    arDirectAtModifier.m_headingOffset =
        (afValue - arDirectAtModifier.m_headingOffset) * arDirectAtModifier.m_currentGain + arDirectAtModifier.m_headingOffset;
    arDirectAtModifier.m_pitchOffset =
        (afValue2 - arDirectAtModifier.m_pitchOffset) * arDirectAtModifier.m_currentGain + arDirectAtModifier.m_pitchOffset;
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
