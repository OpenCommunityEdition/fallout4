#pragma once
#include "bscore/bscoretypes.h"

template <class T, class U, template <class, class> class V, template <class> class W, template <class> class X, int Y> class BSTScatterTable;
template <class T, class U, template <class> class V> struct BSTSetTraits;
template <class T, class U> struct BSTSetKeyValuePolicy;
template <class T> class BSTSetBase;
template <class T> struct BSTScatterTableHeapAllocator;

template <class T, class U>
struct BSTSetKeyValuePolicy {
    typedef const T & KeyArgType;
    typedef const T & KeyRetType;
    typedef const T & ValueArgType;
    typedef const T & ValueRetType;
    BSTSetKeyValuePolicy(const BSTSetKeyValuePolicy<T, T> & arKey);
    BSTSetKeyValuePolicy(const T &, const T &);
    ~BSTSetKeyValuePolicy();
    const T & QKey() const;
    const T & QValue() const;
    void SetValue(const T &);
    void Set(const BSTSetKeyValuePolicy<T, T> &);
    void Set(const T &, const T &);
private:
    T Item;
};

template <class T, class U, template <class> class V>
struct BSTSetTraits {
    typedef T ElemType;
    typedef BSTScatterTable<T, T, BSTSetKeyValuePolicy, U, BSTScatterTableHeapAllocator, 8> MapType;
};

template <class T>
class BSTSetBase : public T, protected T::MapType {
public:
    template <class U>
    class SetForEachShimFunctor {
        SetForEachShimFunctor(const typename BSTSetBase<T>::SetForEachShimFunctor<U> & arFunctor);
        // TODO SetForEachShimFunctor: void SetForEachShimFunctor(DEPENDENT &)
    public:
        BSContainer::ForEachResult operator()(const typename T::ElemType &, const typename T::ElemType &);
    private:
        typename BSTSetBase<T>::SetForEachShimFunctor<U> & operator=(const typename BSTSetBase<T>::SetForEachShimFunctor<U> &);
        // TODO rFunctor: its type differs between instantiations, such as ?
    };
    template <class U>
    class SetForEachConstShimFunctor {
        SetForEachConstShimFunctor(const typename BSTSetBase<T>::SetForEachConstShimFunctor<U> & arFunctor);
    public:
        SetForEachConstShimFunctor(const U & arFunctor);
        BSContainer::ForEachResult operator()(const typename T::ElemType &, const typename T::ElemType &) const;
    private:
        typename BSTSetBase<T>::SetForEachConstShimFunctor<U> & operator=(const typename BSTSetBase<T>::SetForEachConstShimFunctor<U> &);
        const U & rFunctor;
    };
    template <class U>
    struct CopyValues {
        typedef BSTSetBase<T> TargetType;
    private:
        CopyValues(const typename BSTSetBase<T>::CopyValues<T> & arTarget);
        CopyValues();
    public:
        CopyValues(BSTSetBase<T> & arTarget);
        BSContainer::ForEachResult operator()(const typename T::ElemType & aValue) const;
    private:
        const typename BSTSetBase<T>::CopyValues<T> & operator=(const typename BSTSetBase<T>::CopyValues<T> &);
        BSTSetBase<T> & rTarget;
    };
    typedef typename T::MapType BaseType;
    typedef typename T::ElemType ElemType;
    BSTSetBase(const BSTSetBase<T> & auiSize);
    BSTSetBase(unsigned int auiSize);
    BSTSetBase();
    ~BSTSetBase();
    bool GetIsElement(const typename T::ElemType & arElem) const;
    bool AddElement(const typename T::ElemType & arElem);
    bool AddElementUnique(const typename T::ElemType & arElem);
    bool RemoveElement(const typename T::ElemType & arElem);
    void Clear(bool abFreeMemory);
    unsigned int QSize() const;
    void Swap(BSTSetBase<T> & arOther);
private:
    const BSTSetBase<T> & operator=(const BSTSetBase<T> &);
};

template <class T, class U>
class BSTSet : public BSTSetBase<BSTSetTraits<T, U, BSTScatterTableHeapAllocator> > {
public:
    typedef BSTSetBase<BSTSetTraits<T, U, BSTScatterTableHeapAllocator> > BaseType;
    BSTSet(unsigned int auiSize);
    BSTSet();
};
