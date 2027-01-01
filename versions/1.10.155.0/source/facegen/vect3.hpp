#pragma once

template <class T> class FR2Vect3TC;

template <class T>
class FR2Vect3TC {
public:
    FR2Vect3TC(T aX, T aY, T aZ) : x1(aX), x2(aY), x3(aZ) {}
    FR2Vect3TC(T);
    FR2Vect3TC() : x1(0), x2(0), x3(0) {}
    const T & operator[](unsigned int) const;
    T & operator[](unsigned int);
    void set(T);
    const FR2Vect3TC<T> operator-(const FR2Vect3TC<T> &) const;
    const FR2Vect3TC<T> operator-() const;
    void operator-=(FR2Vect3TC<T>);
    void operator+=(FR2Vect3TC<T>);
    const FR2Vect3TC<T> operator+(const FR2Vect3TC<T> &) const;
    const FR2Vect3TC<T> operator*(T) const;
    const FR2Vect3TC<T> operator/(T) const;
    void operator*=(T);
    void operator/=(T);
    const bool operator==(const FR2Vect3TC<T> &) const;
    const bool operator!=(const FR2Vect3TC<T> &) const;
    const T length() const;
    const T lengthSqr() const;
    const FR2Vect3TC<T> rotateX(T) const;
    const FR2Vect3TC<T> rotateY(T) const;
    const FR2Vect3TC<T> rotateZ(T) const;
    const FR2Vect3TC<T> rotateK(FR2Vect3TC<T>, T) const;
    const FR2Vect3TC<T> cross(FR2Vect3TC<T>) const;
    const T dot(FR2Vect3TC<T>) const;
    T x1;
    T x2;
    T x3;
};
