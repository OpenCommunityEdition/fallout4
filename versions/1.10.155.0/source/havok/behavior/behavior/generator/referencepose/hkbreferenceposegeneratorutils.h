#pragma once

class hkQsTransformf;
class hkbGeneratorOutput;

class hkbReferencePoseGeneratorUtils {
public:
    static void generateInternal(const hkQsTransformf &, const hkQsTransformf *, const int, hkbGeneratorOutput &);
};
