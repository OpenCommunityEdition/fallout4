#pragma once

class hkbGeneratorOutput;
class hkbMoveCharacterModifier;

class hkbMoveCharacterModifierUtils {
public:
    static void modifyInternal(hkbMoveCharacterModifier &, hkbGeneratorOutput &, float);
};
