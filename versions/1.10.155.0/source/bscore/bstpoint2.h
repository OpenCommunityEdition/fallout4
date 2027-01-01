#pragma once
#include "bscore/bstpointbase.h"

template <class T, class Ops = BSTPointDefaultOps<T> >
class BSTPoint2 : public BSTPoint2Base<T>, private Ops {
public:
    typedef typename Ops::TLength TLength;
    typedef BSTPoint2<T, Ops> MyType;

    BSTPoint2() {}
    BSTPoint2(T ax, T ay);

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
    T Dot(const MyType &arPoint) const;
    void Unitize();
    TLength UnitizeGetLength();

    static const MyType ZERO;
    static const MyType UNIT_X;
    static const MyType UNIT_Y;
};

#include "bscore/bstpoint2.inl"
