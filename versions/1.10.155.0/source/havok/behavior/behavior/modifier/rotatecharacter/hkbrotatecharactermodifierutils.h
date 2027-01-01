#pragma once

class hkQsTransformf;
class hkVector4f;
class hkbRotateCharacterModifier;

class hkbRotateCharacterModifierUtils {
public:
    static void modifyInternal(hkbRotateCharacterModifier &, const hkQsTransformf &, const hkVector4f &, hkQsTransformf &, float);
};
