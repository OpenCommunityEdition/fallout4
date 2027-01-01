#pragma once

template <class T>
class FR2Vect2TC {
public:
    FR2Vect2TC() {}
    explicit FR2Vect2TC(T v) : x1(v), x2(v) {}
    FR2Vect2TC(T v1, T v2) : x1(v1), x2(v2) {}
    FR2Vect2TC(const FR2Vect2TC<T> &v) : x1(v.x1), x2(v.x2) {}

    const T &operator[](unsigned int i) const { return (&x1)[i]; }
    T &operator[](unsigned int i) { return (&x1)[i]; }
    void set(T);

    const FR2Vect2TC<T> operator-(const FR2Vect2TC<T> &) const;
    const FR2Vect2TC<T> operator-() const;
    void operator-=(FR2Vect2TC<T>);
    void operator+=(FR2Vect2TC<T>);
    const FR2Vect2TC<T> operator+(const FR2Vect2TC<T> &) const;
    const FR2Vect2TC<T> operator*(T) const;
    const FR2Vect2TC<T> operator/(T) const;
    void operator*=(T);
    void operator/=(T);
    const bool operator==(const FR2Vect2TC<T> &) const;
    const bool operator!=(const FR2Vect2TC<T> &) const;

    const T length() const;
    const T lengthSqr() const;
    const FR2Vect2TC<T> rotate(T) const;
    const T dot(FR2Vect2TC<T>) const;
    const T cross(FR2Vect2TC<T>) const;

    T x1;
    T x2;
};
