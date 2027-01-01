#pragma once

class hkQsTransformf;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbGeneratorOutput;
class hkbMirrorModifier;

class hkbMirrorModifierUtils {
public:
    static void modifyInternal(hkbMirrorModifier &, const hkaSkeleton &, const hkaMirroredSkeleton &, const hkQsTransformf *, const hkQsTransformf &, hkbGeneratorOutput &);
};
