#pragma once
#include <iosfwd>
#include <xmemory0>
#include <xstring>

template <class T, int U, int V> class FR2MatrixCTC;

template <class T, int U, int V>
class FR2MatrixCTC {
public:
    const T * operator[](unsigned __int64) const;
    T * operator[](unsigned __int64);
    FR2MatrixCTC<T, 2, 2> operator*(const T &) const;
    FR2MatrixCTC<T, 2, 2> operator*(const FR2MatrixCTC<T, 2, 2> &) const;
    FR2MatrixCTC<T, 2, 2> operator+(const FR2MatrixCTC<T, 2, 2> &) const;
    FR2MatrixCTC<T, 2, 2> operator-() const;
    FR2MatrixCTC<T, 2, 2> operator-(const FR2MatrixCTC<T, 2, 2> &) const;
    FR2MatrixCTC<T, 2, 2> & operator*=(const T &);
    FR2MatrixCTC<T, 2, 2> & operator*=(const FR2MatrixCTC<T, 2, 2> &);
    FR2MatrixCTC<T, 2, 2> & operator+=(const FR2MatrixCTC<T, 2, 2> &);
    FR2MatrixCTC<T, 2, 2> & operator-=(const FR2MatrixCTC<T, 2, 2> &);
    bool operator==(const FR2MatrixCTC<T, 2, 2> &) const;
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > string() const;
    int numRows() const;
    int numCols() const;
    void setZero();
    void setOne();
    void setIdentity();
    FR2MatrixCTC<T, 2, 2> transpose() const;
    T data[2][2];
};
