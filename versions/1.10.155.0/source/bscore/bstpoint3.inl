#pragma once
#include "bscore/bstpoint3.h"

template <class T, class Ops>
BSTPoint3<T, Ops>::BSTPoint3(T ax, T ay, T az) : BSTPoint3Base<T>(ax, ay, az) {}

template <class T, class Ops>
bool BSTPoint3<T, Ops>::operator==(const MyType &arPoint) const {
    return this->x == arPoint.x && this->y == arPoint.y && this->z == arPoint.z;
}

template <class T, class Ops>
bool BSTPoint3<T, Ops>::operator!=(const MyType &arPoint) const {
    return !(*this == arPoint);
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator+(const MyType &arPoint) const {
    MyType result;
    Ops::ComponentAdd(result, *this, arPoint);
    return result;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator-() const {
    return MyType(-this->x, -this->y, -this->z);
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator-(const MyType &arPoint) const {
    MyType result;
    Ops::ComponentSub(result, *this, arPoint);
    return result;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator*(T aValue) const {
    MyType result;
    Ops::ComponentMultiply(result, *this, aValue);
    return result;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator*(const MyType &aValue) const {
    MyType result;
    Ops::ComponentMultiply(result, *this, aValue);
    return result;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator/(T aValue) const {
    MyType result;
    Ops::ComponentDiv(result, *this, aValue);
    return result;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator>>(unsigned int auiValue) const {
    return MyType(this->x >> auiValue, this->y >> auiValue, this->z >> auiValue);
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::operator<<(unsigned int auiValue) const {
    return MyType(this->x << auiValue, this->y << auiValue, this->z << auiValue);
}

template <class T, class Ops>
BSTPoint3<T, Ops> &BSTPoint3<T, Ops>::operator+=(const MyType &arPoint) {
    Ops::ComponentAdd(*this, *this, arPoint);
    return *this;
}

template <class T, class Ops>
BSTPoint3<T, Ops> &BSTPoint3<T, Ops>::operator-=(const MyType &arPoint) {
    Ops::ComponentSub(*this, *this, arPoint);
    return *this;
}

template <class T, class Ops>
BSTPoint3<T, Ops> &BSTPoint3<T, Ops>::operator*=(T aValue) {
    Ops::ComponentMultiply(*this, *this, aValue);
    return *this;
}

template <class T, class Ops>
BSTPoint3<T, Ops> &BSTPoint3<T, Ops>::operator/=(T aValue) {
    Ops::ComponentDiv(*this, *this, aValue);
    return *this;
}

template <class T, class Ops>
typename BSTPoint3<T, Ops>::TLength BSTPoint3<T, Ops>::Length() const {
    return Ops::SquareRoot(SqrLength());
}

template <class T, class Ops>
T BSTPoint3<T, Ops>::SqrLength() const {
    return Ops::Dot(*this, *this);
}

template <class T, class Ops>
typename BSTPoint3<T, Ops>::TLength BSTPoint3<T, Ops>::XYLength() const {
    return Ops::SquareRoot(SqrXYLength());
}

template <class T, class Ops>
T BSTPoint3<T, Ops>::SqrXYLength() const {
    return this->x * this->x + this->y * this->y;
}

template <class T, class Ops>
T BSTPoint3<T, Ops>::Dot(const MyType &arPoint) const {
    return Ops::Dot(*this, arPoint);
}

template <class T, class Ops>
void BSTPoint3<T, Ops>::Unitize() {
    *this *= static_cast<T>(Ops::ReciprocalSquareRoot(SqrLength()));
}

template <class T, class Ops>
typename BSTPoint3<T, Ops>::TLength BSTPoint3<T, Ops>::UnitizeGetLength() {
    TLength length = Length();
    *this /= static_cast<T>(length);
    return length;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::Cross(const MyType &arPoint) const {
    MyType result;
    Ops::Cross(result, *this, arPoint);
    return result;
}

template <class T, class Ops>
BSTPoint3<T, Ops> BSTPoint3<T, Ops>::UnitCross(const MyType &arPoint) const {
    MyType result;
    Ops::UnitCross(result, *this, arPoint);
    return result;
}
