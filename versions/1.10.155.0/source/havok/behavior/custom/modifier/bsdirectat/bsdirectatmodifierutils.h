#pragma once

class BSDirectAtModifier;
class hkQsTransformf;
class hkVector4f;
class hkaSkeleton;
class hkbGeneratorOutput;

class BSDirectAtModifierUtils {
public:
    static void modifyInternal(BSDirectAtModifier &, const hkaSkeleton *, const hkQsTransformf &, const hkVector4f &, hkbGeneratorOutput &);
};
