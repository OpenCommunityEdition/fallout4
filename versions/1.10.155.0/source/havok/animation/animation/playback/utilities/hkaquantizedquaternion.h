#pragma once

class hkQuaternionf;
class hkVector4f;

class hkaQuantizedQuaternion {
public:
    static void packQuaternions48(unsigned short *, const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &);
    static void unpackQuaternions48(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &, const unsigned short *);
};
