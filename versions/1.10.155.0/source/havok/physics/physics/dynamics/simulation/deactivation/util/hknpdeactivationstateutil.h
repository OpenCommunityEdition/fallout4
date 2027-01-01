#pragma once

class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;

class hknpDeactivationStateUtil {
public:
    static void storeReferencePosition(const hkVector4f &, const hkSimdFloat32 &, unsigned int &);
    static void storeReferenceOrientation(const hkQuaternionf &, unsigned int &);
    static void extractReferencePosition(hkVector4f &, const hkSimdFloat32 &, unsigned int &);
    static void extractReferenceOrientation(hkQuaternionf &, unsigned int &);
    static void positionAfterCompression(const hkVector4f &, hkVector4f &, const hkSimdFloat32 &);
    static void orientationAfterCompression(const hkQuaternionf &, hkQuaternionf &);
    static void accumVelocityChange(const hkSimdFloat32 &, short &);
    static void storeAccelerationDirection(const hkVector4f &, unsigned char &);
    static void extractAccelerationDirection(hkVector4f &, unsigned char &);
    static void accumAccelerationChange(const hkSimdFloat32 &, signed char &);
};
