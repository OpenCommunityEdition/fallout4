#pragma once
#include <vector>
#include <xmemory0>

template <class T> class FR2MatrixVTC;
template <class T> class FR2Vect2TC;
template <class T> class FR2Vect3TC;

template <class T>
class FR2MatrixVTC {
public:
    class RowT {
        // TODO RowT: DEPENDENT RowT(T *, DEPENDENT)
        // TODO operator[]: T & operator[](DEPENDENT)
        FR2MatrixVTC<float>::RowT & operator=(const FR2MatrixVTC<float>::RowT &);
        // TODO n: its type differs between instantiations, such as ?
        T * const p;
    };
    class RowConstT {
        // TODO RowConstT: DEPENDENT RowConstT(const T *, DEPENDENT)
        // TODO operator[]: const T & operator[](DEPENDENT)
        FR2MatrixVTC<float>::RowConstT & operator=(const FR2MatrixVTC<float>::RowConstT &);
        // TODO n: its type differs between instantiations, such as ?
        const T * const p;
    };
    // TODO FR2MatrixVTC: DEPENDENT FR2MatrixVTC(DEPENDENT, DEPENDENT)
    // TODO FR2MatrixVTC: DEPENDENT FR2MatrixVTC(const FR2MatrixVTC<T> &)
    // TODO FR2MatrixVTC: DEPENDENT FR2MatrixVTC()
    // TODO ~FR2MatrixVTC: DEPENDENT ~FR2MatrixVTC()
    // TODO resize: DEPENDENT resize(DEPENDENT, DEPENDENT)
    // TODO operator[]: FR2MatrixVTC<float>::RowConstT operator[](DEPENDENT)
    // TODO operator[]: FR2MatrixVTC<float>::RowT operator[](DEPENDENT)
    // TODO operator==: DEPENDENT operator==(const FR2MatrixVTC<T> &)
    // TODO operator!=: DEPENDENT operator!=(const FR2MatrixVTC<T> &)
    FR2MatrixVTC<T> & operator=(const std::vector<T, std::allocator<T> > & m);
    FR2MatrixVTC<T> & operator=(const FR2MatrixVTC<T> & m);
    FR2MatrixVTC<T> operator*(T d) const;
    std::vector<T, std::allocator<T> > operator*(const std::vector<T, std::allocator<T> > & d) const;
    FR2Vect2TC<T> operator*(const FR2Vect2TC<T> & d) const;
    FR2Vect3TC<T> operator*(const FR2Vect3TC<T> & d) const;
    FR2MatrixVTC<T> operator*(const FR2MatrixVTC<T> & d) const;
    FR2MatrixVTC<T> operator/(T) const;
    FR2MatrixVTC<T> operator+(T m) const;
    std::vector<T, std::allocator<T> > operator+(const std::vector<T, std::allocator<T> > & m) const;
    FR2Vect2TC<T> operator+(const FR2Vect2TC<T> & m) const;
    FR2Vect3TC<T> operator+(const FR2Vect3TC<T> & m) const;
    FR2MatrixVTC<T> operator+(const FR2MatrixVTC<T> & m) const;
    FR2MatrixVTC<T> operator-(T) const;
    std::vector<T, std::allocator<T> > operator-(const std::vector<T, std::allocator<T> > &) const;
    FR2Vect2TC<T> operator-(const FR2Vect2TC<T> &) const;
    FR2Vect3TC<T> operator-(const FR2Vect3TC<T> &) const;
    FR2MatrixVTC<T> operator-(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> & operator*=(T d);
    FR2MatrixVTC<T> & operator*=(const FR2MatrixVTC<T> & d);
    FR2MatrixVTC<T> & operator/=(T);
    FR2MatrixVTC<T> & operator+=(T);
    FR2MatrixVTC<T> & operator+=(const std::vector<T, std::allocator<T> > &);
    FR2MatrixVTC<T> & operator+=(const FR2Vect2TC<T> &);
    FR2MatrixVTC<T> & operator+=(const FR2Vect3TC<T> &);
    FR2MatrixVTC<T> & operator+=(const FR2MatrixVTC<T> &);
    FR2MatrixVTC<T> & operator-=(T);
    FR2MatrixVTC<T> & operator-=(const std::vector<T, std::allocator<T> > &);
    FR2MatrixVTC<T> & operator-=(const FR2Vect2TC<T> &);
    FR2MatrixVTC<T> & operator-=(const FR2Vect3TC<T> &);
    FR2MatrixVTC<T> & operator-=(const FR2MatrixVTC<T> &);
    // TODO string: std::basic_string<DEPENDENT, std::char_traits<DEPENDENT>, std::allocator<DEPENDENT> > string()
    // TODO numRows: DEPENDENT numRows()
    // TODO numCols: DEPENDENT numCols()
    // TODO setZero: DEPENDENT setZero()
    // TODO setOne: DEPENDENT setOne()
    // TODO setVals: DEPENDENT setVals(T)
    // TODO setIdentity: DEPENDENT setIdentity()
    FR2MatrixVTC<T> transpose() const;
    // TODO sortRows: DEPENDENT sortRows(std::vector<T, std::allocator<T> > &)
    // TODO sortColumns: DEPENDENT sortColumns(std::vector<T, std::allocator<T> > &)
    FR2MatrixVTC<T> cartesianProduct(const FR2MatrixVTC<T> &) const;
    T length() const;
    T lengthSqr() const;
    // TODO rowVecLength: T rowVecLength(DEPENDENT)
    // TODO colVecLength: T colVecLength(DEPENDENT)
    FR2MatrixVTC<T> rowMean() const;
    FR2MatrixVTC<T> colMean() const;
    // TODO subMatrix: FR2MatrixVTC<T> subMatrix(DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO colVec: FR2MatrixVTC<T> colVec(DEPENDENT)
    // TODO rowVec: FR2MatrixVTC<T> rowVec(DEPENDENT)
    FR2MatrixVTC<T> rowAdd(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> colAdd(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> rowSub(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> colSub(const FR2MatrixVTC<T> &) const;
    // TODO removeLastRows: DEPENDENT removeLastRows(DEPENDENT)
    // TODO nrows: its type differs between instantiations, such as unsigned int
    // TODO ncols: its type differs between instantiations, such as unsigned int
    std::vector<T, std::allocator<T> > data;
};
