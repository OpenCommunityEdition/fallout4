#pragma once

template <class T>
class FutVect4TC {
public:
    FutVect4TC() {}
    explicit FutVect4TC(T v) : x1(v), x2(v), x3(v), x4(v) {}
    FutVect4TC(const T &v1, const T &v2, const T &v3, const T &v4) : x1(v1), x2(v2), x3(v3), x4(v4) {}

    const T &operator[](unsigned int i) const { return (&x1)[i]; }
    T &operator[](unsigned int i) { return (&x1)[i]; }
    void set(T);

    const FutVect4TC<T> operator-(const FutVect4TC<T> &) const;
    const FutVect4TC<T> operator-() const;
    void operator-=(const FutVect4TC<T> &);
    void operator+=(const FutVect4TC<T> &);
    const FutVect4TC<T> operator+(const FutVect4TC<T> &) const;
    const FutVect4TC<T> operator*(T) const;
    const FutVect4TC<T> operator/(T) const;
    void operator*=(T);
    void operator/=(T);
    const bool operator==(const FutVect4TC<T> &) const;
    const bool operator!=(const FutVect4TC<T> &) const;

    const T length() const;
    const T lengthSqr() const;
    const T dot(const FutVect4TC<T> &) const;

    T x1;
    T x2;
    T x3;
    T x4;
};
