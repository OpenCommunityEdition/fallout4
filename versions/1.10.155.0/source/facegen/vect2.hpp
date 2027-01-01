#pragma once

template <class T> class FR2Vect2TC;

template <class T>
class FR2Vect2TC {
    // TODO FR2Vect2TC: DEPENDENT FR2Vect2TC(T, T)
    // TODO FR2Vect2TC: DEPENDENT FR2Vect2TC(T)
    // TODO FR2Vect2TC: DEPENDENT FR2Vect2TC(const FR2Vect2TC<T> &)
    // TODO FR2Vect2TC: DEPENDENT FR2Vect2TC()
    // TODO operator[]: const T & operator[](DEPENDENT)
    // TODO operator[]: T & operator[](DEPENDENT)
    // TODO set: DEPENDENT set(T)
public:
    const FR2Vect2TC<T> operator-(const FR2Vect2TC<T> &) const;
    const FR2Vect2TC<T> operator-() const;
    // TODO operator-=: DEPENDENT operator-=(FR2Vect2TC<T>)
    // TODO operator+=: DEPENDENT operator+=(FR2Vect2TC<T>)
    const FR2Vect2TC<T> operator+(const FR2Vect2TC<T> &) const;
    const FR2Vect2TC<T> operator*(T) const;
    const FR2Vect2TC<T> operator/(T) const;
    // TODO operator/=: DEPENDENT operator/=(T)
    // TODO operator*=: DEPENDENT operator*=(T)
    // TODO operator==: const DEPENDENT operator==(const FR2Vect2TC<T> &)
    // TODO operator!=: const DEPENDENT operator!=(const FR2Vect2TC<T> &)
    const T length() const;
    const T lengthSqr() const;
    const FR2Vect2TC<T> rotate(T) const;
    const T dot(FR2Vect2TC<T>) const;
    const T cross(FR2Vect2TC<T>) const;
    T x1;
    T x2;
};
