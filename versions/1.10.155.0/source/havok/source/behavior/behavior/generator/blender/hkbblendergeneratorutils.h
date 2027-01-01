#pragma once

class hkQsTransformf;
class hkaSkeleton;
class hkbBlenderGenerator;
class hkbGeneratorOutput;

class hkbBlenderGeneratorUtils {
public:
    static void generateInternal(const hkbBlenderGenerator &, const hkbGeneratorOutput **, hkbGeneratorOutput &, const hkQsTransformf &, const hkaSkeleton *, const hkQsTransformf *);
    static float getGeneratorWeight(const hkbBlenderGenerator &, int);
};
