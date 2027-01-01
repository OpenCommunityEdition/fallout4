#pragma once

class hkQsTransformf;
class hkaSkeleton;
class hkbGeneratorOutput;
class hkbLayerGenerator;

class hkbLayerGeneratorUtils {
public:
    static void generateInternal(const hkbLayerGenerator &, const hkaSkeleton &, const hkQsTransformf &, const hkbGeneratorOutput **, hkbGeneratorOutput &);
};
