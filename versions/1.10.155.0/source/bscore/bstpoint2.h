#pragma once
#include "bscore/bstpointbase.h"

template <class T, class U> class BSTPoint2;

template <class T, class U>
class BSTPoint2 : public BSTPoint2Base<T>, private U {
public:
    typedef float TLength;
    typedef BSTPoint2<T, U> MyType;
    BSTPoint2(T ax, T ay);
    BSTPoint2();
    bool operator==(const BSTPoint2<T, U> & arPoint) const;
    bool operator!=(const BSTPoint2<T, U> & arPoint) const;
    BSTPoint2<T, U> operator+(const BSTPoint2<T, U> & arPoint) const;
    BSTPoint2<T, U> operator-() const;
    BSTPoint2<T, U> operator-(const BSTPoint2<T, U> & arPoint) const;
    BSTPoint2<T, U> operator*(T aValue) const;
    BSTPoint2<T, U> operator*(const BSTPoint2<T, U> & aValue) const;
    BSTPoint2<T, U> operator/(T aValue) const;
    BSTPoint2<T, U> operator>>(unsigned int auiValue) const;
    BSTPoint2<T, U> operator<<(unsigned int) const;
    BSTPoint2<T, U> & operator+=(const BSTPoint2<T, U> & arPoint);
    BSTPoint2<T, U> & operator-=(const BSTPoint2<T, U> & arPoint);
    BSTPoint2<T, U> & operator*=(T aValue);
    BSTPoint2<T, U> & operator/=(T aValue);
    T & operator[](unsigned int auiIndex);
    const T & operator[](unsigned int auiIndex) const;
    float Length() const;
    T SqrLength() const;
    T Dot(const BSTPoint2<T, U> & arPoint) const;
    void Unitize();
    float UnitizeGetLength();
    static const BSTPoint2<T, U> ZERO;
    static const BSTPoint2<T, U> UNIT_X;
    static const BSTPoint2<T, U> UNIT_Y;
};
