#pragma once
#include <directxmath.h>
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/nipoint4.h"

class NiMatrix3;
class NiPoint3;
class NiPoint3A;
class NiStream;

class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3 & aRhs);
    NiMatrix3(const __m128 & col0, const __m128 & col1, const __m128 & col2);
    NiMatrix3(const NiPoint3 & col0, const NiPoint3 & col1, const NiPoint3 & col2);
    NiMatrix3(bool aRhs);
    NiMatrix3();
    void GetRow(unsigned int uiRow, float * row) const;
    void GetRow(unsigned int uiRow, float & f0, float & f1, float & f2) const;
    void GetRow(unsigned int uiRow, NiPoint3 & row) const;
    void SetRow(unsigned int uiRow, const float * row);
    void SetRow(unsigned int uiRow, float f0, float f1, float f2);
    void SetRow(unsigned int uiRow, const NiPoint3 & row);
    void GetCol(unsigned int uiCol, NiPoint3A & col) const;
    void GetCol(unsigned int uiCol, float * col) const;
    void GetCol(unsigned int uiCol, float & f0, float & f1, float & f2) const;
    void GetCol(unsigned int uiCol, NiPoint3 & col) const;
    void SetCol(unsigned int uiCol, const NiPoint3A & col);
    void SetCol(unsigned int uiCol, const float * col);
    void SetCol(unsigned int uiCol, float f0, float f1, float f2);
    void SetCol(unsigned int uiCol, const NiPoint3 & col);
    float GetEntry(unsigned int uiRow, unsigned int uiCol) const;
    void SetEntry(unsigned int uiRow, unsigned int uiCol, float fEntry);
    void MakeZero();
    void MakeIdentity();
    void MakeDiagonal(float fDiag0, float fDiag1, float fDiag2);
    void MakeXRotation(float fAngle);
    void MakeYRotation(float fAngle);
    void MakeZRotation(float fAngle);
    void MakeZRotationQ(float);
    void MakeRotation(float fAngle, const NiPoint3 & axis);
    void MakeRotation(float fAngle, float x, float y, float z);
    bool operator==(const NiMatrix3 & mat) const;
    bool operator!=(const NiMatrix3 & mat) const;
    NiMatrix3 operator+(const NiMatrix3 &) const;
    NiMatrix3 operator-(const NiMatrix3 &) const;
    NiPoint3A operator*(const NiPoint3A & pt) const;
    NiPoint3A operator*(const NiPoint3 & pt) const;
    NiMatrix3 operator*(float pt) const;
    NiMatrix3 operator*(const NiMatrix3 & pt) const;
    void MultiplyTranspose(const NiPoint3A & arSrc, NiPoint3A & arDest) const;
    void MultiplyTranspose(const NiPoint3 & arSrc, NiPoint3 & arDest) const;
    bool Inverse(NiMatrix3 & inv) const;
    NiMatrix3 Inverse() const;
    NiMatrix3 & Transpose(NiMatrix3 & arTrans) const;
    NiMatrix3 Transpose() const;
    bool CloseEnough(const NiMatrix3 & arSrc, float afEpsilon) const;
    NiMatrix3 Congruence(const NiMatrix3 & rot) const;
    void ExtractAngleAndAxis(float & fAngle, float & fX, float & fY, float & fZ) const;
    bool ToEulerAnglesXYZ(float & rfXAngle, float & rfYAngle, float & rfZAngle) const;
    bool ToEulerAnglesXZY(float & rfXAngle, float & rfZAngle, float & rfYAngle) const;
    bool ToEulerAnglesYXZ(float & rfYAngle, float & rfXAngle, float & rfZAngle) const;
    bool ToEulerAnglesYZX(float & rfYAngle, float & rfZAngle, float & rfXAngle) const;
    bool ToEulerAnglesZYX(float & rfZAngle, float & rfYAngle, float & rfXAngle) const;
    bool SlowToEulerAngleXYZ(NiPoint3 & aOutAngle) const;
    bool SlowToEulerAngleZXY(NiPoint3 & aOutAngle) const;
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    void FromEulerAnglesXZY(float fXAngle, float fZAngle, float fYAngle);
    void FromEulerAnglesYXZ(float fYAngle, float fXAngle, float fZAngle);
    void FromEulerAnglesYZX(float fYAngle, float fZAngle, float fXAngle);
    void FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle);
    bool Reorthogonalize();
    NiMatrix3 TransposeTimes(const NiMatrix3 & mat) const;
    static void TransformVertices(const NiMatrix3 & rot, const NiPoint3 & trn, unsigned int uiVertexCount, const NiPoint3 * pInVertex, NiPoint3 * pOutVertex);
    static void TransformNormals(const NiMatrix3 & rot, unsigned int uiNormalCount, const NiPoint3A * pInNormal, NiPoint3A * pOutNormal);
    static void TransformNormals(const NiMatrix3 & rot, unsigned int uiNormalCount, const NiPoint3 * pInNormal, NiPoint3 * pOutNormal);
    static void TransformVerticesAndNormals(const NiMatrix3 & rot, const NiPoint3 & trn, unsigned int uiCount, const NiPoint3 * pInVertex, NiPoint3 * pOutVertex, const NiPoint3 * pInNormal, NiPoint3 * pOutNormal);
    void TransformVectors(unsigned short uiVerts, const NiPoint3 * pModel, NiPoint3 * pWorld) const;
    void EigenSolveSymmetric(float * afEigenvalue, NiPoint3 * akEigenvector);
    bool ToEulerAnglesZXY(float & rfZAngle, float & rfXAngle, float & rfYAngle) const;
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
    void Snap();
    void LoadBinary(NiStream & stream);
    void SaveBinary(NiStream & stream);
    __m128 QXMCol(unsigned int auiIndex) const;
    void SetXMCol(unsigned int auiIndex, const __m128 & arRow);
    void Scale(float, float, float);
    DirectX::XMMATRIX XMLoad() const;
    void XMStore(const DirectX::XMMATRIX & arSource);
    float Determinant();
    void Verify() const;
protected:
    bool Tridiagonal(float * afDiag, float * afSubd);
    bool QLAlgorithm(float * afDiag, float * afSubd);
public:
    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;
protected:
    NiPoint4 m_pEntry[3];  // 0x0
};
