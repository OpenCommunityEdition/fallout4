#pragma once
#include "bscore/bscoretypes.h"

template <class T, class U, class V> struct BSTHashMapTraits;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTHashMapBase;

template <class T, class U, class V>
struct BSTHashMapTraits {
    typedef T KeyType;
    typedef U ValueType;
    typedef V MapType;
};

template <class T>
class BSTHashMapBase : public T, private T::MapType {
public:
    template <class U>
    struct CopyKV {
        typedef BSTHashMapBase<U> TargetType;
    private:
        CopyKV(const typename BSTHashMapBase<T>::CopyKV<U> & apTarget);
        CopyKV();
    public:
        CopyKV(BSTHashMapBase<U> * apTarget);
        BSContainer::ForEachResult operator()(const typename T::KeyType & aKey, const typename T::ValueType & aValue) const;
    private:
        const typename BSTHashMapBase<T>::CopyKV<U> & operator=(const typename BSTHashMapBase<T>::CopyKV<U> &);
        BSTHashMapBase<U> * pTarget;
    };
    typedef typename T::KeyType KT;
    typedef typename T::ValueType VT;
    typedef typename T::MapType MapType;
    // TODO typedef DEPENDENT Iterator
    // TODO typedef DEPENDENT ConstIterator
    BSTHashMapBase(const BSTHashMapBase<T> & auiBaseSize);
    BSTHashMapBase(unsigned int auiBaseSize);
    BSTHashMapBase();
    ~BSTHashMapBase();
    void Reserve(unsigned int auiExpectedTotalEntries);
private:
    const BSTHashMapBase<T> & operator=(const BSTHashMapBase<T> &);
public:
    bool SetAt(const typename T::KeyType & aKey, const typename T::ValueType & aValue, typename T::ValueType & arPreviousValue);
    bool SetAt(const typename T::KeyType & aKey, const typename T::ValueType & aValue);
    bool SetAtIfNotPresent(const typename T::KeyType & aKey, const typename T::ValueType & aValue, typename T::ValueType & arPreviousValue);
    bool SetAtIfNotPresent(const typename T::KeyType & aKey, const typename T::ValueType & aValue);
    // TODO GetAt: void GetAt(const DEPENDENT &, typename T::KeyType &, typename T::ValueType &)
    bool GetAt(const typename T::KeyType & aKey, typename T::ValueType & aValue) const;
    bool QContainsKey(const typename T::KeyType & aKey) const;
    // TODO RemoveAt: DEPENDENT RemoveAt(const DEPENDENT &)
    bool RemoveAt(const typename T::KeyType & aKey, typename T::ValueType & aValue);
    bool Remove(const typename T::KeyType & aKey);
    void Clear(bool abFreeMemory);
    unsigned int QSize() const;
    unsigned int QAllocSize() const;
    // TODO Begin: DEPENDENT Begin()
    // TODO Begin: DEPENDENT Begin()
    // TODO begin: DEPENDENT begin()
    // TODO begin: DEPENDENT begin()
    // TODO End: DEPENDENT End()
    // TODO End: DEPENDENT End()
    // TODO end: DEPENDENT end()
    // TODO end: DEPENDENT end()
    // TODO Find: DEPENDENT Find(const typename T::KeyType &)
    // TODO Find: DEPENDENT Find(const typename T::KeyType &)
    // TODO GetValue: void GetValue(const DEPENDENT &, typename T::ValueType &)
    // TODO GetKey: void GetKey(const DEPENDENT &, typename T::KeyType &)
    // TODO SetValue: void SetValue(const DEPENDENT &, const typename T::ValueType &)
    void Swap(BSTHashMapBase<T> & arOther);
};

template <class T, class U, template <class, class> class V>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<T, U, V<T, U> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<T, U, V<T, U> > > BaseType;
    BSTHashMap(const BSTHashMap<T, U, BSTDefaultScatterTable> & auiBaseSize);
    BSTHashMap(unsigned int auiBaseSize);
    BSTHashMap();
    ~BSTHashMap();
private:
    const BSTHashMap<T, U, BSTDefaultScatterTable> & operator=(const BSTHashMap<T, U, BSTDefaultScatterTable> &);
};
