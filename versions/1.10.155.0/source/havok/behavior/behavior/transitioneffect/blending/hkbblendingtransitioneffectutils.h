#pragma once

class hkQsTransformf;
class hkaSkeleton;
class hkbBlendingTransitionEffect;
class hkbGeneratorOutput;

class hkbBlendingTransitionEffectUtils {
public:
    static void generateInternal(const hkbBlendingTransitionEffect &, const float, const hkaSkeleton *, const hkQsTransformf &, const hkQsTransformf *, const hkbGeneratorOutput **, hkbGeneratorOutput &);
};
