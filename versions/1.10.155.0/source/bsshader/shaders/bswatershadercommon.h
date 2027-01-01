#pragma once
#include "bscore/bscoremath.h"

// What a technique of the water shader is for. Up to 7, it is the number of the lights whose specular light it adds.
namespace BSWaterShaderUniqueFeatures {

inline unsigned int GetUniqueFeature(unsigned int auiID) { return (auiID >> 13) & 0xF; }
inline unsigned int GetUniqueFeatureMask(unsigned int auiFeature) { return auiFeature << 13; }

inline unsigned int GetNumSpecularLights(unsigned int auiID) {
    unsigned int uiuniquefeature = GetUniqueFeature(auiID);
    return uiuniquefeature < 8 ? uiuniquefeature : 0;
}

inline unsigned int GetNumSpecularLightsMask(unsigned int auiNumLights) {
    if (auiNumLights > 7)
        auiNumLights = 7;
    return auiNumLights << 13;
}

}  // namespace BSWaterShaderUniqueFeatures
