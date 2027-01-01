#pragma once
#include "bscore/bstpointbase.h"

template <class T, class U> class BSTPoint3;

template <class T, class U>
class BSTPoint3 : public BSTPoint3Base<T>, private U {
public:
    typedef float TLength;
    typedef BSTPoint3<T, U> MyType;
    BSTPoint3(T ax, T ay, T az);
    BSTPoint3();
    bool operator==(const BSTPoint3<T, U> &) const;
    bool operator!=(const BSTPoint3<T, U> &) const;
    BSTPoint3<T, U> operator+(const BSTPoint3<T, U> & arPoint) const;
    BSTPoint3<T, U> operator-() const;
    BSTPoint3<T, U> operator-(const BSTPoint3<T, U> & arPoint) const;
    BSTPoint3<T, U> operator*(const BSTPoint3<T, U> & aValue) const;
    BSTPoint3<T, U> operator*(T aValue) const;
    BSTPoint3<T, U> operator/(T aValue) const;
    BSTPoint3<T, U> operator>>(unsigned int auiValue) const;
    BSTPoint3<T, U> operator<<(unsigned int) const;
    BSTPoint3<T, U> & operator+=(const BSTPoint3<T, U> & arPoint);
    BSTPoint3<T, U> & operator-=(const BSTPoint3<T, U> &);
    BSTPoint3<T, U> & operator*=(T);
    BSTPoint3<T, U> & operator/=(T);
    T & operator[](unsigned int auiIndex);
    const T & operator[](unsigned int auiIndex) const;
    float Length() const;
    T SqrLength() const;
    float XYLength() const;
    T SqrXYLength() const;
    void Unitize();
    float UnitizeGetLength();
    T Dot(const BSTPoint3<T, U> &) const;
    BSTPoint3<T, U> Cross(const BSTPoint3<T, U> &) const;
    BSTPoint3<T, U> UnitCross(const BSTPoint3<T, U> &) const;
    static const BSTPoint3<T, U> ZERO;
    static const BSTPoint3<T, U> UNIT_X;
    static const BSTPoint3<T, U> UNIT_Y;
    static const BSTPoint3<T, U> UNIT_Z;
    static const BSTPoint3<T, U> UNIT_ALL;
};
