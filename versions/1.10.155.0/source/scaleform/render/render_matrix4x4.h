#pragma once
#include <float.h>
#include <math.h>
#include <new>
#include <string.h>
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_point3.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4Data {
public:
    static const unsigned Rows;

    T M[4][4];
};

// Floats are aligned for SSE.
template <>
class Matrix4x4Data<float> {
public:
    static const unsigned Rows;

    __declspec(align(16)) float M[4][4];
};

// A 3D transformation or projection of column vectors: column 3 is the translation.
template <class T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    using Matrix4x4Data<T>::M;

    enum NoInitType {
        NoInit,
    };

    static Matrix4x4<T> Identity;

    Matrix4x4() { SetIdentity(); }
    Matrix4x4(NoInitType) { }
    Matrix4x4(const T *p, int count) { Set(p, count); }
    Matrix4x4(const T (*m)[4]) { Set(m); }
    Matrix4x4(T v1, T v2, T v3, T v4, T v5, T v6, T v7, T v8, T v9, T v10, T v11, T v12, T v13, T v14, T v15, T v16);
    Matrix4x4(const Matrix4x4<T> &m) { Set(m); }
    Matrix4x4(const Matrix2x4<T> &m);
    Matrix4x4(const Matrix3x4<T> &m);

    // The product a * b, which applies b first.
    Matrix4x4(const Matrix4x4<T> &a, const Matrix4x4<T> &b) { MultiplyMatrix(a, b); }
    Matrix4x4(const Matrix4x4<T> &a, const Matrix3x4<T> &b) { MultiplyMatrix(a, b); }
    Matrix4x4(const Matrix4x4<T> &a, const Matrix2x4<T> &b) { MultiplyMatrix(a, b); }
    Matrix4x4(const Matrix3x4<T> &a, const Matrix4x4<T> &b) { MultiplyMatrix(a, b); }
    Matrix4x4(const Matrix2x4<T> &a, const Matrix4x4<T> &b) { MultiplyMatrix(a, b); }

    bool IsValid() const;

    operator T *() { return (T *)M; }
    operator const T *() const { return (const T *)M; }
    operator Matrix3x4<float>();
    T *Data() { return (T *)M; }
    const T *Data() const { return (const T *)M; }
    T operator[](int i) { return ((T *)M)[i]; }
    T operator[](int i) const { return ((const T *)M)[i]; }
    void GetAsFloat2x4(float (*m)[4]) const;
    void GetAsFloat4x4(float (*m)[4]) const;

    void Set(const T *p, int count) { memcpy(M, p, count * sizeof(T)); }
    void Set(const T (*m)[4]);
    void Set(const Matrix4x4<T> &m);
    void Transpose();
    void SetIdentity();
    void Clear() { memset(M, 0, sizeof(M)); }

    T GetXScale() const { return _sqrt(M[0][0] * M[0][0] + M[1][0] * M[1][0] + M[2][0] * M[2][0]); }
    T GetYScale() const { return _sqrt(M[0][1] * M[0][1] + M[1][1] * M[1][1] + M[2][1] * M[2][1]); }
    T GetZScale() const { return _sqrt(M[0][2] * M[0][2] + M[1][2] * M[1][2] + M[2][2] * M[2][2]); }
    void SetXScale(T scale);
    void SetYScale(T scale);
    void SetZScale(T scale);
    void GetScale(T *px, T *py, T *pz) const;
    static Matrix4x4<T> Scaling(T sx, T sy, T sz);

    void GetTranslation(T *px, T *py, T *pz) const {
        *px = Tx();
        *py = Ty();
        *pz = Tz();
    }
    T &Tx() { return M[0][3]; }
    T &Ty() { return M[1][3]; }
    T &Tz() { return M[2][3]; }
    const T &Tx() const { return M[0][3]; }
    const T &Ty() const { return M[1][3]; }
    const T &Tz() const { return M[2][3]; }
    static Matrix4x4<T> Translation(T tx, T ty, T tz);

    void MultiplyMatrix(const Matrix2x4<T> &a, const Matrix4x4<T> &b);
    void MultiplyMatrix(const Matrix3x4<T> &a, const Matrix4x4<T> &b);
    void MultiplyMatrix(const Matrix4x4<T> &a, const Matrix2x4<T> &b);
    void MultiplyMatrix(const Matrix4x4<T> &a, const Matrix3x4<T> &b);
    void MultiplyMatrix(const Matrix4x4<T> &a, const Matrix4x4<T> &b);
    void MultiplyMatrix_NonOpt(const Matrix2x4<T> &a, const Matrix4x4<T> &b);
    void MultiplyMatrix_NonOpt(const Matrix3x4<T> &a, const Matrix4x4<T> &b);
    void MultiplyMatrix_NonOpt(const Matrix4x4<T> &a, const Matrix2x4<T> &b);
    void MultiplyMatrix_NonOpt(const Matrix4x4<T> &a, const Matrix3x4<T> &b);
    void MultiplyMatrix_NonOpt(const Matrix4x4<T> &a, const Matrix4x4<T> &b);

    // Prepend adds a transformation before this one, and Append after it.
    void Prepend(const Matrix4x4<T> &m) {
        Matrix4x4<T> t(*this);
        MultiplyMatrix(t, m);
    }
    void Prepend(const Matrix3x4<T> &m) {
        Matrix4x4<T> t(*this);
        MultiplyMatrix(t, m);
    }
    void Prepend(const Matrix2x4<T> &m) {
        Matrix4x4<T> t(*this);
        MultiplyMatrix(t, m);
    }
    void Append(const Matrix4x4<T> &m) {
        Matrix4x4<T> t(*this);
        MultiplyMatrix(m, t);
    }
    void Append(const Matrix3x4<T> &m) {
        Matrix4x4<T> t(*this);
        MultiplyMatrix(m, t);
    }
    void Append(const Matrix2x4<T> &m) {
        Matrix4x4<T> t(*this);
        MultiplyMatrix(m, t);
    }
    void SetToAppend(const Matrix2x4<T> &m0, const Matrix4x4<T> &m1) { MultiplyMatrix(m1, m0); }
    void SetToAppend(const Matrix3x4<T> &m0, const Matrix4x4<T> &m1) { MultiplyMatrix(m1, m0); }
    void SetToAppend(const Matrix4x4<T> &m0, const Matrix2x4<T> &m1) { MultiplyMatrix(m1, m0); }
    void SetToAppend(const Matrix4x4<T> &m0, const Matrix3x4<T> &m1) { MultiplyMatrix(m1, m0); }
    void SetToAppend(const Matrix4x4<T> &m0, const Matrix4x4<T> &m1) { MultiplyMatrix(m1, m0); }
    void SetToPrepend(const Matrix2x4<T> &m0, const Matrix4x4<T> &m1) { MultiplyMatrix(m0, m1); }
    void SetToPrepend(const Matrix3x4<T> &m0, const Matrix4x4<T> &m1) { MultiplyMatrix(m0, m1); }
    void SetToPrepend(const Matrix4x4<T> &m0, const Matrix2x4<T> &m1) { MultiplyMatrix(m0, m1); }
    void SetToPrepend(const Matrix4x4<T> &m0, const Matrix3x4<T> &m1) { MultiplyMatrix(m0, m1); }
    void SetToPrepend(const Matrix4x4<T> &m0, const Matrix4x4<T> &m1) { MultiplyMatrix(m0, m1); }

    const Matrix4x4<T> &operator=(const Matrix4x4<T> &m) {
        Set(m);
        return *this;
    }

    Matrix4x4<T> GetInverse() const;
    void SetInverse(const Matrix4x4<T> &m) { *this = m.GetInverse(); }
    void Invert() { *this = GetInverse(); }

    void Transform(Point<T> *presult, const Point<T> &p) const {
        T x = M[0][0] * p.x + M[0][1] * p.y + M[0][2] + M[0][3];
        T y = M[1][0] * p.x + M[1][1] * p.y + M[1][2] + M[1][3];
        presult->x = x;
        presult->y = y;
    }
    Point<T> Transform(const Point<T> &p) const {
        return Point<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][2] + M[0][3], M[1][0] * p.x + M[1][1] * p.y + M[1][2] + M[1][3]);
    }
    void Transform(Point3<T> *presult, const Point3<T> &p) const { *presult = Transform(p); }
    Point3<T> Transform(const Point3<T> &p) const {
        return Point3<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3], M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3],
                         M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]);
    }
    // Transforms with the perspective division.
    Point3<T> TransformHomogeneous(const Point3<T> &p) const;
    void TransformHomogeneous(Point3<T> *presult, const Point3<T> &p) const { *presult = TransformHomogeneous(p); }
    void TransformHomogeneousAndScaleCorners(const Rect<T> &bounds, T sx, T sy, T *pdest) const;
    void TransformHomogeneousAndScaleCorners_NonOpt(const Rect<T> &bounds, T sx, T sy, T *pdest) const;
    Point3<T> TransformNormal(const Point3<T> &p) const;
    Point<T> TransformByInverse(const Point<T> &p) const;

    // The bounds of a transformed rectangle.
    void EncloseTransform(Rect<T> *presult, const Rect<T> &r) const;
    Rect<T> EncloseTransform(const Rect<T> &r) const {
        Rect<T> result(Rect<T>::NoInit);
        EncloseTransform(&result, r);
        return result;
    }
    void EncloseTransformHomogeneous(Rect<T> *presult, const Rect<T> &r) const;
    void EncloseTransformHomogeneous_NonOpt(Rect<T> *presult, const Rect<T> &r) const;

    T GetDeterminant() const;

    // Angles are in radians.
    void GetRotation(T *px, T *py, T *pz) const { GetEulerAngles(px, py, pz); }
    static Matrix4x4<T> RotationX(T angle);
    static Matrix4x4<T> RotationY(T angle);
    static Matrix4x4<T> RotationZ(T angle);
    static Matrix4x4<T> Rotation(T angle, const Point3<T> &axis);
    static Matrix4x4<T> Rotation(T angle, const Point3<T> &axis, const Point3<T> &origin);

    // Right and left-handed cameras and projections.
    void ViewRH(const Point3<T> &eyePt, const Point3<T> &lookAtPt, const Point3<T> &upVec);
    void ViewLH(const Point3<T> &eyePt, const Point3<T> &lookAtPt, const Point3<T> &upVec);
    void View(const Point3<T> &eyePt, const Point3<T> &viewDir, const Point3<T> &upVec);
    void PerspectiveRH(T fovY, T aspect, T zNear, T zFar);
    void PerspectiveLH(T fovY, T aspect, T zNear, T zFar);
    void PerspectiveFocalLengthRH(T focalLength, T viewWidth, T viewHeight, T zNear, T zFar);
    void PerspectiveFocalLengthLH(T focalLength, T viewWidth, T viewHeight, T zNear, T zFar);
    void PerspectiveViewVolRH(T viewWidth, T viewHeight, T zNear, T zFar);
    void PerspectiveViewVolLH(T viewWidth, T viewHeight, T zNear, T zFar);
    void PerspectiveOffCenterRH(T dist, T left, T right, T bottom, T top, T zNear, T zFar);
    void PerspectiveOffCenterLH(T dist, T left, T right, T bottom, T top, T zNear, T zFar);
    void OrthoRH(T viewWidth, T viewHeight, T zNear, T zFar);
    void OrthoLH(T viewWidth, T viewHeight, T zNear, T zFar);
    void OrthoOffCenterRH(T left, T right, T bottom, T top, T zNear, T zFar);
    void OrthoOffCenterLH(T left, T right, T bottom, T top, T zNear, T zFar);

private:
    void GetEulerAngles(T *px, T *py, T *pz) const;
    // The determinant of the given three rows and columns.
    T GetMinor(const Matrix4x4<T> &m, const UPInt r0, const UPInt r1, const UPInt r2, const UPInt c0, const UPInt c1, const UPInt c2) const;
    Matrix4x4<T> Adjoint() const;

    static bool _isValid(T v) { return v >= -FLT_MAX && v <= FLT_MAX; }
    static float _cos(float arg) { return cosf(arg); }
    static double _cos(double arg) { return cos(arg); }
    static float _sin(float arg) { return sinf(arg); }
    static double _sin(double arg) { return sin(arg); }
    static float _asin(float arg) { return asinf(arg); }
    static double _asin(double arg) { return asin(arg); }
    static float _atan2(float y, float x) { return atan2f(y, x); }
    static double _atan2(double y, double x) { return atan2(y, x); }
    static float _sqrt(float arg) { return sqrtf(arg); }
    static double _sqrt(double arg) { return sqrt(arg); }
};

template <class T>
class Matrix4x4Ref : public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, 2> {
public:
    void operator=(const Matrix4x4<T> &src) { Matrix4x4<T>::operator=(src); }
};

template <typename T>
inline bool operator==(const Matrix4x4<T> &m1, const Matrix4x4<T> &m2) {
    return memcmp(&m1, &m2, sizeof(Matrix4x4<T>)) == 0;
}

template <typename T>
inline bool operator!=(const Matrix4x4<T> &m1, const Matrix4x4<T> &m2) {
    return memcmp(&m1, &m2, sizeof(Matrix4x4<T>)) != 0;
}

template <typename T>
inline const Matrix4x4<T> operator*(const Matrix4x4<T> &m1, const Matrix4x4<T> &m2) {
    return Matrix4x4<T>(m1, m2);
}

template <typename T>
Matrix4x4<T>::Matrix4x4(T v1, T v2, T v3, T v4, T v5, T v6, T v7, T v8, T v9, T v10, T v11, T v12, T v13, T v14, T v15, T v16) {
    M[0][0] = v1;
    M[0][1] = v2;
    M[0][2] = v3;
    M[0][3] = v4;
    M[1][0] = v5;
    M[1][1] = v6;
    M[1][2] = v7;
    M[1][3] = v8;
    M[2][0] = v9;
    M[2][1] = v10;
    M[2][2] = v11;
    M[2][3] = v12;
    M[3][0] = v13;
    M[3][1] = v14;
    M[3][2] = v15;
    M[3][3] = v16;
}

template <typename T>
Matrix4x4<T>::Matrix4x4(const Matrix2x4<T> &m) {
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
    M[2][0] = 0;
    M[2][1] = 0;
    M[2][2] = 1;
    M[2][3] = 0;
    M[3][0] = 0;
    M[3][1] = 0;
    M[3][2] = 0;
    M[3][3] = 1;
}

template <typename T>
Matrix4x4<T>::Matrix4x4(const Matrix3x4<T> &m) {
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
    M[2][0] = m.M[2][0];
    M[2][1] = m.M[2][1];
    M[2][2] = m.M[2][2];
    M[2][3] = m.M[2][3];
    M[3][0] = 0;
    M[3][1] = 0;
    M[3][2] = 0;
    M[3][3] = 1;
}

template <typename T>
Matrix4x4<T>::operator Matrix3x4<float>() {
    return Matrix3x4<float>((float)M[0][0], (float)M[0][1], (float)M[0][2], (float)M[0][3],
                            (float)M[1][0], (float)M[1][1], (float)M[1][2], (float)M[1][3],
                            (float)M[2][0], (float)M[2][1], (float)M[2][2], (float)M[2][3]);
}

template <typename T>
bool Matrix4x4<T>::IsValid() const {
    return _isValid(M[0][0]) && _isValid(M[0][1]) && _isValid(M[0][2]) && _isValid(M[0][3]) &&
           _isValid(M[1][0]) && _isValid(M[1][1]) && _isValid(M[1][2]) && _isValid(M[1][3]) &&
           _isValid(M[2][0]) && _isValid(M[2][1]) && _isValid(M[2][2]) && _isValid(M[2][3]) &&
           _isValid(M[3][0]) && _isValid(M[3][1]) && _isValid(M[3][2]) && _isValid(M[3][3]);
}

template <typename T>
void Matrix4x4<T>::Set(const T (*m)[4]) {
    M[0][0] = m[0][0];
    M[0][1] = m[0][1];
    M[0][2] = m[0][2];
    M[0][3] = m[0][3];
    M[1][0] = m[1][0];
    M[1][1] = m[1][1];
    M[1][2] = m[1][2];
    M[1][3] = m[1][3];
    M[2][0] = m[2][0];
    M[2][1] = m[2][1];
    M[2][2] = m[2][2];
    M[2][3] = m[2][3];
    M[3][0] = m[3][0];
    M[3][1] = m[3][1];
    M[3][2] = m[3][2];
    M[3][3] = m[3][3];
}

template <typename T>
void Matrix4x4<T>::Set(const Matrix4x4<T> &m) {
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
    M[2][0] = m.M[2][0];
    M[2][1] = m.M[2][1];
    M[2][2] = m.M[2][2];
    M[2][3] = m.M[2][3];
    M[3][0] = m.M[3][0];
    M[3][1] = m.M[3][1];
    M[3][2] = m.M[3][2];
    M[3][3] = m.M[3][3];
}

template <typename T>
void Matrix4x4<T>::SetIdentity() {
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}

template <typename T>
void Matrix4x4<T>::Transpose() {
    *this = Matrix4x4<T>(M[0][0], M[1][0], M[2][0], M[3][0],
                         M[0][1], M[1][1], M[2][1], M[3][1],
                         M[0][2], M[1][2], M[2][2], M[3][2],
                         M[0][3], M[1][3], M[2][3], M[3][3]);
}

template <typename T>
void Matrix4x4<T>::SetXScale(T scale) {
    T t = scale / GetXScale();
    M[0][0] *= t;
    M[1][0] *= t;
    M[2][0] *= t;
}

template <typename T>
void Matrix4x4<T>::SetYScale(T scale) {
    T t = scale / GetYScale();
    M[0][1] *= t;
    M[1][1] *= t;
    M[2][1] *= t;
}

template <typename T>
void Matrix4x4<T>::SetZScale(T scale) {
    T t = scale / GetZScale();
    M[0][2] *= t;
    M[1][2] *= t;
    M[2][2] *= t;
}

template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix2x4<T> &a, const Matrix4x4<T> &b) {
    M[0][0] = a.M[0][0] * b.M[0][0] + a.M[0][1] * b.M[1][0] + a.M[0][2] * b.M[2][0] + a.M[0][3] * b.M[3][0];
    M[0][1] = a.M[0][0] * b.M[0][1] + a.M[0][1] * b.M[1][1] + a.M[0][2] * b.M[2][1] + a.M[0][3] * b.M[3][1];
    M[0][2] = a.M[0][0] * b.M[0][2] + a.M[0][1] * b.M[1][2] + a.M[0][2] * b.M[2][2] + a.M[0][3] * b.M[3][2];
    M[0][3] = a.M[0][0] * b.M[0][3] + a.M[0][1] * b.M[1][3] + a.M[0][2] * b.M[2][3] + a.M[0][3] * b.M[3][3];
    M[1][0] = a.M[1][0] * b.M[0][0] + a.M[1][1] * b.M[1][0] + a.M[1][2] * b.M[2][0] + a.M[1][3] * b.M[3][0];
    M[1][1] = a.M[1][0] * b.M[0][1] + a.M[1][1] * b.M[1][1] + a.M[1][2] * b.M[2][1] + a.M[1][3] * b.M[3][1];
    M[1][2] = a.M[1][0] * b.M[0][2] + a.M[1][1] * b.M[1][2] + a.M[1][2] * b.M[2][2] + a.M[1][3] * b.M[3][2];
    M[1][3] = a.M[1][0] * b.M[0][3] + a.M[1][1] * b.M[1][3] + a.M[1][2] * b.M[2][3] + a.M[1][3] * b.M[3][3];
    M[2][0] = b.M[2][0];
    M[2][1] = b.M[2][1];
    M[2][2] = b.M[2][2];
    M[2][3] = b.M[2][3];
    M[3][0] = b.M[3][0];
    M[3][1] = b.M[3][1];
    M[3][2] = b.M[3][2];
    M[3][3] = b.M[3][3];
}

template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix3x4<T> &a, const Matrix4x4<T> &b) {
    M[0][0] = a.M[0][0] * b.M[0][0] + a.M[0][1] * b.M[1][0] + a.M[0][2] * b.M[2][0] + a.M[0][3] * b.M[3][0];
    M[0][1] = a.M[0][0] * b.M[0][1] + a.M[0][1] * b.M[1][1] + a.M[0][2] * b.M[2][1] + a.M[0][3] * b.M[3][1];
    M[0][2] = a.M[0][0] * b.M[0][2] + a.M[0][1] * b.M[1][2] + a.M[0][2] * b.M[2][2] + a.M[0][3] * b.M[3][2];
    M[0][3] = a.M[0][0] * b.M[0][3] + a.M[0][1] * b.M[1][3] + a.M[0][2] * b.M[2][3] + a.M[0][3] * b.M[3][3];
    M[1][0] = a.M[1][0] * b.M[0][0] + a.M[1][1] * b.M[1][0] + a.M[1][2] * b.M[2][0] + a.M[1][3] * b.M[3][0];
    M[1][1] = a.M[1][0] * b.M[0][1] + a.M[1][1] * b.M[1][1] + a.M[1][2] * b.M[2][1] + a.M[1][3] * b.M[3][1];
    M[1][2] = a.M[1][0] * b.M[0][2] + a.M[1][1] * b.M[1][2] + a.M[1][2] * b.M[2][2] + a.M[1][3] * b.M[3][2];
    M[1][3] = a.M[1][0] * b.M[0][3] + a.M[1][1] * b.M[1][3] + a.M[1][2] * b.M[2][3] + a.M[1][3] * b.M[3][3];
    M[2][0] = a.M[2][0] * b.M[0][0] + a.M[2][1] * b.M[1][0] + a.M[2][2] * b.M[2][0] + a.M[2][3] * b.M[3][0];
    M[2][1] = a.M[2][0] * b.M[0][1] + a.M[2][1] * b.M[1][1] + a.M[2][2] * b.M[2][1] + a.M[2][3] * b.M[3][1];
    M[2][2] = a.M[2][0] * b.M[0][2] + a.M[2][1] * b.M[1][2] + a.M[2][2] * b.M[2][2] + a.M[2][3] * b.M[3][2];
    M[2][3] = a.M[2][0] * b.M[0][3] + a.M[2][1] * b.M[1][3] + a.M[2][2] * b.M[2][3] + a.M[2][3] * b.M[3][3];
    M[3][0] = b.M[3][0];
    M[3][1] = b.M[3][1];
    M[3][2] = b.M[3][2];
    M[3][3] = b.M[3][3];
}

template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix4x4<T> &a, const Matrix2x4<T> &b) {
    M[0][0] = a.M[0][0] * b.M[0][0] + a.M[0][1] * b.M[1][0];
    M[0][1] = a.M[0][0] * b.M[0][1] + a.M[0][1] * b.M[1][1];
    M[0][2] = a.M[0][0] * b.M[0][2] + a.M[0][1] * b.M[1][2] + a.M[0][2];
    M[0][3] = a.M[0][0] * b.M[0][3] + a.M[0][1] * b.M[1][3] + a.M[0][3];
    M[1][0] = a.M[1][0] * b.M[0][0] + a.M[1][1] * b.M[1][0];
    M[1][1] = a.M[1][0] * b.M[0][1] + a.M[1][1] * b.M[1][1];
    M[1][2] = a.M[1][0] * b.M[0][2] + a.M[1][1] * b.M[1][2] + a.M[1][2];
    M[1][3] = a.M[1][0] * b.M[0][3] + a.M[1][1] * b.M[1][3] + a.M[1][3];
    M[2][0] = a.M[2][0] * b.M[0][0] + a.M[2][1] * b.M[1][0];
    M[2][1] = a.M[2][0] * b.M[0][1] + a.M[2][1] * b.M[1][1];
    M[2][2] = a.M[2][0] * b.M[0][2] + a.M[2][1] * b.M[1][2] + a.M[2][2];
    M[2][3] = a.M[2][0] * b.M[0][3] + a.M[2][1] * b.M[1][3] + a.M[2][3];
    M[3][0] = a.M[3][0] * b.M[0][0] + a.M[3][1] * b.M[1][0];
    M[3][1] = a.M[3][0] * b.M[0][1] + a.M[3][1] * b.M[1][1];
    M[3][2] = a.M[3][0] * b.M[0][2] + a.M[3][1] * b.M[1][2] + a.M[3][2];
    M[3][3] = a.M[3][0] * b.M[0][3] + a.M[3][1] * b.M[1][3] + a.M[3][3];
}

template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix4x4<T> &a, const Matrix3x4<T> &b) {
    M[0][0] = a.M[0][0] * b.M[0][0] + a.M[0][1] * b.M[1][0] + a.M[0][2] * b.M[2][0];
    M[0][1] = a.M[0][0] * b.M[0][1] + a.M[0][1] * b.M[1][1] + a.M[0][2] * b.M[2][1];
    M[0][2] = a.M[0][0] * b.M[0][2] + a.M[0][1] * b.M[1][2] + a.M[0][2] * b.M[2][2];
    M[0][3] = a.M[0][0] * b.M[0][3] + a.M[0][1] * b.M[1][3] + a.M[0][2] * b.M[2][3] + a.M[0][3];
    M[1][0] = a.M[1][0] * b.M[0][0] + a.M[1][1] * b.M[1][0] + a.M[1][2] * b.M[2][0];
    M[1][1] = a.M[1][0] * b.M[0][1] + a.M[1][1] * b.M[1][1] + a.M[1][2] * b.M[2][1];
    M[1][2] = a.M[1][0] * b.M[0][2] + a.M[1][1] * b.M[1][2] + a.M[1][2] * b.M[2][2];
    M[1][3] = a.M[1][0] * b.M[0][3] + a.M[1][1] * b.M[1][3] + a.M[1][2] * b.M[2][3] + a.M[1][3];
    M[2][0] = a.M[2][0] * b.M[0][0] + a.M[2][1] * b.M[1][0] + a.M[2][2] * b.M[2][0];
    M[2][1] = a.M[2][0] * b.M[0][1] + a.M[2][1] * b.M[1][1] + a.M[2][2] * b.M[2][1];
    M[2][2] = a.M[2][0] * b.M[0][2] + a.M[2][1] * b.M[1][2] + a.M[2][2] * b.M[2][2];
    M[2][3] = a.M[2][0] * b.M[0][3] + a.M[2][1] * b.M[1][3] + a.M[2][2] * b.M[2][3] + a.M[2][3];
    M[3][0] = a.M[3][0] * b.M[0][0] + a.M[3][1] * b.M[1][0] + a.M[3][2] * b.M[2][0];
    M[3][1] = a.M[3][0] * b.M[0][1] + a.M[3][1] * b.M[1][1] + a.M[3][2] * b.M[2][1];
    M[3][2] = a.M[3][0] * b.M[0][2] + a.M[3][1] * b.M[1][2] + a.M[3][2] * b.M[2][2];
    M[3][3] = a.M[3][0] * b.M[0][3] + a.M[3][1] * b.M[1][3] + a.M[3][2] * b.M[2][3] + a.M[3][3];
}

template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix4x4<T> &a, const Matrix4x4<T> &b) {
    M[0][0] = a.M[0][0] * b.M[0][0] + a.M[0][1] * b.M[1][0] + a.M[0][2] * b.M[2][0] + a.M[0][3] * b.M[3][0];
    M[0][1] = a.M[0][0] * b.M[0][1] + a.M[0][1] * b.M[1][1] + a.M[0][2] * b.M[2][1] + a.M[0][3] * b.M[3][1];
    M[0][2] = a.M[0][0] * b.M[0][2] + a.M[0][1] * b.M[1][2] + a.M[0][2] * b.M[2][2] + a.M[0][3] * b.M[3][2];
    M[0][3] = a.M[0][0] * b.M[0][3] + a.M[0][1] * b.M[1][3] + a.M[0][2] * b.M[2][3] + a.M[0][3] * b.M[3][3];
    M[1][0] = a.M[1][0] * b.M[0][0] + a.M[1][1] * b.M[1][0] + a.M[1][2] * b.M[2][0] + a.M[1][3] * b.M[3][0];
    M[1][1] = a.M[1][0] * b.M[0][1] + a.M[1][1] * b.M[1][1] + a.M[1][2] * b.M[2][1] + a.M[1][3] * b.M[3][1];
    M[1][2] = a.M[1][0] * b.M[0][2] + a.M[1][1] * b.M[1][2] + a.M[1][2] * b.M[2][2] + a.M[1][3] * b.M[3][2];
    M[1][3] = a.M[1][0] * b.M[0][3] + a.M[1][1] * b.M[1][3] + a.M[1][2] * b.M[2][3] + a.M[1][3] * b.M[3][3];
    M[2][0] = a.M[2][0] * b.M[0][0] + a.M[2][1] * b.M[1][0] + a.M[2][2] * b.M[2][0] + a.M[2][3] * b.M[3][0];
    M[2][1] = a.M[2][0] * b.M[0][1] + a.M[2][1] * b.M[1][1] + a.M[2][2] * b.M[2][1] + a.M[2][3] * b.M[3][1];
    M[2][2] = a.M[2][0] * b.M[0][2] + a.M[2][1] * b.M[1][2] + a.M[2][2] * b.M[2][2] + a.M[2][3] * b.M[3][2];
    M[2][3] = a.M[2][0] * b.M[0][3] + a.M[2][1] * b.M[1][3] + a.M[2][2] * b.M[2][3] + a.M[2][3] * b.M[3][3];
    M[3][0] = a.M[3][0] * b.M[0][0] + a.M[3][1] * b.M[1][0] + a.M[3][2] * b.M[2][0] + a.M[3][3] * b.M[3][0];
    M[3][1] = a.M[3][0] * b.M[0][1] + a.M[3][1] * b.M[1][1] + a.M[3][2] * b.M[2][1] + a.M[3][3] * b.M[3][1];
    M[3][2] = a.M[3][0] * b.M[0][2] + a.M[3][1] * b.M[1][2] + a.M[3][2] * b.M[2][2] + a.M[3][3] * b.M[3][2];
    M[3][3] = a.M[3][0] * b.M[0][3] + a.M[3][1] * b.M[1][3] + a.M[3][2] * b.M[2][3] + a.M[3][3] * b.M[3][3];
}

template <typename T>
inline void Matrix4x4<T>::MultiplyMatrix(const Matrix2x4<T> &a, const Matrix4x4<T> &b) {
    MultiplyMatrix_NonOpt(a, b);
}

template <typename T>
inline void Matrix4x4<T>::MultiplyMatrix(const Matrix3x4<T> &a, const Matrix4x4<T> &b) {
    MultiplyMatrix_NonOpt(a, b);
}

template <typename T>
inline void Matrix4x4<T>::MultiplyMatrix(const Matrix4x4<T> &a, const Matrix2x4<T> &b) {
    MultiplyMatrix_NonOpt(a, b);
}

template <typename T>
inline void Matrix4x4<T>::MultiplyMatrix(const Matrix4x4<T> &a, const Matrix3x4<T> &b) {
    MultiplyMatrix_NonOpt(a, b);
}

template <typename T>
inline void Matrix4x4<T>::MultiplyMatrix(const Matrix4x4<T> &a, const Matrix4x4<T> &b) {
    MultiplyMatrix_NonOpt(a, b);
}

// These are written with SSE.
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix2x4<float> &a, const Matrix4x4<float> &b);
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix3x4<float> &a, const Matrix4x4<float> &b);
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4<float> &a, const Matrix2x4<float> &b);
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4<float> &a, const Matrix3x4<float> &b);
template <>
void Matrix4x4<float>::MultiplyMatrix(const Matrix4x4<float> &a, const Matrix4x4<float> &b);
template <>
void Matrix4x4<float>::TransformHomogeneousAndScaleCorners(const Rect<float> &bounds, float sx, float sy, float *pdest) const;
template <>
void Matrix4x4<float>::EncloseTransformHomogeneous(Rect<float> *presult, const Rect<float> &r) const;

template <typename T>
Point3<T> Matrix4x4<T>::TransformHomogeneous(const Point3<T> &p) const {
    const T w = M[3][0] * p.x + M[3][1] * p.y + M[3][2] * p.z + M[3][3];
    return Point3<T>((M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3]) / w,
                     (M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3]) / w,
                     (M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]) / w);
}

template <typename T>
void Matrix4x4<T>::EncloseTransform(Rect<T> *presult, const Rect<T> &r) const {
    Point<T> p1 = Transform(r.TopLeft());
    Point<T> p2 = Transform(r.TopRight());
    Point<T> p3 = Transform(r.BottomRight());
    Point<T> p4 = Transform(r.BottomLeft());
    presult->SetRect(p1, p1);
    presult->ExpandToPoint(p2);
    presult->ExpandToPoint(p3);
    presult->ExpandToPoint(p4);
}

template <typename T>
void Matrix4x4<T>::GetEulerAngles(T *px, T *py, T *pz) const {
    Matrix4x4<T> m(*this);

    // Take the scale out.
    T s = 1 / m.GetXScale();
    m.M[0][0] *= s;
    m.M[1][0] *= s;
    m.M[2][0] *= s;
    s = 1 / m.GetYScale();
    m.M[0][1] *= s;
    m.M[1][1] *= s;
    m.M[2][1] *= s;
    s = 1 / m.GetZScale();
    m.M[0][2] *= s;
    m.M[1][2] *= s;
    m.M[2][2] *= s;

    if (m.M[1][0] > T(0.998)) {  // straight up
        if (py)
            *py = _atan2(m.M[0][2], m.M[2][2]);
        if (pz)
            *pz = T(1.57079632679489661923);
        if (px)
            *px = 0;
    } else if (m.M[1][0] < T(-0.998)) {  // straight down
        if (py)
            *py = _atan2(m.M[0][2], m.M[2][2]);
        if (pz)
            *pz = T(-1.57079632679489661923);
        if (px)
            *px = 0;
    } else {
        if (py)
            *py = _atan2(-m.M[2][0], m.M[0][0]);
        if (px)
            *px = _atan2(-m.M[1][2], m.M[1][1]);
        if (pz)
            *pz = _asin(m.M[1][0]);
    }
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::RotationX(T angle) {
    Matrix4x4<T> result;
    const T cosA = _cos(angle);
    const T sinA = _sin(angle);
    result.M[0][0] = 1;
    result.M[1][0] = 0;
    result.M[2][0] = 0;
    result.M[0][1] = 0;
    result.M[1][1] = cosA;
    result.M[2][1] = sinA;
    result.M[0][2] = 0;
    result.M[1][2] = -sinA;
    result.M[2][2] = cosA;
    return result;
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::RotationY(T angle) {
    Matrix4x4<T> result;
    const T cosA = _cos(angle);
    const T sinA = _sin(angle);
    result.M[0][0] = cosA;
    result.M[1][0] = 0;
    result.M[2][0] = -sinA;
    result.M[0][1] = 0;
    result.M[1][1] = 1;
    result.M[2][1] = 0;
    result.M[0][2] = sinA;
    result.M[1][2] = 0;
    result.M[2][2] = cosA;
    return result;
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::RotationZ(T angle) {
    Matrix4x4<T> result;
    const T cosA = _cos(angle);
    const T sinA = _sin(angle);
    result.M[0][0] = cosA;
    result.M[1][0] = sinA;
    result.M[2][0] = 0;
    result.M[0][1] = -sinA;
    result.M[1][1] = cosA;
    result.M[2][1] = 0;
    result.M[0][2] = 0;
    result.M[1][2] = 0;
    result.M[2][2] = 1;
    return result;
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::Rotation(T angle, const Point3<T> &axis) {
    Matrix4x4<T> result;
    const T c = (T)cosf((float)angle);
    const T s = (T)sinf((float)angle);
    const T t = 1 - c;
    result.M[0][0] = axis.x * axis.x * t + c;
    result.M[0][1] = axis.x * axis.y * t - axis.z * s;
    result.M[0][2] = axis.x * axis.z * t + axis.y * s;
    result.M[1][0] = axis.x * axis.y * t + axis.z * s;
    result.M[1][1] = axis.y * axis.y * t + c;
    result.M[1][2] = axis.y * axis.z * t - axis.x * s;
    result.M[2][0] = axis.x * axis.z * t - axis.y * s;
    result.M[2][1] = axis.y * axis.z * t + axis.x * s;
    result.M[2][2] = axis.z * axis.z * t + c;
    return result;
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::Rotation(T angle, const Point3<T> &axis, const Point3<T> &origin) {
    Matrix4x4<T> m(Rotation(angle, axis), Translation(origin.x, origin.y, origin.z));
    return Matrix4x4<T>(Translation(-origin.x, -origin.y, -origin.z), m);
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::Translation(T tx, T ty, T tz) {
    Matrix4x4<T> result;
    result.Tx() = tx;
    result.Ty() = ty;
    result.Tz() = tz;
    return result;
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::Scaling(T sx, T sy, T sz) {
    Matrix4x4<T> result;
    result.M[0][0] = sx;
    result.M[1][1] = sy;
    result.M[2][2] = sz;
    return result;
}

template <typename T>
void Matrix4x4<T>::ViewRH(const Point3<T> &eyePt, const Point3<T> &lookAtPt, const Point3<T> &upVec) {
    Point3<T> viewDir(eyePt - lookAtPt);
    viewDir.Normalize();
    View(eyePt, viewDir, upVec);
}

template <typename T>
void Matrix4x4<T>::ViewLH(const Point3<T> &eyePt, const Point3<T> &lookAtPt, const Point3<T> &upVec) {
    Point3<T> viewDir(lookAtPt - eyePt);
    viewDir.Normalize();
    View(eyePt, viewDir, upVec);
}

template <typename T>
void Matrix4x4<T>::View(const Point3<T> &eyePt, const Point3<T> &viewDir, const Point3<T> &upVec) {
    Matrix3x4<T> m(Matrix3x4<T>::NoInit);
    m.View(eyePt, viewDir, upVec);
    new (this) Matrix4x4<T>(m);
}

template <typename T>
void Matrix4x4<T>::PerspectiveOffCenterRH(T dist, T left, T right, T bottom, T top, T zNear, T zFar) {
    Clear();
    M[0][0] = 2 * dist / (right - left);
    M[1][1] = 2 * dist / (top - bottom);
    M[2][2] = zFar / (zNear - zFar);
    M[2][3] = zNear * zFar / (zNear - zFar);
    M[0][2] = (left + right) / (right - left);
    M[1][2] = (bottom + top) / (top - bottom);
    M[3][2] = -1;
}

template <typename T>
void Matrix4x4<T>::PerspectiveOffCenterLH(T dist, T left, T right, T bottom, T top, T zNear, T zFar) {
    Clear();
    M[0][0] = 2 * dist / (right - left);
    M[1][1] = 2 * dist / (top - bottom);
    M[2][2] = zFar / (zFar - zNear);
    M[2][3] = zNear * zFar / (zNear - zFar);
    M[0][2] = (left + right) / (left - right);
    M[1][2] = (bottom + top) / (bottom - top);
    M[3][2] = 1;
}

template <typename T>
void Matrix4x4<T>::OrthoOffCenterRH(T left, T right, T bottom, T top, T zNear, T zFar) {
    Clear();
    M[0][0] = 2 / (right - left);
    M[1][1] = 2 / (top - bottom);
    M[2][2] = 1 / (zNear - zFar);
    M[2][3] = zNear / (zNear - zFar);
    M[0][3] = (left + right) / (left - right);
    M[1][3] = (bottom + top) / (bottom - top);
    M[3][3] = 1;
}

template <typename T>
void Matrix4x4<T>::OrthoOffCenterLH(T left, T right, T bottom, T top, T zNear, T zFar) {
    Clear();
    M[0][0] = 2 / (right - left);
    M[1][1] = 2 / (top - bottom);
    M[2][2] = 1 / (zFar - zNear);
    M[2][3] = zNear / (zNear - zFar);
    M[0][3] = (left + right) / (left - right);
    M[1][3] = (bottom + top) / (bottom - top);
    M[3][3] = 1;
}

template <typename T>
T Matrix4x4<T>::GetMinor(const Matrix4x4<T> &m, const UPInt r0, const UPInt r1, const UPInt r2, const UPInt c0, const UPInt c1,
                         const UPInt c2) const {
    return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
           m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
           m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
}

template <typename T>
T Matrix4x4<T>::GetDeterminant() const {
    return M[0][0] * GetMinor(*this, 1, 2, 3, 1, 2, 3) - M[0][1] * GetMinor(*this, 1, 2, 3, 0, 2, 3) +
           M[0][2] * GetMinor(*this, 1, 2, 3, 0, 1, 3) - M[0][3] * GetMinor(*this, 1, 2, 3, 0, 1, 2);
}

template <typename T>
Matrix4x4<T> Matrix4x4<T>::GetInverse() const {
    // Cofactors, from the 2x2 determinants of two rows.
    T s0 = M[2][0] * M[3][1] - M[2][1] * M[3][0];
    T s1 = M[2][0] * M[3][2] - M[2][2] * M[3][0];
    T s2 = M[2][0] * M[3][3] - M[2][3] * M[3][0];
    T s3 = M[2][1] * M[3][2] - M[2][2] * M[3][1];
    T s4 = M[2][1] * M[3][3] - M[2][3] * M[3][1];
    T s5 = M[2][2] * M[3][3] - M[2][3] * M[3][2];
    T t00 = M[1][1] * s5 - M[1][2] * s4 + M[1][3] * s3;
    T t10 = -(M[1][0] * s5 - M[1][2] * s2 + M[1][3] * s1);
    T t20 = M[1][0] * s4 - M[1][1] * s2 + M[1][3] * s0;
    T t30 = -(M[1][0] * s3 - M[1][1] * s1 + M[1][2] * s0);

    T det = t00 * M[0][0] + t10 * M[0][1] + t20 * M[0][2] + t30 * M[0][3];
    if (det == 0)
        return Translation(-M[0][3], -M[1][3], -M[2][3]);
    T invDet = 1 / det;

    T d01 = -(M[0][1] * s5 - M[0][2] * s4 + M[0][3] * s3) * invDet;
    T d11 = (M[0][0] * s5 - M[0][2] * s2 + M[0][3] * s1) * invDet;
    T d21 = -(M[0][0] * s4 - M[0][1] * s2 + M[0][3] * s0) * invDet;
    T d31 = (M[0][0] * s3 - M[0][1] * s1 + M[0][2] * s0) * invDet;

    s0 = M[1][0] * M[3][1] - M[1][1] * M[3][0];
    s1 = M[1][0] * M[3][2] - M[1][2] * M[3][0];
    s2 = M[1][0] * M[3][3] - M[1][3] * M[3][0];
    s3 = M[1][1] * M[3][2] - M[1][2] * M[3][1];
    s4 = M[1][1] * M[3][3] - M[1][3] * M[3][1];
    s5 = M[1][2] * M[3][3] - M[1][3] * M[3][2];
    T d02 = (M[0][1] * s5 - M[0][2] * s4 + M[0][3] * s3) * invDet;
    T d12 = -(M[0][0] * s5 - M[0][2] * s2 + M[0][3] * s1) * invDet;
    T d22 = (M[0][0] * s4 - M[0][1] * s2 + M[0][3] * s0) * invDet;
    T d32 = -(M[0][0] * s3 - M[0][1] * s1 + M[0][2] * s0) * invDet;

    s0 = M[1][0] * M[2][1] - M[1][1] * M[2][0];
    s1 = M[1][0] * M[2][2] - M[1][2] * M[2][0];
    s2 = M[1][0] * M[2][3] - M[1][3] * M[2][0];
    s3 = M[1][1] * M[2][2] - M[1][2] * M[2][1];
    s4 = M[1][1] * M[2][3] - M[1][3] * M[2][1];
    s5 = M[1][2] * M[2][3] - M[1][3] * M[2][2];
    T d03 = -(M[0][1] * s5 - M[0][2] * s4 + M[0][3] * s3) * invDet;
    T d13 = (M[0][0] * s5 - M[0][2] * s2 + M[0][3] * s1) * invDet;
    T d23 = -(M[0][0] * s4 - M[0][1] * s2 + M[0][3] * s0) * invDet;
    T d33 = (M[0][0] * s3 - M[0][1] * s1 + M[0][2] * s0) * invDet;

    return Matrix4x4<T>(t00 * invDet, d01, d02, d03,
                        t10 * invDet, d11, d12, d13,
                        t20 * invDet, d21, d22, d23,
                        t30 * invDet, d31, d32, d33);
}

}  // namespace Render
}  // namespace Scaleform
