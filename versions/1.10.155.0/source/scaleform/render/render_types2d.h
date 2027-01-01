#pragma once
#include <limits>
#include <math.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_alg.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform {
namespace Render {

template <class T>
class Size {
public:
    enum BoundsType {
        Min,
        Max,
    };

    T Width;
    T Height;

    Size() { }
    Size(T sz) : Width(sz), Height(sz) { }
    Size(T w, T h) : Width(w), Height(h) { }
    Size(const Size<T> &src) { SetSize(src.Width, src.Height); }
    Size(BoundsType bt) { SetSize(bt); }

    void SetSize(T sz) { Width = sz; Height = sz; }
    void SetSize(T w, T h) { Width = w; Height = h; }
    void SetSize(const Size<T> &sz) { SetSize(sz.Width, sz.Height); }
    void SetSize(BoundsType bt) { SetSize(bt == Min ? T(0) : (std::numeric_limits<T>::max)()); }
    void SetWidth(T w) { Width = w; }
    void SetHeight(T h) { Height = h; }

    void Clear() { Width = Height = 0; }

    template <typename S>
    operator Size<S>() const {
        return Size<S>(S(Width), S(Height));
    }

    void Swap(Size<T> *psz) { Alg::Swap(*this, *psz); }
    void Transpose() { Alg::Swap(Width, Height); }

    Size<T> &SetLerp(const Size<T> &sz0, const Size<T> &sz1, T f) {
        Width = Alg::Lerp(sz0.Width, sz1.Width, f);
        Height = Alg::Lerp(sz0.Height, sz1.Height, f);
        return *this;
    }

    bool IsEmpty() const { return Width == 0 || Height == 0; }
    bool IsNull() const { return Width == 0 && Height == 0; }
    bool IsValid() const { return Width > 0 && Height > 0; }

    Size<T> Center() const { return Size<T>(HCenter(), VCenter()); }
    T HCenter() const { return Width / (T)2; }
    T VCenter() const { return Height / (T)2; }

    T Area() const { return Width * Height; }

    Size<T> &Expand(T w, T h) { Width += w; Height += h; return *this; }
    Size<T> &Expand(const Size<T> &sz) { Width += sz.Width; Height += sz.Height; return *this; }
    Size<T> &Expand(T sz) { Width += sz; Height += sz; return *this; }
    Size<T> &Contract(T sz) { Width -= sz; Height -= sz; return *this; }
    Size<T> &Contract(const Size<T> &sz) { Width -= sz.Width; Height -= sz.Height; return *this; }
    Size<T> &Contract(T w, T h) { Width -= w; Height -= h; return *this; }

    Size<T> &Mul(const Size<T> &sz) { Width *= sz.Width; Height *= sz.Height; return *this; }
    Size<T> &Mul(T val) { Width *= val; Height *= val; return *this; }
    Size<T> &Mul(T w, T h) { Width *= w; Height *= h; return *this; }
    Size<T> &Div(const Size<T> &sz) { Width /= sz.Width; Height /= sz.Height; return *this; }
    Size<T> &Div(T val) { Width /= val; Height /= val; return *this; }
    Size<T> &Div(T w, T h) { Width /= w; Height /= h; return *this; }

    // Clamp limits this size, and the methods with To return a copy.
    Size<T> &Clamp(const Size<T> &sz) { return Clamp(sz.Width, sz.Height); }
    Size<T> &Clamp(T w, T h) { ClampWidth(w); return ClampHeight(h); }
    Size<T> &ClampWidth(T w) { Width = Alg::Min(Width, w); return *this; }
    Size<T> &ClampHeight(T h) { Height = Alg::Min(Height, h); return *this; }

    Size<T> ExpandedTo(const Size<T> &sz) const { return ExpandedTo(sz.Width, sz.Height); }
    Size<T> ExpandedTo(T w, T h) const { return Size<T>(Alg::Max(Width, w), Alg::Max(Height, h)); }
    Size<T> ExpandedToWidth(T w) const { return Size<T>(Alg::Max(Width, w), Height); }
    Size<T> ExpandedToHeight(T h) const { return Size<T>(Width, Alg::Max(Height, h)); }
    Size<T> ClampedTo(const Size<T> &sz) const { return ClampedTo(sz.Width, sz.Height); }
    Size<T> ClampedTo(T w, T h) const { return Size<T>(Alg::Min(Width, w), Alg::Min(Height, h)); }
    Size<T> ClampedToWidth(T w) const { return Size<T>(Alg::Min(Width, w), Height); }
    Size<T> ClampedToHeight(T h) const { return Size<T>(Width, Alg::Min(Height, h)); }

    const Size<T> &operator=(const Size<T> &sz) { SetSize(sz); return *this; }
    const Size<T> &operator=(T val) { SetSize(val); return *this; }
    const Size<T> &operator=(BoundsType bt) { SetSize(bt); return *this; }

    const Size<T> &operator+=(const Size<T> &sz) { Width += sz.Width; Height += sz.Height; return *this; }
    const Size<T> &operator+=(T val) { Width += val; Height += val; return *this; }
    const Size<T> &operator-=(const Size<T> &sz) { Width -= sz.Width; Height -= sz.Height; return *this; }
    const Size<T> &operator-=(T val) { Width -= val; Height -= val; return *this; }
    const Size<T> &operator*=(const Size<T> &sz) { Width *= sz.Width; Height *= sz.Height; return *this; }
    const Size<T> &operator*=(T val) { Width *= val; Height *= val; return *this; }
    const Size<T> &operator/=(const Size<T> &sz) { Width /= sz.Width; Height /= sz.Height; return *this; }
    const Size<T> &operator/=(T val) { Width /= val; Height /= val; return *this; }
    const Size<T> &operator|=(const Size<T> &sz) { return *this = ExpandedTo(sz); }
    const Size<T> &operator&=(const Size<T> &sz) { return *this = ClampedTo(sz); }

    bool operator==(const Size<T> &sz) const { return Width == sz.Width && Height == sz.Height; }
    bool operator!=(const Size<T> &sz) const { return Width != sz.Width || Height != sz.Height; }

    const Size<T> operator-() const { return Size<T>(-Width, -Height); }
    const Size<T> operator-(const Size<T> &sz) const { return Size<T>(Width - sz.Width, Height - sz.Height); }
    const Size<T> operator-(T val) const { return Size<T>(Width - val, Height - val); }
    const Size<T> operator+(const Size<T> &sz) const { return Size<T>(Width + sz.Width, Height + sz.Height); }
    const Size<T> operator+(T val) const { return Size<T>(Width + val, Height + val); }
    const Size<T> operator*(const Size<T> &sz) const { return Size<T>(Width * sz.Width, Height * sz.Height); }
    const Size<T> operator*(int val) const { return Size<T>(Width * val, Height * val); }
    const Size<T> operator/(const Size<T> &sz) const { return Size<T>(Width / sz.Width, Height / sz.Height); }
    const Size<T> operator/(T val) const { return Size<T>(Width / val, Height / val); }
    const Size<T> operator|(const Size<T> &sz) const { return ExpandedTo(sz); }
    const Size<T> operator&(const Size<T> &sz) const { return ClampedTo(sz); }
};

template <class T>
class Point {
public:
    enum BoundsType {
        Min,
        Max,
    };

    T x;
    T y;

    Point() { }
    Point(T val) { SetPoint(val); }
    Point(T x2, T y2) : x(x2), y(y2) { }
    Point(const Point<T> &pt) { SetPoint(pt.x, pt.y); }

    void SetPoint(T val) { x = y = val; }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T> &pt) { SetPoint(pt.x, pt.y); }
    void SetPoint(BoundsType bt) { SetPoint(bt == Min ? -(std::numeric_limits<T>::max)() : (std::numeric_limits<T>::max)()); }

    void Clear() { x = y = 0; }

    template <typename S>
    operator Point<S>() const {
        return Point<S>(S(x), S(y));
    }

    void Swap(Point<T> *other) { Alg::Swap(*this, *other); }

    Point<T> &SetLerp(const Point<T> &p0, const Point<T> &p1, T f) {
        x = Alg::Lerp(p0.x, p1.x, f);
        y = Alg::Lerp(p0.y, p1.y, f);
        return *this;
    }

    bool IsNull() const { return x == 0 && y == 0; }

    Point<T> &Offset(const Point<T> &pt) { return Offset(pt.x, pt.y); }
    Point<T> &Offset(const Size<T> &sz) { return Offset(sz.Width, sz.Height); }
    Point<T> &Offset(T val) { x += val; y += val; return *this; }
    Point<T> &Offset(T ax, T ay) { x += ax; y += ay; return *this; }
    Point<T> &Mul(const Point<T> &pt) { x *= pt.x; y *= pt.y; return *this; }
    Point<T> &Mul(T val) { x *= val; y *= val; return *this; }
    Point<T> &Mul(T ax, T ay) { x *= ax; y *= ay; return *this; }
    Point<T> &Div(const Point<T> &pt) { x /= pt.x; y /= pt.y; return *this; }
    Point<T> &Div(T val) { x /= val; y /= val; return *this; }
    Point<T> &Div(T dx, T dy) { x /= dx; y /= dy; return *this; }

    T Dot(T ax, T ay) const { return x * ax + y * ay; }
    T Dot(const Point<T> &pt) const { return x * pt.x + y * pt.y; }

    // The angle between two vectors, in radians.
    T Angle(T ax, T ay) const { return (T)atan2f((float)(x * ay - y * ax), (float)Dot(ax, ay)); }
    T Angle(const Point<T> &pt) const { return Angle(pt.x, pt.y); }

    T DistanceSquared(T ax, T ay) const { return (x - ax) * (x - ax) + (y - ay) * (y - ay); }
    T DistanceSquared(const Point<T> &pt) const { return DistanceSquared(pt.x, pt.y); }
    T DistanceSquared() const { return x * x + y * y; }
    T Distance(T ax, T ay) const { return (T)sqrtf((float)DistanceSquared(ax, ay)); }
    T Distance(const Point<T> &pt) const { return Distance(pt.x, pt.y); }
    T Distance() const { return (T)sqrtf((float)DistanceSquared()); }

    // The sum and the maximum of the distances on the axes.
    T DistanceL1(T ax, T ay) const { return Alg::Abs(ax - x) + Alg::Abs(ay - y); }
    T DistanceL1(const Point<T> &pt) const { return DistanceL1(pt.x, pt.y); }
    T DistanceLn(T ax, T ay) const { return Alg::Max(Alg::Abs(ax - x), Alg::Abs(ay - y)); }
    T DistanceLn(const Point<T> &pt) const { return DistanceLn(pt.x, pt.y); }

    void Clamp(T min, T max) { ClampMin(min); ClampMax(max); }
    void ClampMin(T min) { x = Alg::Max(x, min); y = Alg::Max(y, min); }
    void ClampMax(T max) { x = Alg::Min(x, max); y = Alg::Min(y, max); }

    Point<T> &Absolute() { x = Alg::Abs(x); y = Alg::Abs(y); return *this; }

    bool BitwiseEqual(const Point<T> &pt) const { return memcmp(this, &pt, sizeof(pt)) == 0; }

    const Point<T> &operator=(const Point<T> &pt) { SetPoint(pt); return *this; }
    const Point<T> &operator=(T val) { x = val; y = val; return *this; }
    const Point<T> &operator=(BoundsType bt) { SetPoint(bt); return *this; }

    const Point<T> operator-() const { return Point<T>(-x, -y); }

    const Point<T> &operator+=(const Point<T> &pt) { return Offset(pt); }
    const Point<T> &operator+=(const Size<T> &sz) { return Offset(sz); }
    const Point<T> &operator+=(T val) { x += val; y += val; return *this; }
    const Point<T> &operator-=(const Point<T> &pt) { return operator+=(-pt); }
    const Point<T> &operator-=(const Size<T> &sz) { return operator+=(-sz); }
    const Point<T> &operator-=(T val) { return operator+=(-val); }
    const Point<T> &operator*=(const Point<T> &pt) { x *= pt.x; y *= pt.y; return *this; }
    const Point<T> &operator*=(T val) { x *= val; y *= val; return *this; }
    const Point<T> &operator/=(const Point<T> &pt) { x /= pt.x; y /= pt.y; return *this; }
    const Point<T> &operator/=(T val) { x /= val; y /= val; return *this; }

    bool operator==(const Point<T> &pt) const { return x == pt.x && y == pt.y; }
    bool operator!=(const Point<T> &pt) const { return x != pt.x || y != pt.y; }

    const Point<T> operator-(const Point<T> &sz) const { return Point<T>(x - sz.x, y - sz.y); }
    const Point<T> operator-(const Size<T> &sz) const { return Point<T>(x - sz.Width, y - sz.Height); }
    const Point<T> operator-(T sz) const { return Point<T>(x - sz, y - sz); }
    const Point<T> operator+(const Point<T> &sz) const { return Point<T>(x + sz.x, y + sz.y); }
    const Point<T> operator+(const Size<T> &sz) const { return Point<T>(x + sz.Width, y + sz.Height); }
    const Point<T> operator+(T sz) const { return Point<T>(x + sz, y + sz); }
    const Point<T> operator*(const Point<T> &sz) const { return Point<T>(x * sz.x, y * sz.y); }
    const Point<T> operator*(T sz) const { return Point<T>(x * sz, y * sz); }
    const Point<T> operator/(const Point<T> &sz) const { return Point<T>(x / sz.x, y / sz.y); }
    const Point<T> operator/(T sz) const { return Point<T>(x / sz, y / sz); }
};

// The data of a Rect without constructors, for unions.
template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

// Floats are aligned for SSE.
template <>
class RectData<float> {
public:
    __declspec(align(16)) float x1;
    float y1;
    float x2;
    float y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    enum BoundsType {
        Min,
        Max,
    };
    enum NoInitType {
        NoInit,
    };

    Rect() { SetRect(0, 0, 0, 0); }
    Rect(NoInitType) { }
    Rect(T val) { SetRect(val, val); }
    Rect(const Rect<T> &rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }
    Rect(const Size<T> &sz) { SetRect(sz); }
    Rect(T width, T height) { SetRect(width, height); }
    Rect(const Point<T> &tl, const Point<T> &br) { SetRect(tl, br); }
    Rect(const Point<T> &pt, const Size<T> &sz) { SetRect(pt, sz); }
    Rect(T left, T top, const Size<T> &sz) { SetRect(left, top, sz); }
    Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
    Rect(BoundsType bt) { SetRect(bt); }

    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Size<T> &sz) { SetRect(0, 0, sz.Width, sz.Height); }
    void SetRect(T width, T height) { SetRect(0, 0, width, height); }
    void SetRect(const Rect<T> &rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }
    void SetRect(const Point<T> &tl, const Point<T> &br) { SetRect(tl.x, tl.y, br.x, br.y); }
    void SetRect(T left, T top, const Size<T> &sz) { SetRect(left, top, left + sz.Width, top + sz.Height); }
    void SetRect(const Point<T> &pt, const Size<T> &sz) { SetRect(pt.x, pt.y, sz); }
    void SetRect(BoundsType bt) {
        if (bt == Min) {
            Clear();
        } else {
            x1 = y1 = -(std::numeric_limits<T>::max)();
            x2 = y2 = (std::numeric_limits<T>::max)();
        }
    }

    template <typename S>
    operator Rect<S>() const {
        return Rect<S>(S(x1), S(y1), S(x2), S(y2));
    }

    Rect<T> &SetLerp(const Rect<T> &r0, const Rect<T> &r1, T f) {
        x1 = Alg::Lerp(r0.x1, r1.x1, f);
        y1 = Alg::Lerp(r0.y1, r1.y1, f);
        x2 = Alg::Lerp(r0.x2, r1.x2, f);
        y2 = Alg::Lerp(r0.y2, r1.y2, f);
        return *this;
    }

    void Clear() { SetRect(0, 0, Size<T>(0, 0)); }

    void Swap(Rect<T> *other) { Alg::Swap(*this, *other); }

    Rect<T> &FromRectPS(const Rect<T> *prect);
    void ToRectPS(Rect<T> *prect) const;

    bool IsNull() const { return x2 == x1 && y2 == y1; }
    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
    bool IsNormal() const { return x2 >= x1 && y2 >= y1; }

    T X1() const { return x1; }
    T Y1() const { return y1; }
    T X2() const { return x2; }
    T Y2() const { return y2; }

    Point<T> TopLeft() const { return Point<T>(x1, y1); }
    Point<T> TopRight() const { return Point<T>(x2, y1); }
    Point<T> BottomLeft() const { return Point<T>(x1, y2); }
    Point<T> BottomRight() const { return Point<T>(x2, y2); }

    void SetTopLeft(const Point<T> &pt) { x1 = pt.x; y1 = pt.y; }
    void SetTopRight(const Point<T> &pt) { x2 = pt.x; y1 = pt.y; }
    void SetBottomLeft(const Point<T> &pt) { x1 = pt.x; y2 = pt.y; }
    void SetBottomRight(const Point<T> &pt) { x2 = pt.x; y2 = pt.y; }

    // The part of this height or width along a side.
    Rect<T> TopSide(T h) const { return Rect<T>(x1, y1, x2, y1 + h); }
    Rect<T> BottomSide(T h) const { return Rect<T>(x1, y2 - h, x2, y2); }
    Rect<T> LeftSide(T w) const { return Rect<T>(x1, y1, x1 + w, y2); }
    Rect<T> RightSide(T w) const { return Rect<T>(x2 - w, y1, x2, y2); }

    Point<T> Center() const { return Point<T>(HCenter(), VCenter()); }
    T HCenter() const { return (x1 + x2) / (T)2; }
    T VCenter() const { return (y1 + y2) / (T)2; }

    void SetCenter(const Point<T> &pt) { SetCenter(pt.x, pt.y); }
    void SetCenter(T x, T y) { SetHCenter(x); SetVCenter(y); }
    void SetHCenter(T x) { OffsetX(x - HCenter()); }
    void SetVCenter(T y) { OffsetY(y - VCenter()); }

    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }

    // 0 when the sides are in the wrong order.
    T CheckedWidth() const { return (x1 > x2) ? T(0) : Width(); }
    T CheckedHeight() const { return (y1 > y2) ? T(0) : Height(); }

    Size<T> GetSize() const { return Size<T>(Width(), Height()); }
    Size<T> CheckedSize() const { return Size<T>(CheckedWidth(), CheckedHeight()); }

    void SetSize(T w, T h) { SetWidth(w); SetHeight(h); }
    void SetSize(const Size<T> &sz) { SetWidth(sz.Width); SetHeight(sz.Height); }
    void SetWidth(T w) { x2 = x1 + w; }
    void SetHeight(T h) { y2 = y1 + h; }

    T Area() const { return Width() * Height(); }

    void SetHRange(T left, T right) { x1 = left; x2 = right; }
    void SetVRange(T top, T bottom) { y1 = top; y2 = bottom; }

    Rect<T> &Offset(T dx, T dy) { x1 += dx; x2 += dx; y1 += dy; y2 += dy; return *this; }
    Rect<T> &Offset(const Point<T> &pt) { return Offset(pt.x, pt.y); }
    Rect<T> &OffsetX(T dx) { x1 += dx; x2 += dx; return *this; }
    Rect<T> &OffsetY(T dy) { y1 += dy; y2 += dy; return *this; }

    Rect<T> &Expand(T l, T t, T r, T b) { x1 -= l; x2 += r; y1 -= t; y2 += b; return *this; }
    Rect<T> &Expand(T v) { return Expand(v, v); }
    Rect<T> &Expand(T h, T v) { x1 -= h; x2 += h; y1 -= v; y2 += v; return *this; }
    Rect<T> &HExpand(T h) { return HExpand(h, h); }
    Rect<T> &HExpand(T l, T r) { x1 -= l; x2 += r; return *this; }
    Rect<T> &VExpand(T v) { return VExpand(v, v); }
    Rect<T> &VExpand(T t, T b) { y1 -= t; y2 += b; return *this; }

    Rect<T> &ExpandToPoint(const Point<T> &pt) { return ExpandToPoint(pt.x, pt.y); }
    Rect<T> &ExpandToPoint(T x, T y);

    Rect<T> &Contract(T l, T t, T r, T b) { x1 += l; x2 -= r; y1 += t; y2 -= b; return *this; }
    Rect<T> &Contract(T v) { return Contract(v, v); }
    Rect<T> &Contract(T h, T v) { x1 += h; x2 -= h; y1 += v; y2 -= v; return *this; }
    Rect<T> &HContract(T h) { return HContract(h, h); }
    Rect<T> &HContract(T l, T r) { x1 += l; x2 -= r; return *this; }
    Rect<T> &VContract(T v) { return VContract(v, v); }
    Rect<T> &VContract(T t, T b) { y1 += t; y2 -= b; return *this; }

    Rect<T> &Clamp(const Rect<T> &r) { HClamp(r); return VClamp(r); }
    Rect<T> &Clamp(T l, T t, T r, T b) { HClamp(l, r); return VClamp(t, b); }
    Rect<T> &HClamp(T min, T max);
    Rect<T> &HClamp(const Rect<T> &r) { return HClamp(r.x1, r.x2); }
    Rect<T> &VClamp(T min, T max);
    Rect<T> &VClamp(const Rect<T> &r) { return VClamp(r.y1, r.y2); }

    Rect<T> &Union(const Rect<T> &r) { return Union(r.x1, r.y1, r.x2, r.y2); }
    Rect<T> &Union(T l, T t, T r, T b);

    // Empty when the two have nothing in common.
    Rect<T> &Intersect(const Rect<T> &r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }
    Rect<T> &Intersect(T l, T t, T r, T b);

    void Normalize() { NormalizeX(); NormalizeY(); }
    void NormalizeX() {
        if (x1 > x2)
            Alg::Swap(x1, x2);
    }
    void NormalizeY() {
        if (y1 > y2)
            Alg::Swap(y1, y2);
    }
    Rect<T> Normal() const {
        Rect<T> r(*this);
        r.Normalize();
        return r;
    }

    bool Contains(T x, T y) const { return x <= x2 && x >= x1 && y <= y2 && y >= y1; }
    bool Contains(const Point<T> &pt) const { return pt.x <= x2 && pt.x >= x1 && pt.y <= y2 && pt.y >= y1; }
    bool Contains(const Rect<T> &r) const { return x2 >= r.x2 && y2 >= r.y2 && x1 <= r.x1 && y1 <= r.y1; }

    bool Intersects(const Rect<T> &r) const;
    bool IntersectsEdge(const Rect<T> &r, T edge) const { return IntersectsEdge(r, edge, edge, edge, edge); }
    bool IntersectsEdge(const Rect<T> &r, T left, T top, T right, T bottom) const;

    // The nearest point of the rectangle.
    Point<T> ClampPoint(const Point<T> &pt) const { return Point<T>(Alg::Clamp(pt.x, x1, x2), Alg::Clamp(pt.y, y1, y2)); }

    bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    void UnionRect(Rect<T> *pdest, const Rect<T> &r) const;

    const Rect<T> &operator=(const Rect<T> &r) { SetRect(r); return *this; }
    const Rect<T> &operator=(BoundsType bt) { SetRect(bt); return *this; }

    const Rect<T> &operator+=(const Point<T> &pt) { return Offset(pt); }
    const Rect<T> &operator+=(T val) { return Expand(val); }
    Rect<T> &operator-=(const Point<T> &pt) { return Offset(-pt); }
    Rect<T> &operator-=(T val) { return Contract(val); }
    const Rect<T> &operator|=(const Rect<T> &r) { return Union(r); }
    const Rect<T> &operator&=(const Rect<T> &r) { return Intersect(r); }

    bool operator==(const Rect<T> &r) const { return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2; }
    bool operator!=(const Rect<T> &r) const { return x1 != r.x1 || x2 != r.x2 || y1 != r.y1 || y2 != r.y2; }

    const Rect<T> operator+(const Point<T> &pt) const { return Rect<T>(x1 + pt.x, y1 + pt.y, x2 + pt.x, y2 + pt.y); }
    const Rect<T> operator+(T val) const { return Rect<T>(x1 - val, y1 - val, x2 + val, y2 + val); }
    const Rect<T> operator+(const Rect<T> &r) const { return Rect<T>(x1 + r.x1, y1 + r.y1, x2 + r.x2, y2 + r.y2); }
    const Rect<T> operator-() const { return Rect<T>(-x1, -y1, -x2, -y2); }
    const Rect<T> operator-(const Point<T> &pt) const { return Rect<T>(x1 - pt.x, y1 - pt.y, x2 - pt.x, y2 - pt.y); }
    const Rect<T> operator-(T val) const { return Rect<T>(x1 + val, y1 + val, x2 - val, y2 - val); }
    const Rect<T> operator|(const Rect<T> &r) const {
        Rect<T> result(NoInit);
        UnionRect(&result, r);
        return result;
    }
    const Rect<T> operator&(const Rect<T> &r) const {
        Rect<T> result;
        IntersectRect(&result, r);
        return result;
    }
};

template <typename T>
inline Rect<T> &Rect<T>::HClamp(T min, T max) {
    if (x1 < min)
        x1 = min;
    if (x2 > max)
        x2 = max;
    return *this;
}

template <typename T>
inline Rect<T> &Rect<T>::VClamp(T min, T max) {
    if (y1 < min)
        y1 = min;
    if (y2 > max)
        y2 = max;
    return *this;
}

template <typename T>
inline Rect<T> &Rect<T>::ExpandToPoint(T x, T y) {
    x1 = Alg::Min(x1, x);
    y1 = Alg::Min(y1, y);
    x2 = Alg::Max(x2, x);
    y2 = Alg::Max(y2, y);
    return *this;
}

template <typename T>
inline Rect<T> &Rect<T>::Union(T l, T t, T r, T b) {
    SetRect(Alg::Min(l, x1), Alg::Min(t, y1), Alg::Max(x2, r), Alg::Max(y2, b));
    return *this;
}

template <typename T>
inline Rect<T> &Rect<T>::Intersect(T l, T t, T r, T b) {
    if (y2 >= t && b >= y1 && r >= x1 && x2 >= l) {
        x1 = Alg::Max(x1, l);
        x2 = Alg::Min(r, x2);
        y1 = Alg::Max(y1, t);
        y2 = Alg::Min(b, y2);
    } else {
        Clear();
    }
    return *this;
}

template <typename T>
inline bool Rect<T>::Intersects(const Rect<T> &r) const {
    return y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1;
}

// Whether r touches the border of the given widths inside this rectangle.
template <typename T>
inline bool Rect<T>::IntersectsEdge(const Rect<T> &r, T left, T top, T right, T bottom) const {
    return Intersects(r) && !Rect<T>(x1 + left, y1 + top, x2 - right, y2 - bottom).Contains(r);
}

template <typename T>
inline bool Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const {
    if (Intersects(r)) {
        pdest->x1 = x1 > r.x1 ? x1 : r.x1;
        pdest->x2 = x2 > r.x2 ? r.x2 : x2;
        pdest->y1 = y1 > r.y1 ? y1 : r.y1;
        pdest->y2 = y2 > r.y2 ? r.y2 : y2;
        return true;
    }
    return false;
}

template <typename T>
inline void Rect<T>::UnionRect(Rect<T> *pdest, const Rect<T> &r) const {
    pdest->x1 = Alg::Min(r.x1, x1);
    pdest->x2 = Alg::Max(x2, r.x2);
    pdest->y1 = Alg::Min(r.y1, y1);
    pdest->y2 = Alg::Max(y2, r.y2);
}

// A rectangle that Ptr can hold.
template <class T>
class RectRef : public RefCountBase<Rect<T>, 2>, public Rect<T> {
public:
    void operator=(const Rect<T> &src) { this->x1 = src.x1; this->y1 = src.y1; this->x2 = src.x2; this->y2 = src.y2; }
};

}  // namespace Render
}  // namespace Scaleform
