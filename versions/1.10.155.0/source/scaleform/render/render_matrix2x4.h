#pragma once

namespace Scaleform { namespace Render { template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

template <class T>
class Matrix2x4Data {
public:
    static const unsigned int Rows;
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Scaleform::Render::Matrix2x4Data<T> {
public:
    enum NoInitType {
        NoInit,
    };
    Matrix2x4(T, T, T, T, T, T);
    Matrix2x4(T, T, T, T, T, T, T, T);
    Matrix2x4(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    Matrix2x4(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    Matrix2x4(const T * m);
    Matrix2x4(const Scaleform::Render::Matrix2x4<T> & m);
    Matrix2x4(typename Scaleform::Render::Matrix2x4<T>::NoInitType m);
    Matrix2x4();
    const T & Sx() const;
    T & Sx();
    const T & Shx() const;
    T & Shx();
    const T & Tx() const;
    T & Tx();
    const T & Shy() const;
    T & Shy();
    const T & Sy() const;
    T & Sy();
    const T & Ty() const;
    T & Ty();
    void SetMatrix(const T * m);
    void SetMatrix(T, T, T, T, T, T);
    void SetMatrix(T, T, T, T, T, T, T, T);
    void SetMatrix(const Scaleform::Render::Matrix2x4<T> & m);
    void SetIdentity();
    void SetZero();
    void GetAsFloat2x4(float (*)[4]) const;
    void SetInverse(const Scaleform::Render::Matrix2x4<T> &);
    Scaleform::Render::Matrix2x4<T> GetInverse() const;
    void SetLerp(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, T);
    void Reset();
    void Swap(Scaleform::Render::Matrix2x4<T> *);
    Scaleform::Render::Matrix2x4<T> & Append(const Scaleform::Render::Matrix2x4<T> &);
    Scaleform::Render::Matrix2x4<T> & Append_NonOpt(const Scaleform::Render::Matrix2x4<T> &);
    Scaleform::Render::Matrix2x4<T> & Prepend(const Scaleform::Render::Matrix2x4<T> & m);
    void SetToAppend(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void SetToAppend(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void SetToAppend_NonOpt(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    void SetToAppend_NonOpt(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &);
    Scaleform::Render::Matrix2x4<T> & AppendScaling(Scaleform::Render::Size<T>);
    Scaleform::Render::Matrix2x4<T> & AppendScaling(T, T);
    Scaleform::Render::Matrix2x4<T> & AppendScaling(T);
    Scaleform::Render::Matrix2x4<T> & PrependScaling(Scaleform::Render::Size<T>);
    Scaleform::Render::Matrix2x4<T> & PrependScaling(T, T);
    Scaleform::Render::Matrix2x4<T> & PrependScaling(T);
    Scaleform::Render::Matrix2x4<T> & AppendShearing(T, T);
    Scaleform::Render::Matrix2x4<T> & PrependShearing(T, T);
    Scaleform::Render::Matrix2x4<T> & AppendRotation(T);
    Scaleform::Render::Matrix2x4<T> & PrependRotation(T);
    Scaleform::Render::Matrix2x4<T> & AppendTranslation(T, T);
    Scaleform::Render::Matrix2x4<T> & PrependTranslation(T, T);
    Scaleform::Render::Matrix2x4<T> & SetParlToParl(const T *, const T *);
    Scaleform::Render::Matrix2x4<T> & SetRectToParl(T, T, T, T, const T *);
    Scaleform::Render::Matrix2x4<T> & SetParlToRect(const T *, T, T, T, T);
    Scaleform::Render::Matrix2x4<T> & SetRectToRect(T, T, T, T, T, T, T, T);
    Scaleform::Render::Matrix2x4<T> & Invert();
    bool IsValid() const;
    bool DoesFlip() const;
    T GetDeterminant() const;
    T GetScale() const;
    T GetMaxScale() const;
    void SetXScale(T);
    void SetYScale(T);
    T GetXScale() const;
    T GetYScale() const;
    T GetRotation() const;
    double GetXScaleDouble() const;
    double GetYScaleDouble() const;
    double GetRotationDouble() const;
    bool IsFreeRotation(T) const;
    void Transform(T *, T *) const;
    Scaleform::Render::Point<T> Transform(const Scaleform::Render::Point<T> &) const;
    void Transform(Scaleform::Render::Point<T> *, const Scaleform::Render::Point<T> &) const;
    void Transform2x2(T *, T *) const;
    void TransformVector(Scaleform::Render::Point<T> *, const Scaleform::Render::Point<T> &) const;
    void TransformByInverse(T *, T *) const;
    Scaleform::Render::Point<T> TransformByInverse(const Scaleform::Render::Point<T> &) const;
    void TransformByInverse(Scaleform::Render::Point<T> *, const Scaleform::Render::Point<T> &) const;
    Scaleform::Render::Rect<T> EncloseTransform(const Scaleform::Render::Rect<T> &) const;
    void EncloseTransform(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    void EncloseTransform_NonOpt(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    void SetToAppend_Opt(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, float *);
    void SetToAppend_Opt(const Scaleform::Render::Matrix2x4<T> &, const Scaleform::Render::Matrix2x4<T> &, float *);
    Scaleform::Render::Matrix2x4<T> & Append_Opt(const Scaleform::Render::Matrix2x4<T> &, float *);
    static Scaleform::Render::Matrix2x4<T> Translation(T, T);
    static Scaleform::Render::Matrix2x4<T> Translation(const Scaleform::Render::Point<T> &);
    static Scaleform::Render::Matrix2x4<T> Scaling(Scaleform::Render::Size<T>);
    static Scaleform::Render::Matrix2x4<T> Scaling(T, T);
    static Scaleform::Render::Matrix2x4<T> Scaling(T);
    static Scaleform::Render::Matrix2x4<T> Shearing(T, T);
    static Scaleform::Render::Matrix2x4<T> Rotation(T);
    const Scaleform::Render::Matrix2x4<T> & operator=(const Scaleform::Render::Matrix2x4<T> &);
    const Scaleform::Render::Matrix2x4<T> & operator*=(const Scaleform::Render::Matrix2x4<T> &);
private:
    static float _cos(float);
    static double _cos(double);
    static float _sin(float);
    static double _sin(double);
    static float _tan(float);
    static double _tan(double);
    static float _abs(float);
    static double _abs(double);
    static double _atan2(double, double);
    static float _atan2(float, float);
    static double _sqrt(double arg);
    static float _sqrt(float arg);
public:
    static Scaleform::Render::Matrix2x4<T> Identity;
};

}  // namespace Render

}  // namespace Scaleform
