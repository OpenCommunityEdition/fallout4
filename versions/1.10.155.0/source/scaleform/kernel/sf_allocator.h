#pragma once

namespace Scaleform {

template <int T>
class AllocatorBaseLH {
public:
    static void * Alloc(const void *, unsigned __int64, const char *, unsigned int);
    static void * Realloc(void *, unsigned __int64, const char *, unsigned int);
    static void Free(void *);
};

template <int T>
class AllocatorBaseDH {
public:
    static void * Alloc(const void *, unsigned __int64, const char *, unsigned int);
    static void * Realloc(void *, unsigned __int64, const char *, unsigned int);
    static void Free(void *);
};

template <int T>
class AllocatorBaseGH {
public:
    static void * Alloc(const void *, unsigned __int64, const char *, unsigned int);
    static void * Realloc(void *, unsigned __int64, const char *, unsigned int);
    static void Free(void * p);
};

template <class T>
class ConstructorPOD {
public:
    static void Construct(void *, const T &);
    static void Construct(void *);
    static void ConstructArray(void *, unsigned __int64, const T *);
    static void ConstructArray(void *, unsigned __int64, const T &);
    static void ConstructArray(void *, unsigned __int64);
    static void Destruct(T *);
    static void DestructArray(T *, unsigned __int64);
    static void CopyArrayForward(T *, const T *, unsigned __int64);
    static void CopyArrayBackward(T *, const T *, unsigned __int64);
    static bool IsMovable();
};

template <class T>
class ConstructorMov {
public:
    static void Construct(void *, const T &);
    static void Construct(void *);
    static void ConstructArray(void *, unsigned __int64, const T *);
    static void ConstructArray(void *, unsigned __int64, const T &);
    static void ConstructArray(void *, unsigned __int64);
    static void Destruct(T *);
    static void DestructArray(T *, unsigned __int64);
    static void CopyArrayForward(T *, const T *, unsigned __int64);
    static void CopyArrayBackward(T *, const T *, unsigned __int64);
    static bool IsMovable();
};

template <class T>
class ConstructorCPP {
public:
    static void Construct(void *, const T &);
    static void Construct(void *);
    static void ConstructArray(void *, unsigned __int64, const T *);
    static void ConstructArray(void *, unsigned __int64, const T &);
    static void ConstructArray(void *, unsigned __int64);
    static void Destruct(T *);
    static void DestructArray(T * p, unsigned __int64 count);
    static void CopyArrayForward(T *, const T *, unsigned __int64);
    static void CopyArrayBackward(T *, const T *, unsigned __int64);
    static bool IsMovable();
};

template <class T, int U>
struct AllocatorGH_POD : public Scaleform::AllocatorBaseGH<2>, public Scaleform::ConstructorPOD<T> {
};

template <class T, int U>
struct AllocatorGH : public Scaleform::AllocatorBaseGH<U>, public Scaleform::ConstructorMov<T> {
};

template <class T, int U>
struct AllocatorGH_CPP : public Scaleform::AllocatorBaseGH<2>, public Scaleform::ConstructorCPP<T> {
};

template <class T, int U>
struct AllocatorLH_POD : public Scaleform::AllocatorBaseLH<U>, public Scaleform::ConstructorPOD<T> {
};

template <class T, int U>
struct AllocatorLH : public Scaleform::AllocatorBaseLH<U>, public Scaleform::ConstructorMov<T> {
};

template <class T, int U>
struct AllocatorDH_POD : public Scaleform::AllocatorBaseDH<U>, public Scaleform::ConstructorPOD<T> {
};

template <class T, int U>
struct AllocatorDH : public Scaleform::AllocatorBaseDH<U>, public Scaleform::ConstructorMov<T> {
};

}  // namespace Scaleform
