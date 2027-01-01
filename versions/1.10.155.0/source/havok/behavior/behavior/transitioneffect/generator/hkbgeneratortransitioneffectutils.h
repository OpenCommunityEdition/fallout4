#pragma once

class hkaSkeleton;
class hkbGeneratorOutput;
class hkbGeneratorTransitionEffect;

class hkbGeneratorTransitionEffectUtils {
public:
    static void generateInternal(const hkbGeneratorTransitionEffect &, const hkaSkeleton *, const hkbGeneratorOutput **, hkbGeneratorOutput &);
    static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect &, float &, float &);
};
