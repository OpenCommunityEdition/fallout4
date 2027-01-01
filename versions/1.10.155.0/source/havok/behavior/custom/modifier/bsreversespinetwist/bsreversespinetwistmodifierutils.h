#pragma once

class BSReverseSpineTwistModifier;
class hkQsTransformf;
class hkbGeneratorOutput;

class BSReverseSpineTwistModifierUtils {
public:
    static void modifyInternal(BSReverseSpineTwistModifier &, hkbGeneratorOutput &, const hkQsTransformf *);
};
