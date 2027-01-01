#pragma once
#include <string.h>
#include <algorithm>
#include <string>
#include <vector>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"

void fr2Assert(const char *fname, int line);

#define FR2_ASSERT(x)                    \
    {                                    \
        if (!(x))                        \
            fr2Assert(__FILE__, __LINE__);   \
    }

template <class T>
inline T sqr(T v) {
    return v * v;
}

template <class T>
class FR2Vect2TC;
template <class T>
class FR2Vect3TC;

// A matrix of any size, by rows.
template <class T>
class FR2MatrixVTC {
public:
    class RowT {
    public:
        RowT(T *pp, size_t nn) : p(pp), n(nn) {}
        T &operator[](size_t i) const { return p[i]; }

    private:
        RowT &operator=(const RowT &);

        T *const p;
        const size_t n;
    };

    class RowConstT {
    public:
        RowConstT(const T *pp, size_t nn) : p(pp), n(nn) {}
        const T &operator[](size_t i) const { return p[i]; }

    private:
        RowConstT &operator=(const RowConstT &);

        const T *const p;
        const size_t n;
    };

    FR2MatrixVTC() : nrows(0), ncols(0) { data.clear(); }
    FR2MatrixVTC(const FR2MatrixVTC<T> &m) : nrows(m.nrows), ncols(m.ncols) {
        AutoMemContext memContext(MC_FG_SYSTEM, false, __FILE__, __LINE__);
        data.resize(nrows * ncols);
        if (data.size() && m.data.size())
            ourMemcpy(&data[0], &m.data[0], nrows * ncols * sizeof(T));
    }
    FR2MatrixVTC(int nr, int nc) : nrows(nr), ncols(nc) { data.resize(nrows * ncols); }
    ~FR2MatrixVTC() {}

    void resize(int nr, int nc) {
        nrows = nr;
        ncols = nc;
        data.resize(nr * nc);
    }

    RowT operator[](size_t i) { return RowT(&data[i * ncols], ncols); }
    RowConstT operator[](size_t i) const { return RowConstT(&data[i * ncols], ncols); }

    unsigned int numRows() const { return nrows; }
    unsigned int numCols() const { return ncols; }
    void setZero() { memset(&data[0], 0, nrows * ncols * sizeof(T)); }
    void setOne();
    void setVals(T);
    void setIdentity();

    bool operator==(const FR2MatrixVTC<T> &m) const {
        if (m.nrows != nrows || m.ncols != ncols)
            return false;
        if (nrows == 0 || ncols == 0)
            return true;
        return memcmp(&data[0], &m.data[0], nrows * (size_t)ncols * sizeof(T)) == 0;
    }
    bool operator!=(const FR2MatrixVTC<T> &m) const;

    FR2MatrixVTC<T> &operator=(const std::vector<T> &m);
    FR2MatrixVTC<T> &operator=(const FR2MatrixVTC<T> &m) {
        if (this != &m) {
            nrows = m.nrows;
            ncols = m.ncols;
            data.resize(nrows * ncols);
            ourMemcpy(&data[0], &m.data[0], nrows * ncols * sizeof(T));
        }
        return *this;
    }

    FR2MatrixVTC<T> operator*(const FR2MatrixVTC<T> &m) const {
        FR2_ASSERT(ncols == m.nrows);
        FR2MatrixVTC<T> newMat(nrows, m.ncols);
        newMat.setZero();
        for (size_t ii = 0; ii < nrows; ii++) {
            for (size_t jj = 0; jj < ncols; jj++) {
                for (size_t kk = 0; kk < m.ncols; kk++)
                    newMat[ii][kk] += (*this)[ii][jj] * m[jj][kk];
            }
        }
        return newMat;
    }

    FR2MatrixVTC<T> operator*(T d) const {
        FR2MatrixVTC<T> newMat(nrows, ncols);
        typename std::vector<T>::iterator nd = newMat.data.begin();
        for (typename std::vector<T>::const_iterator dptr = data.begin(); dptr != data.end(); ++dptr, ++nd)
            *nd = *dptr * d;
        return newMat;
    }

    FR2MatrixVTC<T> operator+(const FR2MatrixVTC<T> &m) const {
        FR2_ASSERT(nrows == m.nrows && ncols == m.ncols);
        FR2MatrixVTC<T> newMat(nrows, ncols);
        typename std::vector<T>::iterator nd = newMat.data.begin();
        typename std::vector<T>::const_iterator d1 = data.begin();
        typename std::vector<T>::const_iterator d2 = m.data.begin();
        for (; d1 != data.end(); ++d1, ++d2, ++nd)
            *nd = *d1 + *d2;
        return newMat;
    }

    FR2MatrixVTC<T> &operator*=(T d) {
        typename std::vector<T>::iterator dptr;
        for (dptr = data.begin(); dptr != data.end(); ++dptr)
            *dptr *= d;
        return *this;
    }

    FR2Vect2TC<T> operator*(const FR2Vect2TC<T> &d) const;
    FR2Vect3TC<T> operator*(const FR2Vect3TC<T> &d) const;
    FR2MatrixVTC<T> operator/(T) const;
    FR2MatrixVTC<T> operator+(T m) const;
    FR2Vect2TC<T> operator+(const FR2Vect2TC<T> &m) const;
    FR2Vect3TC<T> operator+(const FR2Vect3TC<T> &m) const;
    FR2MatrixVTC<T> operator-(T) const;
    FR2Vect2TC<T> operator-(const FR2Vect2TC<T> &) const;
    FR2Vect3TC<T> operator-(const FR2Vect3TC<T> &) const;
    FR2MatrixVTC<T> operator-(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> &operator*=(const FR2MatrixVTC<T> &d);
    FR2MatrixVTC<T> &operator/=(T);
    FR2MatrixVTC<T> &operator+=(T);
    FR2MatrixVTC<T> &operator+=(const std::vector<T, std::allocator<T> > &);
    FR2MatrixVTC<T> &operator+=(const FR2Vect2TC<T> &);
    FR2MatrixVTC<T> &operator+=(const FR2Vect3TC<T> &);
    FR2MatrixVTC<T> &operator+=(const FR2MatrixVTC<T> &);
    FR2MatrixVTC<T> &operator-=(T);
    FR2MatrixVTC<T> &operator-=(const std::vector<T, std::allocator<T> > &);
    FR2MatrixVTC<T> &operator-=(const FR2Vect2TC<T> &);
    FR2MatrixVTC<T> &operator-=(const FR2Vect3TC<T> &);
    FR2MatrixVTC<T> &operator-=(const FR2MatrixVTC<T> &);

    std::string string() const;
    FR2MatrixVTC<T> transpose() const;
    void sortRows(std::vector<T> &);
    void sortColumns(std::vector<T> &);
    FR2MatrixVTC<T> cartesianProduct(const FR2MatrixVTC<T> &) const;
    T length() const;

    T lengthSqr() const {
        T tot = T(0);
        for (unsigned int i = 0; i < nrows; i++) {
            for (unsigned int j = 0; j < ncols; j++)
                tot += sqr((*this)[i][j]);
        }
        return tot;
    }

    T rowVecLength(unsigned int) const;
    T colVecLength(unsigned int) const;
    FR2MatrixVTC<T> rowMean() const;
    FR2MatrixVTC<T> colMean() const;

    FR2MatrixVTC<T> subMatrix(unsigned int firstRow, unsigned int firstCol, unsigned int numRowsSub, unsigned int numColsSub) const {
        FR2_ASSERT(firstCol + numColsSub <= ncols && firstRow + numRowsSub <= nrows);
        FR2MatrixVTC<T> retval(numRowsSub, numColsSub);
        if (numRowsSub != 0 && numColsSub != 0) {
            for (unsigned int i = 0; i < retval.nrows; i++)
                ourMemcpy(&retval[i][0], &(*this)[firstRow + i][firstCol], retval.ncols * sizeof(T));
        }
        return retval;
    }

    FR2MatrixVTC<T> colVec(unsigned int) const;
    FR2MatrixVTC<T> rowVec(unsigned int) const;
    FR2MatrixVTC<T> rowAdd(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> colAdd(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> rowSub(const FR2MatrixVTC<T> &) const;
    FR2MatrixVTC<T> colSub(const FR2MatrixVTC<T> &) const;
    void removeLastRows(unsigned int);

    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// The rows of matL under those of matU. Either may be empty.
template <class T>
FR2MatrixVTC<T> concatCols(const FR2MatrixVTC<T> &matU, const FR2MatrixVTC<T> &matL) {
    bool emptyU = matU.numRows() == 0 || matU.numCols() == 0;
    bool emptyL = matL.numRows() == 0 || matL.numCols() == 0;
    if (emptyU && emptyL)
        return FR2MatrixVTC<T>(0, 0);
    if (emptyU)
        return matL;
    if (emptyL)
        return matU;
    FR2_ASSERT(matU.numCols() == matL.numCols());
    FR2MatrixVTC<T> retval(matU.numRows() + matL.numRows(), matU.numCols());
    ourMemcpy(&retval[0][0], &matU[0][0], matU.numRows() * matU.numCols() * sizeof(T));
    ourMemcpy(&retval[matU.numRows()][0], &matL[0][0], matL.numRows() * matL.numCols() * sizeof(T));
    return retval;
}
