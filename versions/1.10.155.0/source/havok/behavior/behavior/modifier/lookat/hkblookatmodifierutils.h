#pragma once

class hkaSkeleton;
class hkbGeneratorOutput;
class hkbLookAtModifier;

class hkbLookAtModifierUtils {
public:
    static void modifyInternal(hkbLookAtModifier &, const hkaSkeleton *, hkbGeneratorOutput &, float);
};
