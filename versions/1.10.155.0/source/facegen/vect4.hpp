#pragma once

template <class T> class FutVect4TC;

template <class T>
class FutVect4TC {
    // TODO FutVect4TC: DEPENDENT FutVect4TC(const T &, const T &, const T &, const T &)
    // TODO FutVect4TC: DEPENDENT FutVect4TC(T)
    // TODO FutVect4TC: DEPENDENT FutVect4TC()
    // TODO operator[]: const T & operator[](DEPENDENT)
    // TODO operator[]: T & operator[](DEPENDENT)
    // TODO set: DEPENDENT set(T)
public:
    const FutVect4TC<T> operator-(const FutVect4TC<T> &) const;
    const FutVect4TC<T> operator-() const;
    // TODO operator-=: DEPENDENT operator-=(const FutVect4TC<T> &)
    // TODO operator+=: DEPENDENT operator+=(const FutVect4TC<T> &)
    const FutVect4TC<T> operator+(const FutVect4TC<T> &) const;
    const FutVect4TC<T> operator*(T) const;
    const FutVect4TC<T> operator/(T) const;
    // TODO operator*=: DEPENDENT operator*=(T)
    // TODO operator/=: DEPENDENT operator/=(T)
    // TODO operator==: const DEPENDENT operator==(const FutVect4TC<T> &)
    // TODO operator!=: const DEPENDENT operator!=(const FutVect4TC<T> &)
    const T length() const;
    const T lengthSqr() const;
    const T dot(const FutVect4TC<T> &) const;
    T x1;
    T x2;
    T x3;
    T x4;
};
