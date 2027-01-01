#pragma once
#include "bscore/bscoretypes.h"

template <class T> class BSTPoint2Base;
template <class T> class BSTPoint3Base;
template <class T> class BSTPoint4Base;

template <class T>
class BSTPoint2Base {
public:
    BSTPoint2Base(const BSTPoint2Base<T> & arPointBase);
    BSTPoint2Base(T ax, T ay);
    BSTPoint2Base();
    BSTPoint2Base<T> & operator=(const BSTPoint2Base<T> & arPointBase);
    T x;
    T y;
};

template <class T>
class BSTPoint3Base {
public:
    BSTPoint3Base(const BSTPoint3Base<T> & arPointBase);
    BSTPoint3Base(T ax, T ay, T az);
    BSTPoint3Base();
    BSTPoint3Base<T> & operator=(const BSTPoint3Base<T> & arPointBase);
    T x;
    T y;
    T z;
};

template <class T>
class BSTPointDefaultOps {
public:
    typedef BSTPoint2Base<T> Point2Type;
    typedef BSTPoint3Base<T> Point3Type;
    typedef BSTPoint4Base<T> Point4Type;
    typedef float TLength;
    static float SquareRoot(T aValue);
    static float ReciprocalSquareRoot(T aValue);
    static void ComponentAdd(BSTPoint4Base<T> & arResult, const BSTPoint4Base<T> & arPoint1, const BSTPoint4Base<T> & arPoint2);
    static void ComponentAdd(BSTPoint3Base<T> & arResult, const BSTPoint3Base<T> & arPoint1, const BSTPoint3Base<T> & arPoint2);
    static void ComponentAdd(BSTPoint2Base<T> & arResult, const BSTPoint2Base<T> & arPoint1, const BSTPoint2Base<T> & arPoint2);
    static void ComponentSub(BSTPoint4Base<T> & arResult, const BSTPoint4Base<T> & arPoint1, const BSTPoint4Base<T> & arPoint2);
    static void ComponentSub(BSTPoint3Base<T> & arResult, const BSTPoint3Base<T> & arPoint1, const BSTPoint3Base<T> & arPoint2);
    static void ComponentSub(BSTPoint2Base<T> & arResult, const BSTPoint2Base<T> & arPoint1, const BSTPoint2Base<T> & arPoint2);
    static void ComponentMultiply(BSTPoint4Base<T> & arResult, const BSTPoint4Base<T> & arPoint, T aValue);
    static void ComponentMultiply(BSTPoint4Base<T> & arResult, const BSTPoint4Base<T> & arPoint, const BSTPoint4Base<T> & aValue);
    static void ComponentMultiply(BSTPoint3Base<T> & arResult, const BSTPoint3Base<T> & arPoint, T aValue);
    static void ComponentMultiply(BSTPoint3Base<T> & arResult, const BSTPoint3Base<T> & arPoint, const BSTPoint3Base<T> & aValue);
    static void ComponentMultiply(BSTPoint2Base<T> & arResult, const BSTPoint2Base<T> & arPoint, T aValue);
    static void ComponentMultiply(BSTPoint2Base<T> & arResult, const BSTPoint2Base<T> & arPoint, const BSTPoint2Base<T> & aValue);
    static void ComponentDiv(BSTPoint4Base<T> & arResult, const BSTPoint4Base<T> & arPoint, T aValue);
    static void ComponentDiv(BSTPoint3Base<T> & arResult, const BSTPoint3Base<T> & arPoint, T aValue);
    static void ComponentDiv(BSTPoint2Base<T> & arResult, const BSTPoint2Base<T> & arPoint, T aValue);
    static T Dot(const BSTPoint4Base<T> & arPoint1, const BSTPoint4Base<T> & arPoint2);
    static T Dot(const BSTPoint3Base<T> & arPoint1, const BSTPoint3Base<T> & arPoint2);
    static T Dot(const BSTPoint2Base<T> & arPoint1, const BSTPoint2Base<T> & arPoint2);
    static void Cross(BSTPoint4Base<T> &, const BSTPoint4Base<T> &, const BSTPoint4Base<T> &);
    static void Cross(BSTPoint3Base<T> &, const BSTPoint3Base<T> &, const BSTPoint3Base<T> &);
    static void UnitCross(BSTPoint4Base<T> &, const BSTPoint4Base<T> &, const BSTPoint4Base<T> &);
    static void UnitCross(BSTPoint3Base<T> &, const BSTPoint3Base<T> &, const BSTPoint3Base<T> &);
};
