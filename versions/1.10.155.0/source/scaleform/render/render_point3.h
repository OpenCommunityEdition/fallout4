#pragma once

namespace Scaleform { namespace Render { template <class T> class Point3; }}

namespace Scaleform {

namespace Render {

template <class T>
class Point3 {
public:
    Point3(const Scaleform::Render::Point3<T> &);
    Point3(T, T, T);
    Point3(T);
    Point3();
    void SetPoint(const Scaleform::Render::Point3<T> &);
    void SetPoint(T, T, T);
    void SetPoint(T);
    void Clear();
    Scaleform::Render::Point3<T> & Offset(T, T, T);
    Scaleform::Render::Point3<T> & Offset(T);
    Scaleform::Render::Point3<T> & Offset(const Scaleform::Render::Point3<T> &);
    Scaleform::Render::Point3<T> & Mul(T, T, T);
    Scaleform::Render::Point3<T> & Mul(T);
    Scaleform::Render::Point3<T> & Mul(const Scaleform::Render::Point3<T> &);
    Scaleform::Render::Point3<T> & Div(T, T, T);
    Scaleform::Render::Point3<T> & Div(T);
    Scaleform::Render::Point3<T> & Div(const Scaleform::Render::Point3<T> &);
    T DistanceSquared() const;
    T DistanceSquared(const Scaleform::Render::Point3<T> &) const;
    T DistanceSquared(T, T, T) const;
    T Distance() const;
    T Distance(const Scaleform::Render::Point3<T> &) const;
    T Distance(T, T, T) const;
    T Magnitude() const;
    void Normalize();
    T Dot(const Scaleform::Render::Point3<T> &) const;
    T Dot(T, T, T) const;
    void Cross(const Scaleform::Render::Point3<T> &, const Scaleform::Render::Point3<T> &);
    const Scaleform::Render::Point3<T> & operator=(T);
    const Scaleform::Render::Point3<T> & operator=(const Scaleform::Render::Point3<T> &);
    const Scaleform::Render::Point3<T> operator-(T) const;
    const Scaleform::Render::Point3<T> operator-(const Scaleform::Render::Point3<T> &) const;
    const Scaleform::Render::Point3<T> operator-() const;
    const Scaleform::Render::Point3<T> & operator+=(T);
    const Scaleform::Render::Point3<T> & operator+=(const Scaleform::Render::Point3<T> &);
    const Scaleform::Render::Point3<T> & operator-=(T);
    const Scaleform::Render::Point3<T> & operator-=(const Scaleform::Render::Point3<T> &);
    const Scaleform::Render::Point3<T> & operator*=(T);
    const Scaleform::Render::Point3<T> & operator*=(const Scaleform::Render::Point3<T> &);
    const Scaleform::Render::Point3<T> & operator/=(T);
    const Scaleform::Render::Point3<T> & operator/=(const Scaleform::Render::Point3<T> &);
    bool operator==(const Scaleform::Render::Point3<T> &) const;
    bool operator!=(const Scaleform::Render::Point3<T> &) const;
    const Scaleform::Render::Point3<T> operator+(T) const;
    const Scaleform::Render::Point3<T> operator+(const Scaleform::Render::Point3<T> &) const;
    const Scaleform::Render::Point3<T> operator*(T) const;
    const Scaleform::Render::Point3<T> operator*(const Scaleform::Render::Point3<T> &) const;
    const Scaleform::Render::Point3<T> operator/(T) const;
    const Scaleform::Render::Point3<T> operator/(const Scaleform::Render::Point3<T> &) const;
    T x;
    T y;
    T z;
};

}  // namespace Render

}  // namespace Scaleform
