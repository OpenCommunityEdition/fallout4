#pragma once
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace Render { template <class T> class Point; template <class T> class Rect; template <class T> class Size; }}

namespace Scaleform {

namespace Render {

template <class T>
class Size {
public:
    enum BoundsType {
        Min,
        Max,
    };
    Size(typename Scaleform::Render::Size<T>::BoundsType);
    Size(const Scaleform::Render::Size<T> &);
    Size(T, T);
    Size(T);
    Size();
    void SetSize(const Scaleform::Render::Size<T> &);
    void SetSize(T, T);
    void SetSize(T);
    void SetWidth(T);
    void SetHeight(T);
    void Clear();
    void Swap(Scaleform::Render::Size<T> *);
    void Transpose();
    Scaleform::Render::Size<T> & SetLerp(const Scaleform::Render::Size<T> &, const Scaleform::Render::Size<T> &, T);
    bool IsEmpty() const;
    bool IsNull() const;
    bool IsValid() const;
    Scaleform::Render::Size<T> Center() const;
    T HCenter() const;
    T VCenter() const;
    T Area() const;
    Scaleform::Render::Size<T> & Expand(T);
    Scaleform::Render::Size<T> & Expand(const Scaleform::Render::Size<T> &);
    Scaleform::Render::Size<T> & Expand(T, T);
    Scaleform::Render::Size<T> & Contract(T, T);
    Scaleform::Render::Size<T> & Contract(const Scaleform::Render::Size<T> &);
    Scaleform::Render::Size<T> & Contract(T);
    Scaleform::Render::Size<T> & Mul(T, T);
    Scaleform::Render::Size<T> & Mul(T);
    Scaleform::Render::Size<T> & Mul(const Scaleform::Render::Size<T> &);
    Scaleform::Render::Size<T> & Div(T, T);
    Scaleform::Render::Size<T> & Div(T);
    Scaleform::Render::Size<T> & Div(const Scaleform::Render::Size<T> &);
    Scaleform::Render::Size<T> & Clamp(T, T);
    Scaleform::Render::Size<T> & Clamp(const Scaleform::Render::Size<T> &);
    Scaleform::Render::Size<T> & ClampWidth(T);
    Scaleform::Render::Size<T> & ClampHeight(T);
    Scaleform::Render::Size<T> ExpandedTo(T, T) const;
    Scaleform::Render::Size<T> ExpandedTo(const Scaleform::Render::Size<T> &) const;
    Scaleform::Render::Size<T> ExpandedToWidth(T) const;
    Scaleform::Render::Size<T> ExpandedToHeight(T) const;
    Scaleform::Render::Size<T> ClampedTo(T, T) const;
    Scaleform::Render::Size<T> ClampedTo(const Scaleform::Render::Size<T> &) const;
    Scaleform::Render::Size<T> ClampedToWidth(T) const;
    Scaleform::Render::Size<T> ClampedToHeight(T) const;
    const Scaleform::Render::Size<T> & operator=(typename Scaleform::Render::Size<T>::BoundsType);
    const Scaleform::Render::Size<T> & operator=(T);
    const Scaleform::Render::Size<T> & operator=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Size<T> & operator+=(T);
    const Scaleform::Render::Size<T> & operator+=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Size<T> & operator-=(T);
    const Scaleform::Render::Size<T> & operator-=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Size<T> & operator*=(T);
    const Scaleform::Render::Size<T> & operator*=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Size<T> & operator/=(T);
    const Scaleform::Render::Size<T> & operator/=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Size<T> & operator|=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Size<T> & operator&=(const Scaleform::Render::Size<T> &);
    bool operator==(const Scaleform::Render::Size<T> &) const;
    bool operator!=(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Size<T> operator-(T) const;
    const Scaleform::Render::Size<T> operator-(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Size<T> operator-() const;
    const Scaleform::Render::Size<T> operator+(T) const;
    const Scaleform::Render::Size<T> operator+(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Size<T> operator*(int) const;
    const Scaleform::Render::Size<T> operator*(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Size<T> operator/(T) const;
    const Scaleform::Render::Size<T> operator/(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Size<T> operator|(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Size<T> operator&(const Scaleform::Render::Size<T> &) const;
    T Width;
    T Height;
};

template <class T>
class Point {
public:
    enum BoundsType {
        Min,
        Max,
    };
    Point(const Scaleform::Render::Point<T> &);
    Point(T x2, T y2);
    Point(T);
    Point();
    void SetPoint(typename Scaleform::Render::Point<T>::BoundsType);
    void SetPoint(const Scaleform::Render::Point<T> &);
    void SetPoint(T x2, T y2);
    void SetPoint(T);
    void Clear();
    void Swap(Scaleform::Render::Point<T> *);
    Scaleform::Render::Point<T> & SetLerp(const Scaleform::Render::Point<T> &, const Scaleform::Render::Point<T> &, T);
    bool IsNull() const;
    Scaleform::Render::Point<T> & Offset(T, T);
    Scaleform::Render::Point<T> & Offset(T);
    Scaleform::Render::Point<T> & Offset(const Scaleform::Render::Size<T> &);
    Scaleform::Render::Point<T> & Offset(const Scaleform::Render::Point<T> &);
    Scaleform::Render::Point<T> & Mul(T, T);
    Scaleform::Render::Point<T> & Mul(T);
    Scaleform::Render::Point<T> & Mul(const Scaleform::Render::Point<T> &);
    Scaleform::Render::Point<T> & Div(T, T);
    Scaleform::Render::Point<T> & Div(T);
    Scaleform::Render::Point<T> & Div(const Scaleform::Render::Point<T> &);
    T Dot(const Scaleform::Render::Point<T> &) const;
    T Dot(T, T) const;
    T Angle(const Scaleform::Render::Point<T> &) const;
    T Angle(T, T) const;
    T DistanceSquared() const;
    T DistanceSquared(const Scaleform::Render::Point<T> &) const;
    T DistanceSquared(T, T) const;
    T Distance() const;
    T Distance(const Scaleform::Render::Point<T> &) const;
    T Distance(T, T) const;
    T DistanceL1(const Scaleform::Render::Point<T> &) const;
    T DistanceL1(T, T) const;
    T DistanceLn(const Scaleform::Render::Point<T> &) const;
    T DistanceLn(T, T) const;
    void Clamp(T, T);
    void ClampMin(T);
    void ClampMax(T);
    Scaleform::Render::Point<T> & Absolute();
    bool BitwiseEqual(const Scaleform::Render::Point<T> &) const;
    const Scaleform::Render::Point<T> & operator=(typename Scaleform::Render::Point<T>::BoundsType);
    const Scaleform::Render::Point<T> & operator=(T);
    const Scaleform::Render::Point<T> & operator=(const Scaleform::Render::Point<T> &);
    const Scaleform::Render::Point<T> operator-(T) const;
    const Scaleform::Render::Point<T> operator-(const Scaleform::Render::Size<T> &) const;
    const Scaleform::Render::Point<T> operator-(const Scaleform::Render::Point<T> &) const;
    const Scaleform::Render::Point<T> operator-() const;
    const Scaleform::Render::Point<T> & operator+=(T);
    const Scaleform::Render::Point<T> & operator+=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Point<T> & operator+=(const Scaleform::Render::Point<T> &);
    const Scaleform::Render::Point<T> & operator-=(T);
    const Scaleform::Render::Point<T> & operator-=(const Scaleform::Render::Size<T> &);
    const Scaleform::Render::Point<T> & operator-=(const Scaleform::Render::Point<T> &);
    const Scaleform::Render::Point<T> & operator*=(T);
    const Scaleform::Render::Point<T> & operator*=(const Scaleform::Render::Point<T> &);
    const Scaleform::Render::Point<T> & operator/=(T);
    const Scaleform::Render::Point<T> & operator/=(const Scaleform::Render::Point<T> &);
    bool operator==(const Scaleform::Render::Point<T> &) const;
    bool operator!=(const Scaleform::Render::Point<T> &) const;
    const Scaleform::Render::Point<T> operator+(T sz) const;
    const Scaleform::Render::Point<T> operator+(const Scaleform::Render::Size<T> & sz) const;
    const Scaleform::Render::Point<T> operator+(const Scaleform::Render::Point<T> & sz) const;
    const Scaleform::Render::Point<T> operator*(T) const;
    const Scaleform::Render::Point<T> operator*(const Scaleform::Render::Point<T> &) const;
    const Scaleform::Render::Point<T> operator/(T) const;
    const Scaleform::Render::Point<T> operator/(const Scaleform::Render::Point<T> &) const;
    T x;
    T y;
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public Scaleform::Render::RectData<T> {
public:
    enum BoundsType {
        Min,
        Max,
    };
    enum NoInitType {
        NoInit,
    };
    Rect(typename Scaleform::Render::Rect<T>::BoundsType);
    Rect(T left, T top, T right, T bottom);
    Rect(T, T, const Scaleform::Render::Size<T> &);
    Rect(const Scaleform::Render::Point<T> &, const Scaleform::Render::Size<T> &);
    Rect(const Scaleform::Render::Point<T> &, const Scaleform::Render::Point<T> &);
    Rect(T, T);
    Rect(const Scaleform::Render::Size<T> &);
    Rect(const Scaleform::Render::Rect<T> &);
    Rect(T);
    Rect(typename Scaleform::Render::Rect<T>::NoInitType);
    Rect();
    void SetRect(typename Scaleform::Render::Rect<T>::BoundsType);
    void SetRect(const Scaleform::Render::Point<T> &, const Scaleform::Render::Size<T> &);
    void SetRect(T, T, const Scaleform::Render::Size<T> &);
    void SetRect(const Scaleform::Render::Point<T> &, const Scaleform::Render::Point<T> &);
    void SetRect(const Scaleform::Render::Rect<T> &);
    void SetRect(T, T);
    void SetRect(const Scaleform::Render::Size<T> &);
    void SetRect(T l, T t, T r, T b);
    Scaleform::Render::Rect<T> & SetLerp(const Scaleform::Render::Rect<T> &, const Scaleform::Render::Rect<T> &, T);
    void Clear();
    void Swap(Scaleform::Render::Rect<T> *);
    Scaleform::Render::Rect<T> & FromRectPS(const Scaleform::Render::Rect<T> *);
    void ToRectPS(Scaleform::Render::Rect<T> *) const;
    bool IsNull() const;
    bool IsEmpty() const;
    bool IsNormal() const;
    T X1() const;
    T Y1() const;
    T X2() const;
    T Y2() const;
    Scaleform::Render::Point<T> TopLeft() const;
    Scaleform::Render::Point<T> TopRight() const;
    Scaleform::Render::Point<T> BottomLeft() const;
    Scaleform::Render::Point<T> BottomRight() const;
    void SetTopLeft(const Scaleform::Render::Point<T> & pt);
    void SetTopRight(const Scaleform::Render::Point<T> &);
    void SetBottomLeft(const Scaleform::Render::Point<T> &);
    void SetBottomRight(const Scaleform::Render::Point<T> & pt);
    Scaleform::Render::Rect<T> TopSide(T) const;
    Scaleform::Render::Rect<T> BottomSide(T) const;
    Scaleform::Render::Rect<T> LeftSide(T) const;
    Scaleform::Render::Rect<T> RightSide(T) const;
    Scaleform::Render::Point<T> Center() const;
    T HCenter() const;
    T VCenter() const;
    void SetCenter(T, T);
    void SetCenter(const Scaleform::Render::Point<T> &);
    void SetHCenter(T);
    void SetVCenter(T);
    T Width() const;
    T Height() const;
    T CheckedWidth() const;
    T CheckedHeight() const;
    Scaleform::Render::Size<T> GetSize() const;
    Scaleform::Render::Size<T> CheckedSize() const;
    void SetSize(const Scaleform::Render::Size<T> &);
    void SetSize(T, T);
    void SetWidth(T);
    void SetHeight(T);
    T Area() const;
    void SetHRange(T, T);
    void SetVRange(T, T);
    Scaleform::Render::Rect<T> & Offset(const Scaleform::Render::Point<T> &);
    Scaleform::Render::Rect<T> & Offset(T, T);
    Scaleform::Render::Rect<T> & OffsetX(T);
    Scaleform::Render::Rect<T> & OffsetY(T);
    Scaleform::Render::Rect<T> & Expand(T, T);
    Scaleform::Render::Rect<T> & Expand(T);
    Scaleform::Render::Rect<T> & Expand(T, T, T, T);
    Scaleform::Render::Rect<T> & HExpand(T, T);
    Scaleform::Render::Rect<T> & HExpand(T);
    Scaleform::Render::Rect<T> & VExpand(T, T);
    Scaleform::Render::Rect<T> & VExpand(T);
    Scaleform::Render::Rect<T> & ExpandToPoint(T, T);
    Scaleform::Render::Rect<T> & ExpandToPoint(const Scaleform::Render::Point<T> &);
    Scaleform::Render::Rect<T> & Contract(T, T);
    Scaleform::Render::Rect<T> & Contract(T);
    Scaleform::Render::Rect<T> & Contract(T, T, T, T);
    Scaleform::Render::Rect<T> & HContract(T, T);
    Scaleform::Render::Rect<T> & HContract(T);
    Scaleform::Render::Rect<T> & VContract(T, T);
    Scaleform::Render::Rect<T> & VContract(T);
    Scaleform::Render::Rect<T> & Clamp(T, T, T, T);
    Scaleform::Render::Rect<T> & Clamp(const Scaleform::Render::Rect<T> &);
    Scaleform::Render::Rect<T> & HClamp(const Scaleform::Render::Rect<T> &);
    Scaleform::Render::Rect<T> & HClamp(T, T);
    Scaleform::Render::Rect<T> & VClamp(const Scaleform::Render::Rect<T> &);
    Scaleform::Render::Rect<T> & VClamp(T, T);
    Scaleform::Render::Rect<T> & Union(const Scaleform::Render::Rect<T> &);
    Scaleform::Render::Rect<T> & Union(T, T, T, T);
    Scaleform::Render::Rect<T> & Intersect(const Scaleform::Render::Rect<T> &);
    Scaleform::Render::Rect<T> & Intersect(T, T, T, T);
    void Normalize();
    void NormalizeX();
    void NormalizeY();
    Scaleform::Render::Rect<T> Normal() const;
    bool Contains(const Scaleform::Render::Rect<T> &) const;
    bool Contains(const Scaleform::Render::Point<T> &) const;
    bool Contains(T, T) const;
    bool Intersects(const Scaleform::Render::Rect<T> &) const;
    bool IntersectsEdge(const Scaleform::Render::Rect<T> &, T, T, T, T) const;
    bool IntersectsEdge(const Scaleform::Render::Rect<T> &, T) const;
    Scaleform::Render::Point<T> ClampPoint(const Scaleform::Render::Point<T> &) const;
    bool IntersectRect(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    void UnionRect(Scaleform::Render::Rect<T> *, const Scaleform::Render::Rect<T> &) const;
    const Scaleform::Render::Rect<T> & operator=(typename Scaleform::Render::Rect<T>::BoundsType);
    const Scaleform::Render::Rect<T> & operator=(const Scaleform::Render::Rect<T> &);
    const Scaleform::Render::Rect<T> & operator+=(T);
    const Scaleform::Render::Rect<T> & operator+=(const Scaleform::Render::Point<T> &);
    Scaleform::Render::Rect<T> & operator-=(T);
    Scaleform::Render::Rect<T> & operator-=(const Scaleform::Render::Point<T> &);
    const Scaleform::Render::Rect<T> & operator|=(const Scaleform::Render::Rect<T> &);
    const Scaleform::Render::Rect<T> & operator&=(const Scaleform::Render::Rect<T> &);
    bool operator==(const Scaleform::Render::Rect<T> &) const;
    bool operator!=(const Scaleform::Render::Rect<T> &) const;
    const Scaleform::Render::Rect<T> operator-(T) const;
    const Scaleform::Render::Rect<T> operator-(const Scaleform::Render::Point<T> &) const;
    const Scaleform::Render::Rect<T> operator-() const;
    const Scaleform::Render::Rect<T> operator+(const Scaleform::Render::Rect<T> &) const;
    const Scaleform::Render::Rect<T> operator+(T) const;
    const Scaleform::Render::Rect<T> operator+(const Scaleform::Render::Point<T> &) const;
    const Scaleform::Render::Rect<T> operator|(const Scaleform::Render::Rect<T> &) const;
    const Scaleform::Render::Rect<T> operator&(const Scaleform::Render::Rect<T> &) const;
};

template <class T>
class RectRef : public Scaleform::Render::Rect<T>, public Scaleform::RefCountBase<Scaleform::Render::Rect<T>, DEPENDENT> {
    // TODO operator=: DEPENDENT operator=(const Scaleform::Render::Rect<T> &)
};

}  // namespace Render

}  // namespace Scaleform
