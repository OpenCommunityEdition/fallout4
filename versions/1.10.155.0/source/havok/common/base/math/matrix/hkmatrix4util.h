#pragma once

template <class T> class hkMatrix4UtilImpl;

template <class T>
class hkMatrix4UtilImpl {
public:
    typedef hkMatrix4UtilImpl<T> ThisType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    // TODO _computeTransposeMul: void _computeTransposeMul(const DEPENDENT &, const DEPENDENT &, DEPENDENT &)
    // TODO _setMulInverseAffine: void _setMulInverseAffine(const DEPENDENT &, const DEPENDENT &, DEPENDENT &)
    // TODO _setMulInverse: void _setMulInverse(const DEPENDENT &, const DEPENDENT &, DEPENDENT &)
    // TODO invert: hkResult invert(DEPENDENT &, const DEPENDENT &)
    // TODO setInverse: hkResult setInverse(const DEPENDENT &, DEPENDENT &, const DEPENDENT &)
    // TODO _setDiagonal: void _setDiagonal(const DEPENDENT &, DEPENDENT &)
    // TODO _setDiagonal: void _setDiagonal(const DEPENDENT &, DEPENDENT &)
    // TODO _setDiagonal3x3: void _setDiagonal3x3(const DEPENDENT &, DEPENDENT &)
    // TODO _setDiagonal3x3: void _setDiagonal3x3(const DEPENDENT &, DEPENDENT &)
};
