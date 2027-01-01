#pragma once
#include "bscore/bstpoint2.h"

template <class T, class Ops>
BSTPoint2<T, Ops>::BSTPoint2(T ax, T ay) : BSTPoint2Base<T>(ax, ay) {}

template <class T, class Ops>
bool BSTPoint2<T, Ops>::operator==(const MyType &arPoint) const {
    return this->x == arPoint.x && this->y == arPoint.y;
}

template <class T, class Ops>
bool BSTPoint2<T, Ops>::operator!=(const MyType &arPoint) const {
    return !(*this == arPoint);
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator+(const MyType &arPoint) const {
    MyType result;
    Ops::ComponentAdd(result, *this, arPoint);
    return result;
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator-() const {
    return MyType(-this->x, -this->y);
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator-(const MyType &arPoint) const {
    MyType result;
    Ops::ComponentSub(result, *this, arPoint);
    return result;
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator*(T aValue) const {
    MyType result;
    Ops::ComponentMultiply(result, *this, aValue);
    return result;
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator*(const MyType &aValue) const {
    MyType result;
    Ops::ComponentMultiply(result, *this, aValue);
    return result;
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator/(T aValue) const {
    MyType result;
    Ops::ComponentDiv(result, *this, aValue);
    return result;
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator>>(unsigned int auiValue) const {
    return MyType(this->x >> auiValue, this->y >> auiValue);
}

template <class T, class Ops>
BSTPoint2<T, Ops> BSTPoint2<T, Ops>::operator<<(unsigned int auiValue) const {
    return MyType(this->x << auiValue, this->y << auiValue);
}

template <class T, class Ops>
BSTPoint2<T, Ops> &BSTPoint2<T, Ops>::operator+=(const MyType &arPoint) {
    Ops::ComponentAdd(*this, *this, arPoint);
    return *this;
}

template <class T, class Ops>
BSTPoint2<T, Ops> &BSTPoint2<T, Ops>::operator-=(const MyType &arPoint) {
    Ops::ComponentSub(*this, *this, arPoint);
    return *this;
}

template <class T, class Ops>
BSTPoint2<T, Ops> &BSTPoint2<T, Ops>::operator*=(T aValue) {
    Ops::ComponentMultiply(*this, *this, aValue);
    return *this;
}

template <class T, class Ops>
BSTPoint2<T, Ops> &BSTPoint2<T, Ops>::operator/=(T aValue) {
    Ops::ComponentDiv(*this, *this, aValue);
    return *this;
}

template <class T, class Ops>
typename BSTPoint2<T, Ops>::TLength BSTPoint2<T, Ops>::Length() const {
    return Ops::SquareRoot(SqrLength());
}

template <class T, class Ops>
T BSTPoint2<T, Ops>::SqrLength() const {
    return Ops::Dot(*this, *this);
}

template <class T, class Ops>
T BSTPoint2<T, Ops>::Dot(const MyType &arPoint) const {
    return Ops::Dot(*this, arPoint);
}

template <class T, class Ops>
void BSTPoint2<T, Ops>::Unitize() {
    *this *= static_cast<T>(Ops::ReciprocalSquareRoot(SqrLength()));
}

template <class T, class Ops>
typename BSTPoint2<T, Ops>::TLength BSTPoint2<T, Ops>::UnitizeGetLength() {
    TLength length = Length();
    *this /= static_cast<T>(length);
    return length;
}
