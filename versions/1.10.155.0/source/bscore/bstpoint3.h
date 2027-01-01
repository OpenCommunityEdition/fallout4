#pragma once
#include "bscore/bstpointbase.h"

template <class T, class Ops = BSTPointDefaultOps<T> >
class BSTPoint3 : public BSTPoint3Base<T>, private Ops {
public:
    typedef typename Ops::TLength TLength;
    typedef BSTPoint3<T, Ops> MyType;

    BSTPoint3() {}
    BSTPoint3(T ax, T ay, T az);

    bool operator==(const MyType &arPoint) const;
    bool operator!=(const MyType &arPoint) const;
    MyType operator+(const MyType &arPoint) const;
    MyType operator-() const;
    MyType operator-(const MyType &arPoint) const;
    MyType operator*(T aValue) const;
    MyType operator*(const MyType &aValue) const;
    MyType operator/(T aValue) const;
    MyType operator>>(unsigned int auiValue) const;
    MyType operator<<(unsigned int auiValue) const;
    MyType &operator+=(const MyType &arPoint);
    MyType &operator-=(const MyType &arPoint);
    MyType &operator*=(T aValue);
    MyType &operator/=(T aValue);
    T &operator[](unsigned int auiIndex) { return (&this->x)[auiIndex]; }
    const T &operator[](unsigned int auiIndex) const { return (&this->x)[auiIndex]; }

    TLength Length() const;
    T SqrLength() const;
    TLength XYLength() const;
    T SqrXYLength() const;
    void Unitize();
    TLength UnitizeGetLength();
    T Dot(const MyType &arPoint) const;
    MyType Cross(const MyType &arPoint) const;
    MyType UnitCross(const MyType &arPoint) const;

    static const MyType ZERO;
    static const MyType UNIT_X;
    static const MyType UNIT_Y;
    static const MyType UNIT_Z;
    static const MyType UNIT_ALL;
};

#include "bscore/bstpoint3.inl"
