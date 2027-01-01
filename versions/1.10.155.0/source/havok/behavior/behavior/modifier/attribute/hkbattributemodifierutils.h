#pragma once

class hkbAttributeModifier;
class hkbGeneratorOutput;

class hkbAttributeModifierUtils {
public:
    static void modifyInternal(const hkbAttributeModifier &, const int *, hkbGeneratorOutput &);
};
