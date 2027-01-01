#pragma once
#include "scaleform/kernel/sf_allocator.h"

namespace Scaleform { template <class T, int U, int V, class W> class ArrayPagedBase; template <class T, int U, int V, int W> class ArrayPagedCC; template <class T, int U, int V, int W> class ArrayPagedLH_POD; template <class T, int U, int V, int W> class ArrayPagedPOD; template <class T, int U> struct AllocatorPagedCC; template <class T, int U> struct AllocatorPagedGH_POD; template <class T, int U> struct AllocatorPagedLH_POD; }

namespace Scaleform {

template <class T>
class ConstructorPagedPOD : public Scaleform::ConstructorPOD<T> {
public:
    static void ConstructArrayPaged(T **, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    static void DestructArrayPaged(T **, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

template <class T>
class ConstructorPagedMovCC : public Scaleform::ConstructorMov<T> {
public:
    const T & GetDefaultValue() const;
    // TODO ConstructArrayPaged: DEPENDENT ConstructArrayPaged(T **, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
    // TODO DestructArrayPaged: DEPENDENT DestructArrayPaged(T **, DEPENDENT, DEPENDENT, DEPENDENT, DEPENDENT)
};

template <class T, int U>
struct AllocatorPagedGH_POD : public Scaleform::AllocatorBaseGH<261>, public Scaleform::ConstructorPagedPOD<T> {
};

template <class T, int U>
struct AllocatorPagedLH_POD : public Scaleform::AllocatorBaseLH<U>, public Scaleform::ConstructorPagedPOD<T> {
};

template <class T, int U>
struct AllocatorPagedCC : public Scaleform::AllocatorBaseLH<U>, public Scaleform::ConstructorPagedMovCC<T> {
};

template <class T, int U, int V, class W>
class ArrayPagedBase : public W {
public:
    enum PageConsts {
        PageShift = 6,
        PageSize = 64,
        PageMask = 63,
    };
    typedef Scaleform::ArrayPagedBase<T, U, V, W> SelfType;
    typedef T ValueType;
    typedef W AllocatorType;
    ~ArrayPagedBase();
private:
    ArrayPagedBase(const Scaleform::ArrayPagedBase<T, U, V, W> &);
public:
    ArrayPagedBase();
    void ClearAndRelease();
    void Clear();
    void PushBack(const T &);
    bool PushBackSafe(const T &);
    void PopBack(unsigned __int64);
    void PopBack();
    T & PushDefault();
    T Pop();
    unsigned __int64 GetCapacity() const;
    unsigned __int64 GetNumBytes() const;
    void Reserve(unsigned __int64);
    void Resize(unsigned __int64);
    void CutAt(unsigned __int64);
    void InsertAt(unsigned __int64, const T &);
    void RemoveAt(unsigned __int64);
    unsigned __int64 GetSize() const;
    T & operator[](unsigned __int64);
    const T & operator[](unsigned __int64) const;
    T & At(unsigned __int64);
    const T & At(unsigned __int64) const;
    T ValueAt(unsigned __int64) const;
    T & Front();
    const T & Front() const;
    T & Back();
    const T & Back() const;
private:
    const Scaleform::ArrayPagedBase<T, U, V, W> & operator=(const Scaleform::ArrayPagedBase<T, U, V, W> &);
    void allocatePage(unsigned __int64);
    T * acquireDataPtr();
    bool allocatePageSafe(unsigned __int64);
    T * acquireDataPtrSafe();
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    T ** Pages;
};

template <class T, int U, int V, int W>
class ArrayPagedPOD : public Scaleform::ArrayPagedBase<T, 6, 64, Scaleform::AllocatorPagedGH_POD<T, 261> > {
public:
    typedef Scaleform::ArrayPagedPOD<T, 6, 64, 261> SelfType;
    typedef T ValueType;
    typedef Scaleform::AllocatorPagedGH_POD<T, 261> AllocatorType;
};

template <class T, int U, int V, int W>
class ArrayPagedLH_POD : public Scaleform::ArrayPagedBase<T, U, V, Scaleform::AllocatorPagedLH_POD<T, W> > {
public:
    typedef Scaleform::ArrayPagedLH_POD<T, U, V, W> SelfType;
    typedef T ValueType;
    typedef Scaleform::AllocatorPagedLH_POD<T, W> AllocatorType;
};

template <class T, int U, int V, int W>
class ArrayPagedCC : public Scaleform::ArrayPagedBase<T, U, V, Scaleform::AllocatorPagedCC<T, W> > {
public:
    typedef Scaleform::ArrayPagedCC<T, U, V, W> SelfType;
    typedef T ValueType;
    typedef Scaleform::AllocatorPagedCC<T, W> AllocatorType;
    // TODO ArrayPagedCC: DEPENDENT ArrayPagedCC(const T &)
    const T & GetDefaultValue() const;
private:
    T DefaultValue;
};

}  // namespace Scaleform
