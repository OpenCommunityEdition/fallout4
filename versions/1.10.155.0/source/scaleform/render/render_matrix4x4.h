#pragma once
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace Render { template <class T> class Matrix2x4; template <class T> class Matrix3x4; template <class T> class Matrix4x4; template <class T> class Point3; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace Render {

template <class T>
class Matrix4x4Data {
public:
    static const unsigned int Rows;
    T M[4][4];
};

// Floats are aligned for SSE.
template <>
class Matrix4x4Data<float> {
public:
    static const unsigned int Rows;

    __declspec(align(16)) float M[4][4];
};

template <class T>
class Matrix4x4 : public Scaleform::Render::Matrix4x4Data<T> {
public:
    enum NoInitType {
        NoInit,
    };
    Matrix4x4(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix3x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix3x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix3x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix2x4<T> &);
    Matrix4x4(const Scaleform::Render::Matrix4x4<T> &);
    Matrix4x4(T, T, T, T, T, T, T, T, T, T, T, T, T, T, T, T);
    Matrix4x4(const T (*)[4]);
    Matrix4x4(const T *, int);
    Matrix4x4();
    Matrix4x4(typename Scaleform::Render::Matrix4x4<T>::NoInitType);
    bool IsValid() const;
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
    const T * Data() const;
    T * Data();
    T operator[](int) const;
    T operator[](int);
    void GetAsFloat2x4(float (*)[4]) const;
    void GetAsFloat4x4(float (*)[4]) const;
    void Set(const Scaleform::Render::Matrix4x4<T> &);
    void Set(const T (*)[4]);
    void Set(const T *, int);
    void Transpose();
    void SetIdentity();
    void Clear();
    T GetXScale() const;
    T GetYScale() const;
    T GetZScale() const;
    void SetXScale(T);
    void SetYScale(T);
    void SetZScale(T);
    void GetScale(T *, T *, T *) const;
    static Scaleform::Render::Matrix4x4<T> Scaling(T, T, T);
    void GetTranslation(T *, T *, T *) const;
    const T & Tx() const;
    T & Tx();
    const T & Ty() const;
    T & Ty();
    const T & Tz() const;
    T & Tz();
    static Scaleform::Render::Matrix4x4<T> Translation(T, T, T);
    void MultiplyMatrix(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void MultiplyMatrix(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void MultiplyMatrix(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix3x4<T> &);
    void MultiplyMatrix(const Scaleform::Render::Matrix3x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void MultiplyMatrix(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void MultiplyMatrix_NonOpt(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void MultiplyMatrix_NonOpt(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void MultiplyMatrix_NonOpt(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix3x4<T> &);
    void MultiplyMatrix_NonOpt(const Scaleform::Render::Matrix3x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void MultiplyMatrix_NonOpt(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void Prepend(const Scaleform::Render::Matrix2x4<T> &);
    void Prepend(const Scaleform::Render::Matrix3x4<T> &);
    void Prepend(const Scaleform::Render::Matrix4x4<T> &);
    void Append(const Scaleform::Render::Matrix2x4<T> &);
    void Append(const Scaleform::Render::Matrix3x4<T> &);
    void Append(const Scaleform::Render::Matrix4x4<T> &);
    void SetToAppend(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void SetToAppend(const Scaleform::Render::Matrix3x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void SetToAppend(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void SetToAppend(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix3x4<T> &);
    void SetToAppend(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void SetToPrepend(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void SetToPrepend(const Scaleform::Render::Matrix3x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    void SetToPrepend(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void SetToPrepend(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix3x4<T> &);
    void SetToPrepend(const Scaleform::Render::Matrix4x4<T> &, const Scaleform::Render::Matrix4x4<T> &);
    const Scaleform::Render::Matrix4x4<T> & operator=(const Scaleform::Render::Matrix4x4<T> &);
    Scaleform::Render::Matrix4x4<T> GetInverse() const;
    void SetInverse(const Scaleform::Render::Matrix4x4<T> &);
    void Invert();
    Scaleform::Render::Point<T> Transform(const Scaleform::Render::Point<T> &) const;
    void Transform(Scaleform::Render::Point<T> *, const Scaleform::Render::Point<T> &) const;
    Scaleform::Render::Point3<T> Transform(const Scaleform::Render::Point3<T> &) const;
    void Transform(Scaleform::Render::Point3<T> *, const Scaleform::Render::Point3<T> &) const;
    Scaleform::Render::Point3<T> TransformHomogeneous(const Scaleform::Render::Point3<T> &) const;
    void TransformHomogeneous(Scaleform::Render::Point3<T> *, const Scaleform::Render::Point3<T> &) const;
    Scaleform::Render::Point3<T> TransformNormal(const Scaleform::Render::Point3<T> &) const;
    void TransformHomogeneousAndScaleCorners(const Scaleform::Render::Rect<T> &, T, T, T *) const;
    void TransformHomogeneousAndScaleCorners_NonOpt(const Scaleform::Render::Rect<T> &, T, T, T *) const;
    Scaleform::Render::Point<T> TransformByInverse(const Scaleform::Render::Point<T> &) const;
    Scaleform::Render::Rect<T> EncloseTransform(const Scaleform::Render::Rect<T> &) const;
    void EncloseTransform(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    void EncloseTransformHomogeneous(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    void EncloseTransformHomogeneous_NonOpt(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    T GetDeterminant() const;
    void GetRotation(T *, T *, T *) const;
    static Scaleform::Render::Matrix4x4<T> RotationX(T);
    static Scaleform::Render::Matrix4x4<T> RotationY(T);
    static Scaleform::Render::Matrix4x4<T> RotationZ(T);
    static Scaleform::Render::Matrix4x4<T> Rotation(T, const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &);
    static Scaleform::Render::Matrix4x4<T> Rotation(T, const Scaleform::Render::Point3<T> &);
    void ViewRH(const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &);
    void ViewLH(const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &);
    void View(const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &);
    void PerspectiveRH(T, T, T, T);
    void PerspectiveLH(T, T, T, T);
    void PerspectiveFocalLengthRH(T, T, T, T, T);
    void PerspectiveFocalLengthLH(T, T, T, T, T);
    void PerspectiveViewVolRH(T, T, T, T);
    void PerspectiveViewVolLH(T, T, T, T);
    void PerspectiveOffCenterLH(T, T, T, T, T, T, T);
    void PerspectiveOffCenterRH(T, T, T, T, T, T, T);
    void OrthoRH(T, T, T, T);
    void OrthoLH(T, T, T, T);
    void OrthoOffCenterRH(T, T, T, T, T, T);
    void OrthoOffCenterLH(T, T, T, T, T, T);
private:
    void GetEulerAngles(T *, T *, T *) const;
    T GetMinor(const Scaleform::Render::Matrix4x4<T> &, const unsigned __int64, const unsigned __int64, const unsigned __int64, const unsigned __int64, const unsigned __int64, const unsigned __int64) const;
    Scaleform::Render::Matrix4x4<T> Adjoint() const;
public:
    static Scaleform::Render::Matrix4x4<T> Identity;
};

template <class T>
class Matrix4x4Ref : public Scaleform::Render::Matrix4x4<T>, public Scaleform::RefCountBase<Scaleform::Render::Matrix4x4<T>, 2> {
public:
    void operator=(const Scaleform::Render::Matrix4x4<T> &src) { Scaleform::Render::Matrix4x4<T>::operator=(src); }
};

}  // namespace Render

}  // namespace Scaleform
