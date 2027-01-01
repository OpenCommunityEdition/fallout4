#pragma once
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

// The units of the old files, which were written with Havok 2012.
namespace bhkMigrationConvert {

static float fHkScaleConversionSC = 0.1f;
static float fHk2BSScaleSC = 69.99125f;
static float fBS2HkScaleSC = 1.0f / fHk2BSScaleSC;

}  // namespace bhkMigrationConvert

// Vectors as they are in a file: without the alignment that Havok's own need.
class bhkVector4 {
public:
    bhkVector4() : fX(0.0f), fY(0.0f), fZ(0.0f), fW(0.0f) {}

    hkQuaternionf &ToHK(hkQuaternionf &arDst) const {
        arDst.set(fX, fY, fZ, fW);
        return arDst;
    }

    hkVector4f &ToHK(hkVector4f &arDst) const {
        arDst.set(fX, fY, fZ, fW);
        return arDst;
    }

    void set(float afX, float afY, float afZ, float afW) { fX = afX; fY = afY; fZ = afZ; fW = afW; }
    void setZero4() { fX = 0.0f; fY = 0.0f; fZ = 0.0f; fW = 0.0f; }
    void setAll3(float afVal) { fX = afVal; fY = afVal; fZ = afVal; }
    void mul4(float afVal) { fX *= afVal; fY *= afVal; fZ *= afVal; fW *= afVal; }

    bhkVector4 &operator=(const hkQuaternionf &arSrc) {
        fX = arSrc.m_vec(0); fY = arSrc.m_vec(1); fZ = arSrc.m_vec(2); fW = arSrc.m_vec(3);
        return *this;
    }

    bhkVector4 &operator=(const hkVector4f &arSrc) {
        fX = arSrc.getSimdAt(0).getReal(); fY = arSrc.getSimdAt(1).getReal(); fZ = arSrc.getSimdAt(2).getReal(); fW = arSrc.getSimdAt(3).getReal();
        return *this;
    }

    bhkVector4 &NI2HKNSMIGRATION(const NiPoint3 &arSrc) {
        set(arSrc.x, arSrc.y, arSrc.z, 0.0f);
        return *this;
    }

    bhkVector4 &NI2HKMIGRATION(const NiPoint3 &arSrc) {
        set(arSrc.x * bhkMigrationConvert::fBS2HkScaleSC, arSrc.y * bhkMigrationConvert::fBS2HkScaleSC, arSrc.z * bhkMigrationConvert::fBS2HkScaleSC, 0.0f);
        return *this;
    }

    float fX;
    float fY;
    float fZ;
    float fW;
};

class bhkMatrix3 {
public:
    void setIdentity() {
        Col0.setZero4();
        Col1.setZero4();
        Col2.setZero4();

        Col0.fX = 1.0f;
        Col1.fY = 1.0f;
        Col2.fZ = 1.0f;
    }

    hkRotationf &ToHK(hkRotationf &arDst) const {
        Col0.ToHK(arDst.getColumn(0));
        Col1.ToHK(arDst.getColumn(1));
        Col2.ToHK(arDst.getColumn(2));
        return arDst;
    }

    bhkMatrix3 &operator=(const hkRotationf &arSrc) {
        Col0 = arSrc.getColumn(0);
        Col1 = arSrc.getColumn(1);
        Col2 = arSrc.getColumn(2);
        return *this;
    }

    bhkMatrix3 &NI2HKMIGRATION(const NiMatrix3 &);
    bhkMatrix3 &NI2HKNSMIGRATION(const NiMatrix3 &);

    void Renormalize() {
        hkRotationf rot;
        ToHK(rot);
        rot.renormalize();
        *this = rot;
    }

    bhkVector4 Col0;
    bhkVector4 Col1;
    bhkVector4 Col2;
};

class bhkTransform {
public:
    void setIdentity() { Rot.setIdentity(); Trans.setZero4(); }

    hkTransformf &ToHK(hkTransformf &arDst) const {
        Rot.ToHK(arDst.getRotation());
        Trans.ToHK(arDst.getTranslation());
        return arDst;
    }

    bhkTransform &operator=(const hkTransformf &arSrc) {
        Rot = arSrc.getRotation();
        Trans = arSrc.getTranslation();
        return *this;
    }

    bhkTransform &NI2HKMIGRATION(const NiTransform &);

    bhkMatrix3 Rot;
    bhkVector4 Trans;
};

inline float HK2NIMIGRATION(float afhk) {
    return afhk * bhkMigrationConvert::fHk2BSScaleSC;
}

inline float NI2HKMIGRATION(float afBS) {
    return afBS * bhkMigrationConvert::fBS2HkScaleSC;
}

// The functions with NS in their name do not scale.
inline NiPoint3 &HK2NIMIGRATION(NiPoint3 &arNiP, const hkVector4f &arhkV) {
    arNiP.x = HK2NIMIGRATION(arhkV.getSimdAt(0).getReal()); arNiP.y = HK2NIMIGRATION(arhkV.getSimdAt(1).getReal()); arNiP.z = HK2NIMIGRATION(arhkV.getSimdAt(2).getReal());
    return arNiP;
}

inline NiPoint3 &HK2NINSMIGRATION(NiPoint3 &arNiP, const hkVector4f &arhkV) {
    arNiP.x = arhkV.getSimdAt(0).getReal(); arNiP.y = arhkV.getSimdAt(1).getReal(); arNiP.z = arhkV.getSimdAt(2).getReal();
    return arNiP;
}

inline hkVector4f &NI2HKMIGRATION(hkVector4f &arhkV, const NiPoint3 &arNiP) {
    arhkV(0) = NI2HKMIGRATION(arNiP.x); arhkV(1) = NI2HKMIGRATION(arNiP.y); arhkV(2) = NI2HKMIGRATION(arNiP.z); arhkV(3) = 0.0f;
    return arhkV;
}

inline hkVector4f &NI2HKNSMIGRATION(hkVector4f &arhkV, const NiPoint3 &arNiP) {
    arhkV(0) = arNiP.x; arhkV(1) = arNiP.y; arhkV(2) = arNiP.z; arhkV(3) = 0.0f;
    return arhkV;
}

inline NiQuaternion &HK2NIMIGRATION(NiQuaternion &arNiQ, const hkQuaternionf &arhkQ) {
    arNiQ.SetX(arhkQ.m_vec(0)); arNiQ.SetY(arhkQ.m_vec(1)); arNiQ.SetZ(arhkQ.m_vec(2)); arNiQ.SetW(arhkQ.m_vec(3));
    return arNiQ;
}

inline hkQuaternionf &NI2HKMIGRATION(hkQuaternionf &arhkQ, const NiQuaternion &arNiQ) {
    arhkQ.m_vec(0) = arNiQ.GetX(); arhkQ.m_vec(1) = arNiQ.GetY();
    arhkQ.m_vec(2) = arNiQ.GetZ(); arhkQ.m_vec(3) = arNiQ.GetW();
    return arhkQ;
}

inline NiMatrix3 &HK2NIMIGRATION(NiMatrix3 &arNiRot, const hkRotationf &arhkRot) {
    for (unsigned int ui = 0; ui < 3; ui++) {
        NiPoint3 col;
        HK2NINSMIGRATION(col, arhkRot.getColumn(ui));
        arNiRot.SetCol(ui, col);
    }
    return arNiRot;
}

inline hkRotationf &NI2HKMIGRATION(hkRotationf &arhkRot, const NiMatrix3 &arNiRot) {
    for (unsigned int ui = 0; ui < 3; ui++) {
        NiPoint3 col;
        arNiRot.GetCol(ui, col);
        NI2HKNSMIGRATION(arhkRot.getColumn(ui), col);
    }
    return arhkRot;
}

inline NiTransform &HK2NIMIGRATION(NiTransform &arNiTran, const hkTransformf &arhkTran) {
    HK2NIMIGRATION(arNiTran.m_Rotate, arhkTran.getRotation());
    HK2NIMIGRATION(arNiTran.m_Translate, arhkTran.getTranslation());
    return arNiTran;
}

inline hkTransformf &NI2HKMIGRATION(hkTransformf &arhkTran, const NiTransform &arNiTran) {
    NI2HKMIGRATION(arhkTran.getRotation(), arNiTran.m_Rotate);
    hkVector4f trans;
    NI2HKMIGRATION(trans, arNiTran.m_Translate);
    arhkTran.setTranslation(trans);
    return arhkTran;
}
