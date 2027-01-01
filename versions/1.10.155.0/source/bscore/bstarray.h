#pragma once

class BSTArrayHeapAllocator;
template <class T, class U> class BSTArray;
template <class T> class BSTArrayConstIterator;
template <class T> class BSTArrayIterator;
template <class T> struct BSTArrayAllocatorFunctor;

class BSTArrayBase {
public:
    struct IAllocatorFunctor {
        virtual bool Allocate(unsigned int, unsigned int) const = 0;
        virtual bool Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const = 0;
        virtual void Deallocate() const = 0;
        virtual ~IAllocatorFunctor();
    };
    BSTArrayBase();
    unsigned int QSize() const;
    bool QEmpty() const;
    void MoveItems(void * apBuffer, unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount, unsigned int auiElemSize);
    bool InitialReserve(const BSTArrayBase::IAllocatorFunctor & arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
    unsigned int AddUninitialized(const BSTArrayBase::IAllocatorFunctor & arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize);
    bool InsertUninitialized(const BSTArrayBase::IAllocatorFunctor & arFunctor, void * apBuffer, unsigned int auiAllocSize, unsigned int auiIndex, unsigned int auiElemSize);
    bool SetAllocSize(const BSTArrayBase::IAllocatorFunctor & arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize, unsigned int auiElemSize);
    unsigned int QHighwaterUsage() const;
    void UpdateHighwaterHistogram(unsigned int, unsigned int *) const;
protected:
    ~BSTArrayBase();
    unsigned int iSize;  // 0x0
};

template <class T, class U>
class BSTArray : protected U, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    typedef BSTArrayConstIterator<T> ConstIterator;
    typedef U AllocatorType;
    typedef BSTArrayAllocatorFunctor<U> AllocatorFunctorType;
    typedef T value_type;
    BSTArray(const BSTArray<T, U> & aiReserveSize);
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize);
    BSTArray(unsigned int aiReserveSize);
    BSTArray();
    ~BSTArray();
    void Swap(unsigned int aiIndex1, unsigned int aiIndex2);
    void Swap(BSTArray<T, U> & other);
    BSTArrayIterator<T> begin();
    BSTArrayConstIterator<T> begin() const;
    BSTArrayIterator<T> end();
    BSTArrayConstIterator<T> end() const;
    BSTArrayIterator<T> RBegin();
    BSTArrayConstIterator<T> RBegin() const;
    BSTArrayIterator<T> REnd();
    BSTArrayConstIterator<T> REnd() const;
    bool SetSize(unsigned int aiNewSize);
    unsigned int QAllocSize() const;
    bool SetAllocSize(unsigned int aiAllocSize);
    const T & operator[](unsigned int aiIndex) const;
    T & operator[](unsigned int aiIndex);
    const T & GetAt(BSTArrayConstIterator<T> aiIndex) const;
    const T & GetAt(unsigned int aiIndex) const;
    void SetAt(BSTArrayIterator<T> aiIndex, const T & aValue);
    void SetAt(unsigned int aiIndex, const T & aValue);
    void SetFirst(const T & aValue);
    T & GetFirst();
    const T & GetFirst() const;
    void SetLast(const T & aValue);
    T & GetLast();
    const T & GetLast() const;
    unsigned int Add();
    unsigned int Add(T && aValue);
    unsigned int Add(const T & aValue);
    unsigned int AddN(const T & aValue, unsigned int aiHowMany);
    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aiIndex);
    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aiIndex, T && aValue);
    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aiIndex, const T & aValue);
    bool Insert(unsigned int aiIndex);
    bool Insert(unsigned int aiIndex, T && aValue);
    bool Insert(unsigned int aiIndex, const T & aValue);
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
    BSTArrayIterator<T> RRemoveAt(BSTArrayIterator<T> aWhere);
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
    void RemoveFirst();
    void RemoveLast();
    void Clear(bool abFreeMemory);
private:
    const BSTArray<T, U> & operator=(const BSTArray<T, U> &);
    unsigned int AddUninitialized();
    bool InsertUninitialized(unsigned int aiIndex);
    unsigned int GetIndex(BSTArrayIterator<T> aWhere);
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
    void ConstructItems(unsigned int, unsigned int, T &);
    void ConstructItems(unsigned int, unsigned int, const T &);
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
    void MoveItems(unsigned int aiDestIndex, unsigned int aiSrcIndex, unsigned int aiCount);
    bool InitialReserve(unsigned int aiReserveSize);
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

template <class T>
struct BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
private:
    BSTArrayAllocatorFunctor(const BSTArrayAllocatorFunctor<T> & apAllocator);
public:
    BSTArrayAllocatorFunctor(T * apAllocator);
    virtual ~BSTArrayAllocatorFunctor();
    virtual bool Allocate(unsigned int auiSize, unsigned int auiElemSize) const;
    virtual bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize) const;
    virtual void Deallocate() const;
private:
    const BSTArrayAllocatorFunctor<T> & operator=(const BSTArrayAllocatorFunctor<T> &);
    T * pAllocator;
};

class BSTArrayHeapAllocator {
public:
    typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> AllocatorFunctorType;
    BSTArrayHeapAllocator();
    unsigned int QAllocSize() const;
    bool Allocate(unsigned int aiMinNewSize, unsigned int aiElemSize);
    bool Reallocate(unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount, unsigned int aiBackCopyCount, unsigned int aiElemSize);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
protected:
    ~BSTArrayHeapAllocator();
    void * pBuffer;  // 0x0
    unsigned int iAllocSize;  // 0x8
};

template <class T>
class BSTArrayConstIterator {
protected:
    BSTArrayConstIterator(const T * apCurrent);
public:
    BSTArrayConstIterator(const BSTArrayConstIterator<T> & apCurrent);
    BSTArrayConstIterator();
    ~BSTArrayConstIterator();
    const BSTArrayConstIterator<T> & operator=(const BSTArrayConstIterator<T> & aCIt);
    bool operator==(const BSTArrayConstIterator<T> & aCIt) const;
    bool operator!=(const BSTArrayConstIterator<T> & aCIt) const;
    const T & operator*() const;
    const T * operator->() const;
    BSTArrayConstIterator<T> & operator++();
    BSTArrayConstIterator<T> & operator--();
protected:
    const T * pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
    // TODO BSTArrayIterator: void BSTArrayIterator(DEPENDENT *)
public:
    BSTArrayIterator(const BSTArrayConstIterator<T> & apCurrent);
    BSTArrayIterator(const BSTArrayIterator<T> & apCurrent);
    BSTArrayIterator();
    ~BSTArrayIterator();
    const BSTArrayIterator<T> & operator=(const BSTArrayConstIterator<T> & aIt);
    const BSTArrayIterator<T> & operator=(const BSTArrayIterator<T> & aIt);
    // TODO operator*: DEPENDENT & operator*()
    // TODO operator->: DEPENDENT * operator->()
    BSTArrayIterator<T> & operator++();
    BSTArrayIterator<T> & operator--();
};
