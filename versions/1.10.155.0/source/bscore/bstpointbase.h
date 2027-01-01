#pragma once
#include "bscore/bscoremath.h"

template <class T>
class BSTPoint4Base;

template <class T>
class BSTPoint2Base {
public:
    BSTPoint2Base() {}
    BSTPoint2Base(T ax, T ay) : x(ax), y(ay) {}
    BSTPoint2Base(const BSTPoint2Base<T> &arPointBase);
    BSTPoint2Base<T> &operator=(const BSTPoint2Base<T> &arPointBase);

    T x;
    T y;
};

template <class T>
class BSTPoint3Base {
public:
    BSTPoint3Base() {}
    BSTPoint3Base(T ax, T ay, T az) : x(ax), y(ay), z(az) {}
    BSTPoint3Base(const BSTPoint3Base<T> &arPointBase);
    BSTPoint3Base<T> &operator=(const BSTPoint3Base<T> &arPointBase);

    T x;
    T y;
    T z;
};

// The calculations with points. A point type can have others, for instance with a faster square root.
template <class T>
class BSTPointDefaultOps {
public:
    typedef BSTPoint2Base<T> Point2Type;
    typedef BSTPoint3Base<T> Point3Type;
    typedef BSTPoint4Base<T> Point4Type;
    typedef float TLength;

    static float SquareRoot(T aValue);
    static float ReciprocalSquareRoot(T aValue);

    static void ComponentAdd(Point4Type &arResult, const Point4Type &arPoint1, const Point4Type &arPoint2);
    static void ComponentAdd(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2);
    static void ComponentAdd(Point2Type &arResult, const Point2Type &arPoint1, const Point2Type &arPoint2);

    static void ComponentSub(Point4Type &arResult, const Point4Type &arPoint1, const Point4Type &arPoint2);
    static void ComponentSub(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2);
    static void ComponentSub(Point2Type &arResult, const Point2Type &arPoint1, const Point2Type &arPoint2);

    static void ComponentMultiply(Point4Type &arResult, const Point4Type &arPoint, T aValue);
    static void ComponentMultiply(Point4Type &arResult, const Point4Type &arPoint, const Point4Type &aValue);
    static void ComponentMultiply(Point3Type &arResult, const Point3Type &arPoint, T aValue);
    static void ComponentMultiply(Point3Type &arResult, const Point3Type &arPoint, const Point3Type &aValue);
    static void ComponentMultiply(Point2Type &arResult, const Point2Type &arPoint, T aValue);
    static void ComponentMultiply(Point2Type &arResult, const Point2Type &arPoint, const Point2Type &aValue);

    static void ComponentDiv(Point4Type &arResult, const Point4Type &arPoint, T aValue);
    static void ComponentDiv(Point3Type &arResult, const Point3Type &arPoint, T aValue);
    static void ComponentDiv(Point2Type &arResult, const Point2Type &arPoint, T aValue);

    static T Dot(const Point4Type &arPoint1, const Point4Type &arPoint2);
    static T Dot(const Point3Type &arPoint1, const Point3Type &arPoint2);
    static T Dot(const Point2Type &arPoint1, const Point2Type &arPoint2);

    static void Cross(Point4Type &arResult, const Point4Type &arPoint1, const Point4Type &arPoint2);
    static void Cross(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2);
    static void UnitCross(Point4Type &arResult, const Point4Type &arPoint1, const Point4Type &arPoint2);
    static void UnitCross(Point3Type &arResult, const Point3Type &arPoint1, const Point3Type &arPoint2);
};

#include "bscore/bstpointbase.inl"

#ifdef BETAVERSION
template <class T>
class BSTPoint4Base {
    // TODO BSTPoint4Base: DEPENDENT BSTPoint4Base(const BSTPoint4Base<T> &)
    // TODO BSTPoint4Base: DEPENDENT BSTPoint4Base(T, T, T, T)
    // TODO BSTPoint4Base: DEPENDENT BSTPoint4Base()
public:
    BSTPoint4Base<T> &operator=(const BSTPoint4Base<T> &);
    T x;
    T y;
    T z;
    T w;
};
#endif
