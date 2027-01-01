#pragma once

// The kind of a lighting shader (environment map, skin, hair, landscape...) is a number in its technique ID.
namespace BSLightingShaderUniqueFeatures {

inline unsigned int GetUniqueFeature(unsigned int auiID) { return (auiID >> 8) & 0x3F; }
inline unsigned int GetUniqueFeatureMask(unsigned int auiFeature) { return auiFeature << 8; }

}  // namespace BSLightingShaderUniqueFeatures
