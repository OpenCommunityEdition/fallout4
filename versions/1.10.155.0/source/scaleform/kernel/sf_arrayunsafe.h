#pragma once

namespace Scaleform { template <class T, class U> class ArrayUnsafeBase; template <class T, int U> class ArrayUnsafe; template <class T, int U> class ArrayUnsafeLH_POD; template <class T, int U> class ArrayUnsafePOD; template <class T, int U> struct AllocatorGH; template <class T, int U> struct AllocatorGH_POD; template <class T, int U> struct AllocatorLH_POD; }

namespace Scaleform {

template <class T, class U>
class ArrayUnsafeBase {
public:
    typedef Scaleform::ArrayUnsafeBase<T, U> SelfType;
    typedef T ValueType;
    typedef U AllocatorType;
    ~ArrayUnsafeBase();
    ArrayUnsafeBase(const Scaleform::ArrayUnsafeBase<T, U> &);
    ArrayUnsafeBase(unsigned __int64);
    ArrayUnsafeBase();
    void Clear();
    void ClearAndRelease();
    void CutAt(unsigned __int64);
    void Reserve(unsigned __int64, unsigned __int64);
    unsigned __int64 GetCapacity() const;
    unsigned __int64 GetNumBytes() const;
    void Resize(unsigned __int64, unsigned __int64);
    void Zero();
    void PushBack(const T &);
    void InsertAt(unsigned __int64, const T &);
    void RemoveAt(unsigned __int64);
    unsigned __int64 GetSize() const;
    const Scaleform::ArrayUnsafeBase<T, U> & operator=(const Scaleform::ArrayUnsafeBase<T, U> &);
    T & operator[](unsigned __int64);
    const T & operator[](unsigned __int64) const;
    T & At(unsigned __int64);
    const T & At(unsigned __int64) const;
    T ValueAt(unsigned __int64) const;
    T * GetDataPtr();
    const T * GetDataPtr() const;
private:
    T * Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int U>
class ArrayUnsafePOD : public Scaleform::ArrayUnsafeBase<T, Scaleform::AllocatorGH_POD<T, 2> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorGH_POD<T, 2> AllocatorType;
    typedef Scaleform::ArrayUnsafeBase<T, Scaleform::AllocatorGH_POD<T, 2> > BaseType;
    typedef Scaleform::ArrayUnsafePOD<T, 2> SelfType;
    ArrayUnsafePOD(const Scaleform::ArrayUnsafePOD<T, 2> &);
    ArrayUnsafePOD(unsigned __int64);
    ArrayUnsafePOD();
    const Scaleform::ArrayUnsafePOD<T, 2> & operator=(const Scaleform::ArrayUnsafePOD<T, 2> &);
};

template <class T, int U>
class ArrayUnsafe : public Scaleform::ArrayUnsafeBase<T, Scaleform::AllocatorGH<T, 2> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorGH<T, 2> AllocatorType;
    typedef Scaleform::ArrayUnsafeBase<T, Scaleform::AllocatorGH<T, 2> > BaseType;
    typedef Scaleform::ArrayUnsafe<T, 2> SelfType;
    ArrayUnsafe(const Scaleform::ArrayUnsafe<T, 2> &);
    ArrayUnsafe(unsigned __int64);
    ArrayUnsafe();
    const Scaleform::ArrayUnsafe<T, 2> & operator=(const Scaleform::ArrayUnsafe<T, 2> &);
};

template <class T, int U>
class ArrayUnsafeLH_POD : public Scaleform::ArrayUnsafeBase<T, Scaleform::AllocatorLH_POD<T, U> > {
public:
    typedef T ValueType;
    typedef Scaleform::AllocatorLH_POD<T, U> AllocatorType;
    typedef Scaleform::ArrayUnsafeBase<T, Scaleform::AllocatorLH_POD<T, U> > BaseType;
    typedef Scaleform::ArrayUnsafeLH_POD<T, U> SelfType;
    ArrayUnsafeLH_POD(const Scaleform::ArrayUnsafeLH_POD<T, U> &);
    ArrayUnsafeLH_POD(unsigned __int64);
    ArrayUnsafeLH_POD();
    const Scaleform::ArrayUnsafeLH_POD<T, U> & operator=(const Scaleform::ArrayUnsafeLH_POD<T, U> &);
};

}  // namespace Scaleform
