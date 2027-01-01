#pragma once

template <class T, class U, template <class, class> class V, class W, class X, int Y> struct BSTScatterTableTraits;
template <class T, class U, template <class, class> class V> struct BSTScatterTableEntry;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T> class BSTScatterTableBase;
template <class T> class BSTScatterTableKernel;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTScatterTableHeapAllocator;

template <class T, class U, template <class, class> class V>
struct BSTScatterTableEntry : protected V<T, U> {
    typedef const T & KeyArgType;
    typedef const T & KeyRetType;
    typedef const U & ValueArgType;
    typedef const U & ValueRetType;
private:
    BSTScatterTableEntry();
public:
    BSTScatterTableEntry(const BSTScatterTableEntry<T, U, V> &);
    BSTScatterTableEntry(BSTScatterTableEntry<T, U, V> * apNext, const T & aKey, const U & aValue);
    ~BSTScatterTableEntry();
    const BSTScatterTableEntry<T, U, V> & operator=(const BSTScatterTableEntry<T, U, V> & aRhs);
    const T & QKey() const;
    const U & QValue() const;
    void SetValue(const U & aValue);
    void Set(const T &, const U &, BSTScatterTableEntry<T, U, V> *);
    BSTScatterTableEntry<T, U, V> * pNext;
};

template <class T, class U, template <class, class> class V, class W, class X, int Y>
struct BSTScatterTableTraits {
    typedef T KeyType;
    typedef U ValueType;
    typedef BSTScatterTableEntry<T, U, V> EntryType;
    typedef W HashType;
    typedef X AllocType;
    static const bool bFreeMemoryOnClearC;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy {
private:
    BSTScatterTableDefaultHashPolicy(const BSTScatterTableDefaultHashPolicy<T> &);
public:
    BSTScatterTableDefaultHashPolicy();
    ~BSTScatterTableDefaultHashPolicy();
    // TODO Hash: unsigned int Hash(DEPENDENT)
    // TODO operator=: DEPENDENT & operator=(const BSTScatterTableDefaultHashPolicy<T> &)
};

template <class T>
class BSTScatterTableKernel : public T, public BSTScatterTableDefaultHashPolicy<typename T::KeyType> {
public:
    struct NoOpPreviousValueFunctor {
    };
    struct AlwaysMatchFunctor {
        bool operator()(const typename T::KeyType &, const typename T::ValueType &) const;
    };
    struct AlwaysMatchExtractValueFunctor {
    private:
        AlwaysMatchExtractValueFunctor(const typename BSTScatterTableKernel<T>::AlwaysMatchExtractValueFunctor & apValueStore);
        AlwaysMatchExtractValueFunctor();
    public:
        AlwaysMatchExtractValueFunctor(typename T::ValueType * apValueStore);
        // TODO operator(): bool operator()(const DEPENDENT &, const typename T::ValueType &)
    private:
        const typename BSTScatterTableKernel<T>::AlwaysMatchExtractValueFunctor & operator=(const typename BSTScatterTableKernel<T>::AlwaysMatchExtractValueFunctor &);
        typename T::ValueType * pValueStore;
    };
    typedef typename T::KeyType KT;
    typedef typename T::ValueType VT;
    typedef typename T::EntryType EntryType;
    typedef BSTScatterTableDefaultHashPolicy<typename T::KeyType> HashType;
    static void NoOpFunctor(const typename T::KeyType &, const typename T::ValueType &);
    static unsigned int RoundUp(unsigned int auiSize);
    static typename T::EntryType * QTerminatorAddr();
    static typename T::EntryType * GetOccupied(typename T::EntryType * apStart, const typename T::EntryType * apEnd);
    static void ConstructEntry(typename T::EntryType * apEntry, typename T::EntryType * apNext, const typename T::KeyType & aKey, const typename T::ValueType & aValue);
    static void DestructEntry(typename T::EntryType * apEntry);
    unsigned int HashToIndex(unsigned int auiHashValue) const;
    typename T::EntryType * HashToEntry(typename T::EntryType * apTable, unsigned int auiHashValue);
    const typename T::EntryType * HashToEntry(const typename T::EntryType * apTable, unsigned int auiHashValue) const;
    void SetTableCounters(unsigned int auiSize);
    typename T::EntryType * GetNewEntry(typename T::EntryType * apTable);
    const typename T::EntryType * GetAt(const typename T::EntryType * apTable, unsigned int aHashValue, const typename T::KeyType & aKey) const;
    typename T::EntryType * GetAt(typename T::EntryType * apTable, unsigned int aHashValue, const typename T::KeyType & aKey);
    bool QContainsKey(const typename T::EntryType * apTable, unsigned int auiHashValue, const typename T::KeyType & aKey) const;
    bool SetAt(typename T::EntryType * apTable, unsigned int auiHashValue, typename T::EntryType * apEntry);
    bool RemoveAt(typename T::EntryType * apTable, unsigned int auiHashValue, const typename T::KeyType & aKey, typename T::ValueType & aValue);
    bool Remove(typename T::EntryType * apTable, unsigned int auiHashValue, const typename T::KeyType & aKey);
    void InitializeTable(typename T::EntryType * apTable);
    BSTScatterTableKernel(unsigned int auiSize);
    BSTScatterTableKernel();
    void Swap(BSTScatterTableKernel<T> & arRhs);
protected:
    ~BSTScatterTableKernel();
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename T::EntryType * pTerminator;
};

template <class T>
class BSTScatterTableBase : protected BSTScatterTableKernel<T>, public T::AllocType {
public:
    struct ConstIterator {
    protected:
        ConstIterator(typename T::EntryType *, const typename T::EntryType *);
    public:
        ConstIterator(const typename BSTScatterTableBase<T>::ConstIterator & aRhs);
        ConstIterator();
        ~ConstIterator();
        const typename BSTScatterTableBase<T>::ConstIterator & operator=(const typename BSTScatterTableBase<T>::ConstIterator &);
        bool operator==(const typename BSTScatterTableBase<T>::ConstIterator & aRhs) const;
        bool operator!=(const typename BSTScatterTableBase<T>::ConstIterator & aRhs) const;
        const typename BSTScatterTableBase<T>::ConstIterator & operator++();
    protected:
        typename T::EntryType * pCurr;
        const typename T::EntryType * pEnd;
    };
    struct Iterator : public BSTScatterTableBase<T>::ConstIterator {
    protected:
        Iterator(BSTScatterTableEntry<typename T::KeyType, typename T::ValueType, BSTScatterTableDefaultKVStorage> *, const BSTScatterTableEntry<typename T::KeyType, typename T::ValueType, BSTScatterTableDefaultKVStorage> *);
    public:
        Iterator(const typename BSTScatterTableBase<T>::Iterator & aRhs);
        Iterator();
        const typename BSTScatterTableBase<T>::Iterator & operator=(const typename BSTScatterTableBase<T>::Iterator & aRhs);
        const typename BSTScatterTableBase<T>::Iterator & operator++();
    };
    typedef BSTScatterTableKernel<T> BaseType;
    typedef typename T::KeyType KT;
    typedef typename T::ValueType VT;
    typedef typename T::EntryType EntryType;
    typedef BSTScatterTableDefaultHashPolicy<typename T::KeyType> HashType;
    typedef typename T::AllocType AllocType;
private:
    void Rehash();
protected:
    BSTScatterTableBase(unsigned int auiSize);
    BSTScatterTableBase();
    ~BSTScatterTableBase();
    void ReserveImpl(unsigned int auiSize);
    bool SetAtImpl(const typename T::KeyType & aKey, const typename T::ValueType & aValue);
    bool SetAtIfNotPresentImpl(const typename T::KeyType & aKey, const typename T::ValueType & aValue);
    void GetAtImpl(const typename BSTScatterTableBase<T>::ConstIterator & aWhere, typename T::KeyType & aKey, typename T::ValueType & aValue) const;
    bool GetAtImpl(const typename T::KeyType & aKey, typename T::ValueType & aValue) const;
    bool QContainsKeyImpl(const typename T::KeyType & aKey) const;
    typename BSTScatterTableBase<T>::Iterator RemoveAtImpl(const typename BSTScatterTableBase<T>::Iterator & aWhere);
    bool RemoveAtImpl(const typename T::KeyType & aKey, typename T::ValueType & aValue);
    bool RemoveImpl(const typename T::KeyType & aKey);
    void ClearImpl(bool abFreeMemory);
    unsigned int QSizeImpl() const;
    unsigned int QAllocSizeImpl() const;
    typename BSTScatterTableBase<T>::ConstIterator FindImpl(const typename T::KeyType & aKey) const;
    typename BSTScatterTableBase<T>::Iterator FindImpl(const typename T::KeyType & aKey);
    typename BSTScatterTableBase<T>::Iterator BeginImpl();
    typename BSTScatterTableBase<T>::ConstIterator BeginImpl() const;
    typename BSTScatterTableBase<T>::Iterator EndImpl();
    typename BSTScatterTableBase<T>::ConstIterator EndImpl() const;
    void GetValueImpl(const typename BSTScatterTableBase<T>::ConstIterator & aWhere, typename T::ValueType & aValue) const;
    void GetKeyImpl(const typename BSTScatterTableBase<T>::ConstIterator & aWhere, typename T::KeyType & aKey) const;
    void SetValueImpl(const typename BSTScatterTableBase<T>::Iterator & aWhere, const typename T::ValueType & aValue);
    void SwapImpl(BSTScatterTableBase<T> & arOther);
private:
    typename T::EntryType * pTable;
};

template <class T, class U, template <class, class> class V, template <class> class W, template <class> class X, int Y>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<T, U, V, W<T>, X<BSTScatterTableEntry<T, U, V>>, 8> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<T, U, V, W<T>, X<BSTScatterTableEntry<T, U, V>>, 8> > BaseType;
protected:
    BSTScatterTable(unsigned int auiSize);
    BSTScatterTable();
};

template <class T, class U>
struct BSTScatterTableDefaultKVStorage {
    typedef const T & KeyArgType;
    typedef const T & KeyRetType;
    typedef const U & ValueArgType;
    typedef const U & ValueRetType;
    BSTScatterTableDefaultKVStorage(const BSTScatterTableDefaultKVStorage<T, U> &);
    BSTScatterTableDefaultKVStorage(const T & aKey, const U & aValue);
    const T & QKey() const;
    const U & QValue() const;
    void SetValue(const U & aValue);
    void Set(const BSTScatterTableDefaultKVStorage<T, U> & aRhs);
    void Set(const T & aKey, const U & aValue);
private:
    T Key;
    U Value;
};

template <class T>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator();
    ~BSTScatterTableHeapAllocator();
    T * Allocate(unsigned int auiCount) const;
    void Deallocate(T * apBlock) const;
    static const bool bAllocatorFreeMemoryOnClearC;
};

template <class T, class U>
struct BSTDefaultScatterTable : public BSTScatterTable<T, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {
    BSTDefaultScatterTable(unsigned int auiSize);
    BSTDefaultScatterTable();
};
