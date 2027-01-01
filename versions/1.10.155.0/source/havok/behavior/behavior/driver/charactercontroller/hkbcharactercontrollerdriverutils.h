#pragma once

class hkQsTransformf;
class hkVector4f;
struct hkbCharacterControllerControlData;

class hkbCharacterControllerDriverUtils {
public:
    static void updateWorldFromModelPosition(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkbCharacterControllerControlData &, const float, hkVector4f &, hkVector4f &);
    static void calculateDesiredVelocity(const hkbCharacterControllerControlData &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkQsTransformf &, hkVector4f &, float);
};
