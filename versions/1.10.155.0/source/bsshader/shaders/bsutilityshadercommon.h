#pragma once

namespace BSUtilityShaderCommonFeatures {

inline bool GetIsShadowMapFeature(unsigned int auiID) { return (auiID & 0x1C000) != 0; }

}  // namespace BSUtilityShaderCommonFeatures
