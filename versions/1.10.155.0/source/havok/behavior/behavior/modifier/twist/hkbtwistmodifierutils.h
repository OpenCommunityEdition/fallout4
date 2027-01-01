#pragma once

class hkaSkeleton;
class hkbGeneratorOutput;
class hkbTwistModifier;

class hkbTwistModifierUtils {
public:
    static void modifyInternal(hkbTwistModifier &, const hkaSkeleton *, hkbGeneratorOutput &);
};
