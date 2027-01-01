#pragma once

class hkVector4f;
class hkbComputeDirectionModifier;
class hkbGeneratorOutput;

class hkbComputeDirectionModifierUtils {
public:
    static void modifyInternal(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkbGeneratorOutput &, hkbComputeDirectionModifier &);
};
