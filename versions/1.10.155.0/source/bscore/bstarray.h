#pragma once
#include <new>
#include <utility>
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"

class BSTArrayHeapAllocator;
template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray;
template <class T> class BSTArrayConstIterator;
template <class T> class BSTArrayIterator;
template <class T, class Allocator, int iPageSize> class BSTObjectArena;

class BSTArrayBase {
public:
    struct IAllocatorFunctor {
        virtual bool Allocate(unsigned int auiSize, unsigned int auiElemSize) const = 0;
        virtual bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                                unsigned int auiBackCopyCount, unsigned int auiElemSize) const = 0;
        virtual void Deallocate() const = 0;
        virtual ~IAllocatorFunctor() {}
    };

    BSTArrayBase();

    unsigned int QSize() const { return iSize; }
    bool QEmpty() const { return iSize == 0; }

    void MoveItems(void *apBuffer, unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount, unsigned int auiElemSize);
    bool InitialReserve(const IAllocatorFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
    unsigned int AddUninitialized(const IAllocatorFunctor &arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize);
    bool InsertUninitialized(const IAllocatorFunctor &arFunctor, void *apBuffer, unsigned int auiAllocSize, unsigned int auiIndex,
                             unsigned int auiElemSize);
    bool SetAllocSize(const IAllocatorFunctor &arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize,
                      unsigned int auiElemSize);
    unsigned int QHighwaterUsage() const;
    void UpdateHighwaterHistogram(unsigned int, unsigned int *) const;

protected:
    ~BSTArrayBase();

    unsigned int iSize;
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase {
    template <class T2, class Allocator2> friend class BSTArray;

public:
    typedef BSTArrayIterator<T> Iterator;
    typedef BSTArrayConstIterator<T> ConstIterator;
    typedef Allocator AllocatorType;
    typedef typename Allocator::AllocatorFunctorType AllocatorFunctorType;
    typedef T value_type;

    BSTArray();
    BSTArray(unsigned int aiReserveSize);
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize);
    template <class P0> BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize, P0 aP0);
    BSTArray(const BSTArray<T, Allocator> &aCopy);
    template <class T2, class Allocator2> BSTArray(const BSTArray<T2, Allocator2> &aCopy);
    template <class T2, class Allocator2, int iPageSize> BSTArray(const BSTObjectArena<T2, Allocator2, iPageSize> &aCopy);
    ~BSTArray();

    template <class T2, class Allocator2> bool CopyTo(BSTArray<T2, Allocator2> &arDestArray) const;
    template <class T2, class Allocator2, int iPageSize> bool CopyTo(BSTObjectArena<T2, Allocator2, iPageSize> &arDestObjectArena) const;
    template <class T2, class Allocator2> bool AppendTo(BSTArray<T2, Allocator2> &arDestArray) const;
    template <class T2, class Allocator2, int iPageSize> bool AppendTo(BSTObjectArena<T2, Allocator2, iPageSize> &arDestObjectArena) const;
    template <class T2, class Allocator2> bool PrependTo(BSTArray<T2, Allocator2> &arDestArray) const;

    void Swap(unsigned int aiIndex1, unsigned int aiIndex2);

    void Swap(BSTArray<T, Allocator> &other) {
        BSSwap(iSize, other.iSize);
        BSSwap(this->iAllocSize, other.iAllocSize);
        BSSwap(this->pBuffer, other.pBuffer);
    }

    Iterator begin();
    ConstIterator begin() const;
    Iterator end();
    ConstIterator end() const;
    Iterator RBegin();
    ConstIterator RBegin() const;
    Iterator REnd();
    ConstIterator REnd() const;

    bool SetSize(unsigned int aiNewSize);
    unsigned int QAllocSize() const;
    bool SetAllocSize(unsigned int aiAllocSize);

    T &operator[](unsigned int aiIndex);
    const T &operator[](unsigned int aiIndex) const;
    const T &GetAt(unsigned int aiIndex) const;
    const T &GetAt(ConstIterator aWhere) const;
    void SetAt(unsigned int aiIndex, const T &aValue);
    void SetAt(Iterator aWhere, const T &aValue);
    void SetFirst(const T &aValue);
    const T &GetFirst() const;
    T &GetFirst();
    void SetLast(const T &aValue);
    const T &GetLast() const;
    T &GetLast();

    unsigned int Add(const T &aValue);
    unsigned int Add(T &&amValue);
    unsigned int Add();
    template <class P0> unsigned int Add(P0 aP0);
    template <class P0, class P1> unsigned int Add(P0 aP0, P1 aP1);
    template <class P0, class P1, class P2> unsigned int Add(P0 aP0, P1 aP1, P2 aP2);
    template <class P0, class P1, class P2, class P3> unsigned int Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3);
    template <class P0, class P1, class P2, class P3, class P4> unsigned int Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4);
    template <class P0, class P1, class P2, class P3, class P4, class P5>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4, P5 aP5);
    unsigned int AddN(const T &aValue, unsigned int aiHowMany);

    bool Insert(unsigned int aiIndex, const T &aValue);
    bool Insert(unsigned int aiIndex, T &&amValue);
    bool Insert(unsigned int aiIndex);
    template <class P0> bool Insert(unsigned int aiIndex, P0 aP0);
    template <class P0, class P1> bool Insert(unsigned int aiIndex, P0 aP0, P1 aP1);
    template <class P0, class P1, class P2> bool Insert(unsigned int aiIndex, P0 aP0, P1 aP1, P2 aP2);
    template <class P0, class P1, class P2, class P3> bool Insert(unsigned int aiIndex, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
    Iterator Insert(Iterator aWhere, const T &aValue);
    Iterator Insert(Iterator aWhere, T &&amValue);
    Iterator Insert(Iterator aWhere);
    template <class P0> Iterator Insert(Iterator aWhere, P0 aP0);

    void Remove(unsigned int aiIndex, unsigned int aiHowMany = 1);
    Iterator RemoveAt(Iterator aWhere);
    Iterator RRemoveAt(Iterator aWhere);
    Iterator RemoveFast(Iterator aWhere);
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany = 1);

    void RemoveFirst() { Remove(0, 1); }

    void RemoveLast();
    void Clear(bool abFreeMemory = false);

    // Calls a functor ForEachResult(item, bool &arbRemove) for the items until it returns Stop, and removes those it asks for.
    template <class Functor>
    void ConditionalRemove(const Functor &aFunctor, bool abRemoveFast = false) {
        Iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (curr != end() && eResult == BSContainer::Continue) {
            bool bRemove = false;
            eResult = aFunctor(*curr, bRemove);
            if (bRemove) {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            } else {
                ++curr;
            }
        }
    }

    template <class Functor>
    void ConditionalRemove(Functor &aFunctor, bool abRemoveFast = false) {
        Iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (curr != end() && eResult == BSContainer::Continue) {
            bool bRemove = false;
            eResult = aFunctor(*curr, bRemove);
            if (bRemove) {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            } else {
                ++curr;
            }
        }
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor &functor) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (T &item : *this) {
            result = functor(item);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor &functor) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (const T &item : *this) {
            result = functor(item);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor &functor) {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (T &item : *this) {
            result = functor(item);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor &functor) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (const T &item : *this) {
            result = functor(item);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReverse(Functor &arFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (int i = iSize - 1; i >= 0 && eresult == BSContainer::Continue; --i)
            eresult = arFunctor((*this)[i]);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReverse(Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (int i = iSize - 1; i >= 0 && eresult == BSContainer::Continue; --i)
            eresult = arFunctor((*this)[i]);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReverse(const Functor &arFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (int i = iSize - 1; i >= 0 && eresult == BSContainer::Continue; --i)
            eresult = arFunctor((*this)[i]);
        return eresult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEachReverse(const Functor &arFunctor) const {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (int i = iSize - 1; i >= 0 && eresult == BSContainer::Continue; --i)
            eresult = arFunctor((*this)[i]);
        return eresult;
    }

private:
    const BSTArray<T, Allocator> &operator=(const BSTArray<T, Allocator> &);

    unsigned int AddUninitialized();
    bool InsertUninitialized(unsigned int aiIndex);
    unsigned int GetIndex(Iterator aWhere);
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
    template <class P0> void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0);
    template <class P0, class P1> void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1);
    template <class P0, class P1, class P2> void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2);
    template <class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
    template <class P0, class P1, class P2, class P3, class P4>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4);
    template <class P0, class P1, class P2, class P3, class P4, class P5>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3, P4 aP4, P5 aP5);
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
    void MoveItems(unsigned int aiDestIndex, unsigned int aiSrcIndex, unsigned int aiCount);
    bool InitialReserve(unsigned int aiReserveSize);
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
private:
    BSTArrayAllocatorFunctor(const BSTArrayAllocatorFunctor<Allocator> &);

public:
    BSTArrayAllocatorFunctor(Allocator *apAllocator) : pAllocator(apAllocator) {}
    virtual ~BSTArrayAllocatorFunctor() {}

    virtual bool Allocate(unsigned int auiSize, unsigned int auiElemSize) const { return pAllocator->Allocate(auiSize, auiElemSize); }

    virtual bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                            unsigned int auiBackCopyCount, unsigned int auiElemSize) const {
        return pAllocator->Reallocate(auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize);
    }

    virtual void Deallocate() const { pAllocator->Deallocate(); }

private:
    const BSTArrayAllocatorFunctor<Allocator> &operator=(const BSTArrayAllocatorFunctor<Allocator> &);

    Allocator *pAllocator;
};

class BSTArrayHeapAllocator {
public:
    typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> AllocatorFunctorType;

    BSTArrayHeapAllocator();

    unsigned int QAllocSize() const { return iAllocSize; }
    bool Allocate(unsigned int aiMinNewSize, unsigned int aiElemSize);
    bool Reallocate(unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                    unsigned int aiBackCopyCount, unsigned int aiElemSize);
    void Deallocate();
    void *QBuffer();
    const void *QBuffer() const;

protected:
    ~BSTArrayHeapAllocator();

    void *pBuffer;
    unsigned int iAllocSize;
};

template <class T>
class BSTArrayConstIterator {
    template <class T2, class Allocator2> friend class BSTArray;

public:
    BSTArrayConstIterator();
    ~BSTArrayConstIterator();
    BSTArrayConstIterator(const BSTArrayConstIterator<T> &aIt);
    const BSTArrayConstIterator<T> &operator=(const BSTArrayConstIterator<T> &aCIt);
    bool operator==(const BSTArrayConstIterator<T> &aCIt) const;
    bool operator!=(const BSTArrayConstIterator<T> &aCIt) const;
    const T &operator*() const;
    const T *operator->() const;
    BSTArrayConstIterator<T> &operator++();
    BSTArrayConstIterator<T> &operator--();

protected:
    BSTArrayConstIterator(const T *apCurrent);

    const T *pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
    template <class T2, class Allocator2> friend class BSTArray;

public:
    BSTArrayIterator();
    ~BSTArrayIterator();
    BSTArrayIterator(const BSTArrayIterator<T> &aIt);
    BSTArrayIterator(const BSTArrayConstIterator<T> &aIt);
    const BSTArrayIterator<T> &operator=(const BSTArrayIterator<T> &aIt);
    const BSTArrayIterator<T> &operator=(const BSTArrayConstIterator<T> &aIt);
    T &operator*() const;
    T *operator->() const;
    BSTArrayIterator<T> &operator++();
    BSTArrayIterator<T> &operator--();

protected:
    BSTArrayIterator(T *apCurrent);
};

#include "bscore/bstarray.inl"
