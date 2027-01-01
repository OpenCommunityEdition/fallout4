#pragma once

class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;

class hknpDeactivationStateUtil {
public:
    static void storeReferencePosition(const hkVector4f &position, const hkSimdFloat32 &invCellSize, unsigned int &compressedPosition);
    static void storeReferenceOrientation(const hkQuaternionf &orientation, unsigned int &compressedOrientation);
    static void extractReferencePosition(hkVector4f &position, const hkSimdFloat32 &invCellSize, unsigned int &compressedPosition);
    static void extractReferenceOrientation(hkQuaternionf &orientation, unsigned int &compressedOrientation);
    static void positionAfterCompression(const hkVector4f &positionIn, hkVector4f &positionOut, const hkSimdFloat32 &invCellSize);
    static void orientationAfterCompression(const hkQuaternionf &orientationIn, hkQuaternionf &orientationOut);
    static void accumVelocityChange(const hkSimdFloat32 &velocityChange, short &accumulated);
    static void storeAccelerationDirection(const hkVector4f &, unsigned char &);
    static void extractAccelerationDirection(hkVector4f &, unsigned char &);
    static void accumAccelerationChange(const hkSimdFloat32 &, signed char &);
};

#include "havok/physics/physics/dynamics/simulation/deactivation/util/hknpdeactivationstateutil.inl"
