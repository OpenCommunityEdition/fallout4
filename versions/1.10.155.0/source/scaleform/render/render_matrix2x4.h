#pragma once
#include <float.h>
#include <math.h>
#include <string.h>
#include "scaleform/render/render_types2d.h"

namespace Scaleform {
namespace Render {

template <class T>
class Matrix2x4Data {
public:
    static const unsigned Rows;

    T M[2][4];
};

// Floats are aligned for SSE.
template <>
class Matrix2x4Data<float> {
public:
    static const unsigned Rows;

    __declspec(align(16)) float M[2][4];
};

// A 2D transformation: columns 0 and 1 are the linear part and column 3 is the translation. Column 2 is always 0, and makes
// each row a vector for SSE and the shaders.
template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    using Matrix2x4Data<T>::M;

    enum NoInitType {
        NoInit,
    };

    static Matrix2x4<T> Identity;

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(NoInitType) { }
    Matrix2x4(const Matrix2x4<T> &m) { SetMatrix(m); }
    Matrix2x4(const T *m) { SetMatrix(m); }

    // The result of m0, then m1 and m2.
    Matrix2x4(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1) { SetToAppend(m0, m1); }
    Matrix2x4(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, const Matrix2x4<T> &m2) { SetToAppend(m0, m1, m2); }

    Matrix2x4(T v1, T v2, T v3, T v4, T v5, T v6, T v7, T v8) { SetMatrix(v1, v2, v3, v4, v5, v6, v7, v8); }
    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty) { SetMatrix(sx, shx, tx, shy, sy, ty); }

    T &Sx() { return M[0][0]; }
    T &Shx() { return M[0][1]; }
    T &Tx() { return M[0][3]; }
    T &Shy() { return M[1][0]; }
    T &Sy() { return M[1][1]; }
    T &Ty() { return M[1][3]; }

    const T &Sx() const { return M[0][0]; }
    const T &Shx() const { return M[0][1]; }
    const T &Tx() const { return M[0][3]; }
    const T &Shy() const { return M[1][0]; }
    const T &Sy() const { return M[1][1]; }
    const T &Ty() const { return M[1][3]; }

    void SetMatrix(const Matrix2x4<T> &m);
    void SetMatrix(T v1, T v2, T v3, T v4, T v5, T v6, T v7, T v8);
    void SetMatrix(T sx, T shx, T tx, T shy, T sy, T ty);
    void SetMatrix(const T *m);
    void SetIdentity();
    void SetZero() { memset(this, 0, sizeof(Matrix2x4<T>)); }

    void GetAsFloat2x4(float (*m)[4]) const {
        for (unsigned r = 0; r < 2; r++) {
            for (unsigned c = 0; c < 4; c++)
                m[r][c] = (float)M[r][c];
        }
    }

    void SetInverse(const Matrix2x4<T> &m);
    Matrix2x4<T> GetInverse() const {
        Matrix2x4<T> im;
        im.SetInverse(*this);
        return im;
    }

    void SetLerp(const Matrix2x4<T> &m1, const Matrix2x4<T> &m2, T t);

    void Reset() { *this = Identity; }
    void Swap(Matrix2x4<T> *m) { Alg::Swap(*this, *m); }

    // Append adds a transformation after this one, and Prepend before it.
    Matrix2x4<T> &Append(const Matrix2x4<T> &m);
    Matrix2x4<T> &Append_NonOpt(const Matrix2x4<T> &m);
    Matrix2x4<T> &Prepend(const Matrix2x4<T> &m);
    void SetToAppend(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1);
    void SetToAppend(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, const Matrix2x4<T> &m2);
    void SetToAppend_NonOpt(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1);
    void SetToAppend_NonOpt(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, const Matrix2x4<T> &m2);

    Matrix2x4<T> &AppendScaling(T sx, T sy);
    Matrix2x4<T> &AppendScaling(T s) { return AppendScaling(s, s); }
    Matrix2x4<T> &AppendScaling(Size<T> sz) { return AppendScaling(sz.Width, sz.Height); }
    Matrix2x4<T> &PrependScaling(T sx, T sy);
    Matrix2x4<T> &PrependScaling(T s) { return PrependScaling(s, s); }
    Matrix2x4<T> &PrependScaling(Size<T> sz) { return PrependScaling(sz.Width, sz.Height); }
    Matrix2x4<T> &AppendShearing(T shearX, T shearY) { return Append(Shearing(shearX, shearY)); }
    Matrix2x4<T> &PrependShearing(T shearX, T shearY) { return Prepend(Shearing(shearX, shearY)); }
    Matrix2x4<T> &AppendRotation(T angle) { return Append(Rotation(angle)); }
    Matrix2x4<T> &PrependRotation(T angle) { return Prepend(Rotation(angle)); }
    Matrix2x4<T> &AppendTranslation(T dx, T dy) {
        T tx = Tx() + dx;
        T ty = Ty() + dy;
        Tx() = tx;
        Ty() = ty;
        return *this;
    }
    Matrix2x4<T> &PrependTranslation(T dx, T dy) {
        T tx = Tx() + (dy * Shx() + dx * Sx());
        T ty = Ty() + (dx * Shy() + dy * Sy());
        Tx() = tx;
        Ty() = ty;
        return *this;
    }

    // The transformation between parallelograms, which are given by three corners, and rectangles.
    Matrix2x4<T> &SetParlToParl(const T *src, const T *dst);
    Matrix2x4<T> &SetRectToParl(T x1, T y1, T x2, T y2, const T *parl);
    Matrix2x4<T> &SetParlToRect(const T *parl, T x1, T y1, T x2, T y2);
    Matrix2x4<T> &SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2, T dstX1, T dstY1, T dstX2, T dstY2);

    Matrix2x4<T> &Invert() {
        Matrix2x4<T> t(*this);
        SetInverse(t);
        return *this;
    }

    // Whether all elements are numbers.
    bool IsValid() const;
    bool DoesFlip() const { return GetDeterminant() < 0; }

    T GetDeterminant() const { return M[0][0] * M[1][1] - M[0][1] * M[1][0]; }
    T GetScale() const {
        T x = T(0.707106781) * M[0][0] + T(0.707106781) * M[0][1];
        T y = T(0.707106781) * M[1][0] + T(0.707106781) * M[1][1];
        return _sqrt(x * x + y * y);
    }
    T GetMaxScale() const {
        return _sqrt(Alg::Max(M[0][0] * M[0][0] + M[1][0] * M[1][0], M[0][1] * M[0][1] + M[1][1] * M[1][1]));
    }

    void SetXScale(T xscale);
    void SetYScale(T yscale);
    T GetXScale() const { return _sqrt(Sx() * Sx() + Shy() * Shy()); }
    T GetYScale() const { return _sqrt(Shx() * Shx() + Sy() * Sy()); }
    T GetRotation() const { return _atan2(Shy(), Sx()); }
    double GetXScaleDouble() const { return _sqrt((double)Sx() * (double)Sx() + (double)Shy() * (double)Shy()); }
    double GetYScaleDouble() const { return _sqrt((double)Shx() * (double)Shx() + (double)Sy() * (double)Sy()); }
    double GetRotationDouble() const { return _atan2((double)Shy(), (double)Sx()); }

    // Whether the x axis is turned to something between the axes.
    bool IsFreeRotation(T tolerance) const {
        Point<T> p;
        TransformVector(&p, Point<T>(1, 0));
        return _abs(p.x) > tolerance && _abs(p.y) > tolerance;
    }

    void Transform(T *x, T *y) const {
        T tx = *x;
        T ty = *y;
        *x = tx * M[0][0] + ty * M[0][1] + M[0][3];
        *y = tx * M[1][0] + ty * M[1][1] + M[1][3];
    }
    void Transform(Point<T> *presult, const Point<T> &p) const {
        presult->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        presult->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }
    Point<T> Transform(const Point<T> &p) const {
        return Point<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][3], M[1][0] * p.x + M[1][1] * p.y + M[1][3]);
    }

    // Without the translation.
    void Transform2x2(T *x, T *y) const {
        T tx = *x;
        T ty = *y;
        *x = tx * M[0][0] + ty * M[0][1];
        *y = tx * M[1][0] + ty * M[1][1];
    }
    void TransformVector(Point<T> *presult, const Point<T> &v) const {
        presult->x = M[0][0] * v.x + M[0][1] * v.y;
        presult->y = M[1][0] * v.x + M[1][1] * v.y;
    }

    void TransformByInverse(Point<T> *presult, const Point<T> &p) const {
        Matrix2x4<T> m(*this);
        m.Invert();
        m.Transform(presult, p);
    }
    Point<T> TransformByInverse(const Point<T> &p) const {
        Point<T> d;
        TransformByInverse(&d, p);
        return d;
    }
    void TransformByInverse(T *x, T *y) const {
        Point<T> d;
        TransformByInverse(&d, Point<T>(*x, *y));
        *x = d.x;
        *y = d.y;
    }

    // The bounds of the transformed rectangle.
    void EncloseTransform(Rect<T> *pr, const Rect<T> &r) const;
    void EncloseTransform_NonOpt(Rect<T> *pr, const Rect<T> &r) const;
    Rect<T> EncloseTransform(const Rect<T> &r) const {
        Rect<T> d(Rect<T>::NoInit);
        EncloseTransform(&d, r);
        return d;
    }

    // With SSE. pbuffer is for temporary data.
    void SetToAppend_Opt(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, const Matrix2x4<T> &m2, float *pbuffer);
    void SetToAppend_Opt(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, float *pbuffer);
    Matrix2x4<T> &Append_Opt(const Matrix2x4<T> &m, float *pbuffer);

    static Matrix2x4<T> Translation(T x, T y) { return Matrix2x4<T>(1, 0, x, 0, 1, y); }
    static Matrix2x4<T> Translation(const Point<T> &p) { return Matrix2x4<T>(1, 0, p.x, 0, 1, p.y); }
    static Matrix2x4<T> Scaling(T scale) { return Matrix2x4<T>(scale, 0, 0, 0, scale, 0); }
    static Matrix2x4<T> Scaling(T x, T y) { return Matrix2x4<T>(x, 0, 0, 0, y, 0); }
    static Matrix2x4<T> Scaling(Size<T> sz) { return Matrix2x4<T>(sz.Width, 0, 0, 0, sz.Height, 0); }
    static Matrix2x4<T> Shearing(T x, T y) { return Matrix2x4<T>(1, _tan(y), 0, _tan(x), 1, 0); }
    static Matrix2x4<T> Rotation(T angle) {
        const T cosA = _cos(angle);
        const T sinA = _sin(angle);
        return Matrix2x4<T>(cosA, -sinA, 0, sinA, cosA, 0);
    }

    const Matrix2x4<T> &operator=(const Matrix2x4<T> &m) {
        SetMatrix(m);
        return *this;
    }
    const Matrix2x4<T> &operator*=(const Matrix2x4<T> &m) { return Prepend(m); }

private:
    static float _cos(float arg) { return cosf(arg); }
    static double _cos(double arg) { return cos(arg); }
    static float _sin(float arg) { return sinf(arg); }
    static double _sin(double arg) { return sin(arg); }
    static float _tan(float arg) { return tanf(arg); }
    static double _tan(double arg) { return tan(arg); }
    static float _abs(float arg) { return (float)fabs((double)arg); }
    static double _abs(double arg) { return fabs(arg); }
    static float _atan2(float y, float x) { return atan2f(y, x); }
    static double _atan2(double y, double x) { return atan2(y, x); }
    static float _sqrt(float arg) { return sqrtf(arg); }
    static double _sqrt(double arg) { return sqrt(arg); }
};

template <typename T>
inline bool operator==(const Matrix2x4<T> &m1, const Matrix2x4<T> &m2) {
    return memcmp(&m1, &m2, sizeof(Matrix2x4<T>)) == 0;
}

template <typename T>
inline bool operator!=(const Matrix2x4<T> &m1, const Matrix2x4<T> &m2) {
    return memcmp(&m1, &m2, sizeof(Matrix2x4<T>)) != 0;
}

// Multiplication applies the right side first.
template <typename T>
inline const Matrix2x4<T> operator*(const Matrix2x4<T> &m1, const Matrix2x4<T> &m2) {
    Matrix2x4<T> result(Matrix2x4<T>::NoInit);
    result.SetToAppend_NonOpt(m2, m1);
    return result;
}

template <typename T>
inline const Point<T> operator*(const Matrix2x4<T> &m, const Point<T> &p) {
    return m.Transform(p);
}

template <typename T>
void Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m) {
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}

template <typename T>
void Matrix2x4<T>::SetMatrix(T v1, T v2, T v3, T v4, T v5, T v6, T v7, T v8) {
    M[0][0] = v1;
    M[0][1] = v2;
    M[0][2] = v3;
    M[0][3] = v4;
    M[1][0] = v5;
    M[1][1] = v6;
    M[1][2] = v7;
    M[1][3] = v8;
}

template <typename T>
void Matrix2x4<T>::SetMatrix(T sx, T shx, T tx, T shy, T sy, T ty) {
    M[0][0] = sx;
    M[0][1] = shx;
    M[0][2] = 0;
    M[0][3] = tx;
    M[1][0] = shy;
    M[1][1] = sy;
    M[1][2] = 0;
    M[1][3] = ty;
}

template <typename T>
void Matrix2x4<T>::SetMatrix(const T *m) {
    M[0][0] = m[0];
    M[0][1] = m[1];
    M[0][2] = m[2];
    M[0][3] = m[3];
    M[1][0] = m[4];
    M[1][1] = m[5];
    M[1][2] = m[6];
    M[1][3] = m[7];
}

template <typename T>
void Matrix2x4<T>::SetIdentity() {
    M[0][0] = 1;
    M[0][1] = 0;
    M[0][2] = 0;
    M[0][3] = 0;
    M[1][0] = 0;
    M[1][1] = 1;
    M[1][2] = 0;
    M[1][3] = 0;
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::PrependScaling(T sx, T sy) {
    Matrix2x4<T> t(*this);
    SetToAppend_NonOpt(Scaling(sx, sy), t);
    return *this;
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::AppendScaling(T sx, T sy) {
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}

template <typename T>
bool Matrix2x4<T>::IsValid() const {
    for (unsigned r = 0; r < 2; r++) {
        for (unsigned c = 0; c < 4; c++) {
            if (!(M[r][c] >= -FLT_MAX && M[r][c] <= FLT_MAX))
                return false;
        }
    }
    return true;
}

template <typename T>
void Matrix2x4<T>::SetXScale(T xscale) {
    T rot = GetRotation();
    M[0][0] = xscale * _cos(rot);
    M[1][0] = xscale * _sin(rot);
}

template <typename T>
void Matrix2x4<T>::SetYScale(T yscale) {
    T rot = _atan2(-Shx(), Sy());
    M[0][1] = -yscale * _sin(rot);
    M[1][1] = yscale * _cos(rot);
}

template <typename T>
void Matrix2x4<T>::SetToAppend_NonOpt(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1) {
    M[0][0] = m1.M[0][0] * m0.M[0][0] + m1.M[0][1] * m0.M[1][0];
    M[1][0] = m1.M[1][0] * m0.M[0][0] + m1.M[1][1] * m0.M[1][0];
    M[0][1] = m1.M[0][0] * m0.M[0][1] + m1.M[0][1] * m0.M[1][1];
    M[1][1] = m1.M[1][0] * m0.M[0][1] + m1.M[1][1] * m0.M[1][1];
    M[0][2] = 0;
    M[1][2] = 0;
    M[0][3] = m1.M[0][0] * m0.M[0][3] + m1.M[0][1] * m0.M[1][3] + m1.M[0][3];
    M[1][3] = m1.M[1][0] * m0.M[0][3] + m1.M[1][1] * m0.M[1][3] + m1.M[1][3];
}

template <typename T>
void Matrix2x4<T>::SetToAppend_NonOpt(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, const Matrix2x4<T> &m2) {
    SetToAppend_NonOpt(m0, m1);
    Append_NonOpt(m2);
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::Append_NonOpt(const Matrix2x4<T> &m) {
    Matrix2x4<T> t(*this);
    SetToAppend_NonOpt(t, m);
    return *this;
}

template <typename T>
inline void Matrix2x4<T>::SetToAppend(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1) {
    SetToAppend_NonOpt(m0, m1);
}

template <typename T>
inline void Matrix2x4<T>::SetToAppend(const Matrix2x4<T> &m0, const Matrix2x4<T> &m1, const Matrix2x4<T> &m2) {
    SetToAppend_NonOpt(m0, m1, m2);
}

template <typename T>
inline Matrix2x4<T> &Matrix2x4<T>::Append(const Matrix2x4<T> &m) {
    return Append_NonOpt(m);
}

template <typename T>
inline Matrix2x4<T> &Matrix2x4<T>::Prepend(const Matrix2x4<T> &m) {
    Matrix2x4<T> t(*this);
    SetToAppend(m, t);
    return *this;
}

template <typename T>
inline void Matrix2x4<T>::EncloseTransform(Rect<T> *pr, const Rect<T> &r) const {
    EncloseTransform_NonOpt(pr, r);
}

// For float these use SSE where the processor has it.
template <>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float> &m0, const Matrix2x4<float> &m1);
template <>
void Matrix2x4<float>::SetToAppend(const Matrix2x4<float> &m0, const Matrix2x4<float> &m1, const Matrix2x4<float> &m2);
template <>
Matrix2x4<float> &Matrix2x4<float>::Append(const Matrix2x4<float> &m);
template <>
void Matrix2x4<float>::EncloseTransform(Rect<float> *pr, const Rect<float> &r) const;

template <typename T>
void Matrix2x4<T>::SetLerp(const Matrix2x4<T> &m1, const Matrix2x4<T> &m2, T t) {
    M[0][0] = m1.M[0][0] + (m2.M[0][0] - m1.M[0][0]) * t;
    M[1][0] = m1.M[1][0] + (m2.M[1][0] - m1.M[1][0]) * t;
    M[0][1] = m1.M[0][1] + (m2.M[0][1] - m1.M[0][1]) * t;
    M[1][1] = m1.M[1][1] + (m2.M[1][1] - m1.M[1][1]) * t;
    M[0][2] = m1.M[0][2] + (m2.M[0][2] - m1.M[0][2]) * t;
    M[1][2] = m1.M[1][2] + (m2.M[1][2] - m1.M[1][2]) * t;
    M[0][3] = m1.M[0][3] + (m2.M[0][3] - m1.M[0][3]) * t;
    M[1][3] = m1.M[1][3] + (m2.M[1][3] - m1.M[1][3]) * t;
}

template <typename T>
void Matrix2x4<T>::EncloseTransform_NonOpt(Rect<T> *pr, const Rect<T> &r) const {
    Point<T> p1 = Transform(r.TopLeft());
    Point<T> p2 = Transform(r.TopRight());
    Point<T> p3 = Transform(r.BottomRight());
    Point<T> p4 = Transform(r.BottomLeft());
    pr->SetRect(Alg::Min(Alg::Min(p1.x, p2.x), Alg::Min(p3.x, p4.x)), Alg::Min(Alg::Min(p1.y, p2.y), Alg::Min(p3.y, p4.y)),
                Alg::Max(Alg::Max(p1.x, p2.x), Alg::Max(p3.x, p4.x)), Alg::Max(Alg::Max(p1.y, p2.y), Alg::Max(p3.y, p4.y)));
}

template <typename T>
void Matrix2x4<T>::SetInverse(const Matrix2x4<T> &m) {
    T det = m.GetDeterminant();
    if (det == 0) {
        // Not invertible: take back the translation at least.
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    } else {
        T invDet = T(1) / det;
        M[0][0] = m.M[1][1] * invDet;
        M[1][1] = m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][2] = 0;
        M[1][2] = 0;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::SetParlToParl(const T *src, const T *dst) {
    Matrix2x4<T> m(NoInit);
    SetMatrix(src[2] - src[0], src[4] - src[0], src[0], src[3] - src[1], src[5] - src[1], src[1]);
    m.SetMatrix(dst[2] - dst[0], dst[4] - dst[0], dst[0], dst[3] - dst[1], dst[5] - dst[1], dst[1]);
    Invert();
    Append(m);
    return *this;
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::SetRectToParl(T x1, T y1, T x2, T y2, const T *parl) {
    T src[6];
    src[0] = x1;
    src[1] = y1;
    src[2] = x2;
    src[3] = y1;
    src[4] = x2;
    src[5] = y2;
    return SetParlToParl(src, parl);
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::SetParlToRect(const T *parl, T x1, T y1, T x2, T y2) {
    T dst[6];
    dst[0] = x1;
    dst[1] = y1;
    dst[2] = x2;
    dst[3] = y1;
    dst[4] = x2;
    dst[5] = y2;
    return SetParlToParl(parl, dst);
}

template <typename T>
Matrix2x4<T> &Matrix2x4<T>::SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2, T dstX1, T dstY1, T dstX2, T dstY2) {
    T src[6];
    T dst[6];
    src[0] = srcX1;
    src[1] = srcY1;
    src[2] = srcX2;
    src[3] = srcY1;
    src[4] = srcX2;
    src[5] = srcY2;
    dst[0] = dstX1;
    dst[1] = dstY1;
    dst[2] = dstX2;
    dst[3] = dstY1;
    dst[4] = dstX2;
    dst[5] = dstY2;
    return SetParlToParl(src, dst);
}

}  // namespace Render
}  // namespace Scaleform
