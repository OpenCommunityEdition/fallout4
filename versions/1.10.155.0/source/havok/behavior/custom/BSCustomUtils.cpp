#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

namespace BSCustomUtils { void DrawDebugVector(const hkVector4f &, const hkVector4f &, float, int); }

namespace BSCustomUtils {

void Wrap(float &arValue, float afValue, float afValue2) {
    if (afValue <= afValue2) {
        if (arValue > afValue2)
            arValue = fmodf(arValue - afValue, afValue2 - afValue) + afValue;
        else if (arValue < afValue)
            arValue = fmodf(arValue - afValue, afValue2 - afValue) + afValue2;
    }
}

float ComputeYawOffsetBetweenVectors(const hkVector4f &arVectorFrom, const hkVector4f &arVectorTo) {
    float fOffset = atan2f(arVectorTo(0), arVectorTo(1)) - atan2f(arVectorFrom(0), arVectorFrom(1));
    if (fOffset < -3.1415927f)
        fOffset += 6.2831855f;
    if (fOffset > 3.1415927f)
        fOffset += -6.2831855f;
    return fOffset;
}

float Lerp(float afValue, float afValue2, float afValue3) {
    return (afValue2 - afValue) * afValue3 + afValue;
}

void DrawDebugTripod(const hkQsTransformf &arTransC, float aScale) {
    if (arTransC.isOk(0.001f)) {
        hkRotationf rot;
        rot.set(arTransC.m_rotation);
        DrawDebugVector(rot.getColumn(0), arTransC.m_translation, aScale, -4699831);
        DrawDebugVector(rot.getColumn(1), arTransC.m_translation, aScale, -11945909);
        DrawDebugVector(rot.getColumn(2), arTransC.m_translation, aScale, -11959624);
    }
}

}  // namespace BSCustomUtils
