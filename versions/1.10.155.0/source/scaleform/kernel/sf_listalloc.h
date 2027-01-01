#pragma once

namespace Scaleform { template <class T, int U, class V> class ListAllocBase; template <class T, int U, int V> class ListAllocDH; template <class T, int U, int V> class ListAllocLH; template <class T, int U, int V> class ListAllocLH_POD; template <class T, int U> struct AllocatorDH; template <class T, int U> struct AllocatorLH; template <class T, int U> struct AllocatorLH_POD; }

namespace Scaleform {

template <class T, int U, class V>
class ListAllocBase {
public:
    struct PageType {
        T Data[U];
        typename Scaleform::ListAllocBase<T, U, V>::PageType * pNext;
    };
    struct NodeType {
        typename Scaleform::ListAllocBase<T, U, V>::NodeType * pNext;
    };
    typedef T ValueType;
    typedef V AllocatorType;
    typedef Scaleform::ListAllocBase<T, U, V> SelfType;
private:
    ListAllocBase(const Scaleform::ListAllocBase<T, U, V> &);
public:
    ListAllocBase();
protected:
    ListAllocBase(void *);
public:
    ~ListAllocBase();
    void ClearAndRelease();
    unsigned __int64 GetNumBytes() const;
    T * Alloc(const T &);
    T * Alloc();
    void Free(T *);
private:
    const Scaleform::ListAllocBase<T, U, V> & operator=(Scaleform::ListAllocBase<T, U, V> &);
    T * allocate();
    void freeMem();
    typename Scaleform::ListAllocBase<T, U, V>::PageType * FirstPage;
    typename Scaleform::ListAllocBase<T, U, V>::PageType * LastPage;
    unsigned int NumElementsInPage;
    typename Scaleform::ListAllocBase<T, U, V>::NodeType * FirstEmptySlot;
    void * pHeapOrPtr;
};

template <class T, int U, int V>
class ListAllocLH_POD : public Scaleform::ListAllocBase<T, 127, Scaleform::AllocatorLH_POD<T, V> > {
public:
    typedef Scaleform::ListAllocLH_POD<T, 127, V> SelfType;
    typedef T ValueType;
    typedef Scaleform::AllocatorLH_POD<T, V> AllocatorType;
};

template <class T, int U, int V>
class ListAllocLH : public Scaleform::ListAllocBase<T, 127, Scaleform::AllocatorLH<T, 2> > {
public:
    typedef Scaleform::ListAllocLH<T, 127, 2> SelfType;
    typedef T ValueType;
    typedef Scaleform::AllocatorLH<T, 2> AllocatorType;
};

template <class T, int U, int V>
class ListAllocDH : public Scaleform::ListAllocBase<T, U, Scaleform::AllocatorDH<T, V> > {
public:
    typedef Scaleform::ListAllocDH<T, U, V> SelfType;
    typedef T ValueType;
    typedef Scaleform::AllocatorDH<T, V> AllocatorType;
    // TODO ListAllocDH: DEPENDENT ListAllocDH(DEPENDENT *)
};

}  // namespace Scaleform
