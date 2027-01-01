#pragma once

class NiMatrix3;
class NiPoint3;
class NiTransform;
class hkQuaternionf;
class hkRotationf;
class hkTransformf;
class hkVector4f;

class bhkVector4 {
public:
    bhkVector4();
    hkQuaternionf &ToHK(hkQuaternionf &arDst) const;
    hkVector4f &ToHK(hkVector4f &arDst) const;
    void set(float afX, float afY, float afZ, float afW);
    void setZero4();
    void setAll3(float afVal);
    void mul4(float afVal);
    bhkVector4 &NI2HKNSMIGRATION(const NiPoint3 &);
    bhkVector4 &NI2HKMIGRATION(const NiPoint3 &arSrc);
    float fX;
    float fY;
    float fZ;
    float fW;
};

class bhkMatrix3 {
public:
    void setIdentity();
    hkRotationf &ToHK(hkRotationf &arDst) const;
    bhkMatrix3 &NI2HKMIGRATION(const NiMatrix3 &);
    bhkMatrix3 &NI2HKNSMIGRATION(const NiMatrix3 &);
    void Renormalize();
    bhkVector4 Col0;
    bhkVector4 Col1;
    bhkVector4 Col2;
};

class bhkTransform {
public:
    void setIdentity();
    hkTransformf &ToHK(hkTransformf &arDst) const;
    bhkTransform &NI2HKMIGRATION(const NiTransform &);
    bhkMatrix3 Rot;
    bhkVector4 Trans;
};
