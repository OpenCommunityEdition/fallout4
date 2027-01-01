#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/character/bgscharactermorph.h"

extern const char *ppWeightComponentNamesA[3];

namespace BGSCharacterMorph {

const char *GetWeightComponentName(WeightComponent aeComponent) {
    return ppWeightComponentNamesA[aeComponent];
}

void Transform::operator=(const Transform &arCopy) {
    kPosition = arCopy.kPosition;
    kRotation = arCopy.kRotation;
    kScale = arCopy.kScale;
}

}  // namespace BGSCharacterMorph

void BGSCharacterMorph::TransformMinMax::CalcWeightedTransform(BGSCharacterMorph::Transform &arResult,
    const BGSCharacterMorph::Transform &arWeights, float aIntensity) const {
    arResult.kPosition.x = (arWeights.kPosition.x > 0.0f ? arWeights.kPosition.x * Maxima.kPosition.x : -(arWeights.kPosition.x * Minima.kPosition.x)) * aIntensity;
    arResult.kPosition.y = (arWeights.kPosition.y > 0.0f ? arWeights.kPosition.y * Maxima.kPosition.y : -(arWeights.kPosition.y * Minima.kPosition.y)) * aIntensity;
    arResult.kPosition.z = (arWeights.kPosition.z > 0.0f ? arWeights.kPosition.z * Maxima.kPosition.z : -(arWeights.kPosition.z * Minima.kPosition.z)) * aIntensity;
    arResult.kRotation.x = (arWeights.kRotation.x > 0.0f ? arWeights.kRotation.x * Maxima.kRotation.x : -(arWeights.kRotation.x * Minima.kRotation.x)) * aIntensity;
    arResult.kRotation.y = (arWeights.kRotation.y > 0.0f ? arWeights.kRotation.y * Maxima.kRotation.y : -(arWeights.kRotation.y * Minima.kRotation.y)) * aIntensity;
    float rotationZ = arWeights.kRotation.z > 0.0f ? arWeights.kRotation.z * Maxima.kRotation.z : -(arWeights.kRotation.z * Minima.kRotation.z);
    float degreesToRadians = DEG_TO_RAD;
    arResult.kRotation.z = rotationZ * aIntensity;
    arResult.kRotation *= degreesToRadians;
    arResult.kScale.x = (arWeights.kScale.x > 0.0f ? arWeights.kScale.x * Maxima.kScale.x : -(arWeights.kScale.x * Minima.kScale.x)) * aIntensity;
    arResult.kScale.y = (arWeights.kScale.x > 0.0f ? arWeights.kScale.x * Maxima.kScale.y : -(arWeights.kScale.x * Minima.kScale.y)) * aIntensity;
    arResult.kScale.z = (arWeights.kScale.x > 0.0f ? arWeights.kScale.x * Maxima.kScale.z : -(arWeights.kScale.x * Minima.kScale.z)) * aIntensity;
}
