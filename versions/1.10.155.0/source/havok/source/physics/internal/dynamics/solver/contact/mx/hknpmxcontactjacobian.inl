#pragma once

class hkVector4f;

struct hknpContactJacobianCompressedUtil {
    static void unpack(const hkVector4f * packedHalfArray, hkVector4f * v0, hkVector4f * v1, int pairIndex);
    static void unpack(const hkVector4f * packedHalfArray, hkVector4f * v0, hkVector4f * v1);
};
