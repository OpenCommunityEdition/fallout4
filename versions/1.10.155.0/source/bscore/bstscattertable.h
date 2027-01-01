#pragma once
#include <new>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/memorymanager.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTScatterTable.h"

// Beta counts the changes of a table, to find iterators that are used after one.
#ifdef F4_BETA
#define SCATTER_TABLE_DEBUG(...) __VA_ARGS__
#else
#define SCATTER_TABLE_DEBUG(...)
#endif

// A hash table whose entries are all in one array: the entries of a chain are linked, and a new one takes any free place. An entry whose
// pNext is null is free, the last of a chain has the terminator.

template <class K, class V, template <class, class> class StoragePolicy>
struct BSTScatterTableEntry : protected StoragePolicy<K, V> {
    typedef typename StoragePolicy<K, V>::KeyArgType KeyArgType;
    typedef typename StoragePolicy<K, V>::KeyRetType KeyRetType;
    typedef typename StoragePolicy<K, V>::ValueArgType ValueArgType;
    typedef typename StoragePolicy<K, V>::ValueRetType ValueRetType;

private:
    BSTScatterTableEntry();

public:
    BSTScatterTableEntry(const BSTScatterTableEntry &arRhs) : StoragePolicy<K, V>(arRhs), pNext(arRhs.pNext) {}
    BSTScatterTableEntry(BSTScatterTableEntry *apNext, KeyArgType aKey, ValueArgType aValue)
        : StoragePolicy<K, V>(aKey, aValue), pNext(apNext) {}
    ~BSTScatterTableEntry() { pNext = nullptr; }

    const BSTScatterTableEntry &operator=(const BSTScatterTableEntry &aRhs) {
        StoragePolicy<K, V>::Set(aRhs);
        pNext = aRhs.pNext;
        return *this;
    }

    KeyRetType QKey() const { return StoragePolicy<K, V>::QKey(); }
    ValueRetType QValue() const { return StoragePolicy<K, V>::QValue(); }
    void SetValue(ValueArgType aValue) { StoragePolicy<K, V>::SetValue(aValue); }
    void Set(KeyArgType aKey, ValueArgType aValue, BSTScatterTableEntry *apNext) {
        StoragePolicy<K, V>::Set(aKey, aValue);
        pNext = apNext;
    }

    BSTScatterTableEntry *pNext;
};

template <class Key, class Value, template <class, class> class StoragePolicy, class HashPolicy, class Allocator, int uiDefaultSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, StoragePolicy> EntryType;
    typedef HashPolicy HashType;
    typedef Allocator AllocType;
    enum { DefaultSize = uiDefaultSize };
    static const bool bFreeMemoryOnClearC = Allocator::bAllocatorFreeMemoryOnClearC;
};

// The operations on a table, without its memory.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashType {
public:
    enum { DefaultSize = Traits::DefaultSize };
    typedef typename Traits::KeyType KT;
    typedef typename Traits::ValueType VT;
    typedef typename Traits::EntryType EntryType;
    typedef typename Traits::HashType HashType;

    struct NoOpPreviousValueFunctor {
        void operator=(const VT &) {}
    };

    struct AlwaysMatchFunctor {
        bool operator()(const KT &, const VT &) const { return true; }
    };

    struct AlwaysMatchExtractValueFunctor {
    private:
        AlwaysMatchExtractValueFunctor(const AlwaysMatchExtractValueFunctor &arRhs);
        AlwaysMatchExtractValueFunctor();

    public:
        AlwaysMatchExtractValueFunctor(VT *apValueStore) : pValueStore(apValueStore) {}

        bool operator()(const KT &, const VT &aValue) const {
            *pValueStore = aValue;
            return true;
        }

    private:
        const AlwaysMatchExtractValueFunctor &operator=(const AlwaysMatchExtractValueFunctor &);
        VT *pValueStore;
    };

    static void NoOpFunctor(const KT &, const VT &) {}

    static unsigned int RoundUp(unsigned int auiSize) {
        unsigned int uiRoundedSize = 1;
        unsigned int uiShiftsLeft = 31;
        while (uiRoundedSize < auiSize && uiShiftsLeft--)
            uiRoundedSize <<= 1;
        BSASSERT(158, uiRoundedSize >= auiSize, "Size overflow");
        return uiRoundedSize;
    }

    static EntryType *QTerminatorAddr() {
        static unsigned char deadbeef[] = {0xDE, 0xAD, 0xBE, 0xEF};
        return reinterpret_cast<EntryType *>(deadbeef);
    }

    static EntryType *GetOccupied(EntryType *apStart, const EntryType *apEnd) {
        EntryType *pCurr = apStart;
        while (pCurr < apEnd ? !pCurr->pNext : false)
            ++pCurr;
        return pCurr;
    }

    static void ConstructEntry(EntryType *apEntry, EntryType *apNext, const KT &aKey, const VT &aValue) {
        new (apEntry) EntryType(apNext, aKey, aValue);
    }
    static void DestructEntry(EntryType *apEntry) { apEntry->~EntryType(); }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const EntryType *HashToEntry(const EntryType *apTable, unsigned int auiHashValue) const { return apTable + HashToIndex(auiHashValue); }
    EntryType *HashToEntry(EntryType *apTable, unsigned int auiHashValue) { return apTable + HashToIndex(auiHashValue); }

    void SetTableCounters(unsigned int auiSize) {
        BSASSERT(222, auiSize && !(auiSize & (auiSize - 1)), "Invalid table size");
        uiSize = auiSize;
        uiFree = auiSize;
        uiLastFree = auiSize;
    }

    EntryType *GetNewEntry(EntryType *apTable) {
        EntryType *pResult = nullptr;
        if (uiFree) {
            unsigned int uiMask = uiSize - 1;
            while (!pResult) {
                uiLastFree = (uiLastFree - 1) & uiMask;
                EntryType *pEntry = apTable + uiLastFree;
                if (!pEntry->pNext)
                    pResult = pEntry;
            }
            --uiFree;
        }
        return pResult;
    }

    EntryType *GetAt(EntryType *apTable, unsigned int aHashValue, const KT &aKey) {
        EntryType *pResult = nullptr;
        if (apTable) {
            EntryType *pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext) {
                do {
                    BSASSERT(277, pEntry->pNext == pTerminator || (pEntry->pNext >= apTable && static_cast<unsigned int>(pEntry->pNext - apTable) < uiSize),
                             "Scatter table has been trashed!");
                    if (pEntry->QKey() == aKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    const EntryType *GetAt(const EntryType *apTable, unsigned int aHashValue, const KT &aKey) const {
        const EntryType *pResult = nullptr;
        if (apTable) {
            const EntryType *pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext) {
                do {
                    BSASSERT(313, pEntry->pNext == pTerminator || (pEntry->pNext >= apTable && static_cast<unsigned int>(pEntry->pNext - apTable) < uiSize),
                             "Scatter table has been trashed!");
                    if (pEntry->QKey() == aKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class ValueStore>
    bool GetAt(const EntryType *apTable, unsigned int auiHashValue, const KT &aKey, ValueStore &aValue) const {
        const EntryType *pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool QContainsKey(const EntryType *apTable, unsigned int auiHashValue, const KT &aKey) const {
        return GetAt(apTable, auiHashValue, aKey) ? true : false;
    }

    // Moves an entry of another table to this one.
    bool SetAt(EntryType *apTable, unsigned int auiHashValue, EntryType *apEntry) {
        bool bResult = false;
        if (apTable) {
            EntryType *pHead = HashToEntry(apTable, auiHashValue);
            if (!pHead->pNext) {
                BSmemcpy(pHead, sizeof(EntryType), apEntry, sizeof(EntryType));
                pHead->pNext = pTerminator;
                --uiFree;
                bResult = true;
            } else {
                EntryType *pFree = GetNewEntry(apTable);
                BSASSERT(387, pFree, "Should not fail to allocate while re-hashing");
                EntryType *pColl = HashToEntry(apTable, Hash(pHead->QKey()));
                if (pHead == pColl) {
                    BSmemcpy(pFree, sizeof(EntryType), apEntry, sizeof(EntryType));
                    pFree->pNext = pHead->pNext;
                    pHead->pNext = pFree;
                } else {
                    // The entry here belongs to another chain: it makes room.
                    while (pColl->pNext != pHead)
                        pColl = pColl->pNext;
                    BSmemcpy(pFree, sizeof(EntryType), pHead, sizeof(EntryType));
                    pColl->pNext = pFree;
                    BSmemcpy(pHead, sizeof(EntryType), apEntry, sizeof(EntryType));
                    pHead->pNext = pTerminator;
                }
                bResult = true;
            }
            SCATTER_TABLE_DEBUG(++uiStamp;)
        }
        return bResult;
    }

    template <class PreviousValue>
    bool SetAt(EntryType *apTable, unsigned int auiHashValue, const KT &aKey, const VT &aValue, PreviousValue &arPreviousValueHandler) {
        bool bResult = false;
        if (apTable) {
            EntryType *pHead = HashToEntry(apTable, auiHashValue);
            if (!pHead->pNext) {
                ConstructEntry(pHead, pTerminator, aKey, aValue);
                --uiFree;
                bResult = true;
            } else {
                EntryType *pEntry = pHead;
                do {
                    BSASSERT(465, pEntry->pNext && (pEntry->pNext == pTerminator ||
                                                   (pEntry->pNext >= apTable && static_cast<unsigned int>(pEntry->pNext - apTable) < uiSize)),
                             "Scatter table has been trashed!");
                    if (pEntry->QKey() == aKey) {
                        arPreviousValueHandler = pEntry->QValue();
                        pEntry->SetValue(aValue);
                        bResult = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);

                if (!bResult) {
                    EntryType *pFree = GetNewEntry(apTable);
                    if (pFree) {
                        EntryType *pColl = HashToEntry(apTable, Hash(pHead->QKey()));
                        if (pHead == pColl) {
                            ConstructEntry(pFree, pHead->pNext, aKey, aValue);
                            pHead->pNext = pFree;
                        } else {
                            while (pColl->pNext != pHead)
                                pColl = pColl->pNext;
                            BSmemcpy(pFree, sizeof(EntryType), pHead, sizeof(EntryType));
                            pColl->pNext = pFree;
                            ConstructEntry(pHead, pTerminator, aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    // 1: added, -1: the key was already there, 0: the table is full
    template <class PreviousValue>
    int SetAtIfNotPresent(EntryType *apTable, unsigned int auiHashValue, const KT &aKey, const VT &aValue, PreviousValue &arPreviousValueHandler) {
        int iResult = 0;
        if (apTable) {
            EntryType *pHead = HashToEntry(apTable, auiHashValue);
            if (!pHead->pNext) {
                ConstructEntry(pHead, pTerminator, aKey, aValue);
                --uiFree;
                iResult = 1;
            } else {
                EntryType *pEntry = pHead;
                do {
                    BSASSERT(550, pEntry->pNext && (pEntry->pNext == pTerminator ||
                                                   (pEntry->pNext >= apTable && static_cast<unsigned int>(pEntry->pNext - apTable) < uiSize)),
                             "Scatter table has been trashed!");
                    if (pEntry->QKey() == aKey) {
                        arPreviousValueHandler = pEntry->QValue();
                        iResult = -1;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);

                if (!iResult) {
                    EntryType *pFree = GetNewEntry(apTable);
                    if (pFree) {
                        EntryType *pColl = HashToEntry(apTable, Hash(pHead->QKey()));
                        if (pHead == pColl) {
                            ConstructEntry(pFree, pHead->pNext, aKey, aValue);
                            pHead->pNext = pFree;
                        } else {
                            while (pColl->pNext != pHead)
                                pColl = pColl->pNext;
                            BSmemcpy(pFree, sizeof(EntryType), pHead, sizeof(EntryType));
                            pColl->pNext = pFree;
                            ConstructEntry(pHead, pTerminator, aKey, aValue);
                        }
                        iResult = 1;
                    }
                }
            }
        }
        return iResult;
    }

    template <class Functor>
    bool ConditionalRemoveAt(EntryType *apTable, unsigned int auiHashValue, const KT &aKey, Functor &arFunctor) {
        bool bResult = false;
        if (apTable) {
            EntryType *pEntry = HashToEntry(apTable, auiHashValue);
            if (pEntry->pNext) {
                EntryType *pPrev = nullptr;
                do {
                    BSASSERT(621, pEntry->pNext && (pEntry->pNext == pTerminator ||
                                                    (pEntry->pNext >= apTable && static_cast<unsigned int>(pEntry->pNext - apTable) < uiSize)),
                             "Scatter table has been trashed!");
                    if (pEntry->QKey() == aKey) {
                        bResult = arFunctor(pEntry->QKey(), pEntry->QValue());
                        if (bResult) {
                            EntryType *pFree = pEntry->pNext;
                            if (pFree == pTerminator) {
                                if (pPrev)
                                    pPrev->pNext = pTerminator;
                                DestructEntry(pEntry);
                            } else {
                                DestructEntry(pEntry);
                                BSmemcpy(pEntry, sizeof(EntryType), pFree, sizeof(EntryType));
                                pFree->pNext = nullptr;
                            }
                            ++uiFree;
                        } else {
                            pEntry = pTerminator;
                        }
                    } else {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bResult && pEntry != pTerminator);
            }
            SCATTER_TABLE_DEBUG(uiStamp += bResult;)
        }
        return bResult;
    }

    bool RemoveAt(EntryType *apTable, unsigned int auiHashValue, const KT &aKey, VT &aValue) {
        AlwaysMatchExtractValueFunctor Functor(&aValue);
        return ConditionalRemoveAt(apTable, auiHashValue, aKey, Functor);
    }

    bool Remove(EntryType *apTable, unsigned int auiHashValue, const KT &aKey) {
        AlwaysMatchFunctor Functor;
        return ConditionalRemoveAt(apTable, auiHashValue, aKey, Functor);
    }

    void InitializeTable(EntryType *apTable) {
        if (apTable) {
            for (unsigned int ui = uiSize; ui; --ui, ++apTable)
                apTable->pNext = nullptr;
        }
    }

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) SCATTER_TABLE_DEBUG(, uiStamp(0)) {}
    BSTScatterTableKernel(unsigned int auiSize)
        : uiSize(auiSize ? RoundUp(auiSize) : 0), uiFree(uiSize), uiLastFree(uiSize), pTerminator(QTerminatorAddr()) SCATTER_TABLE_DEBUG(, uiStamp(0)) {}

    void Swap(BSTScatterTableKernel &arRhs) {
        BSSwap(uiSize, arRhs.uiSize);
        BSSwap(uiFree, arRhs.uiFree);
        BSSwap(uiLastFree, arRhs.uiLastFree);
        BSSwap(pTerminator, arRhs.pTerminator);
    }

protected:
    ~BSTScatterTableKernel() {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType *pTerminator;
#ifdef F4_BETA
    unsigned int uiStamp;
#endif
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>, public Traits::AllocType {
public:
    typedef BSTScatterTableKernel<Traits> BaseType;
    typedef typename Traits::KeyType KT;
    typedef typename Traits::ValueType VT;
    typedef typename Traits::EntryType EntryType;
    typedef typename Traits::HashType HashType;
    typedef typename Traits::AllocType AllocType;
    typedef typename BaseType::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    struct ConstIterator {
        friend class BSTScatterTableBase<Traits>;

        ConstIterator() : pCurr(nullptr), pEnd(nullptr) SCATTER_TABLE_DEBUG(, uiStamp(0)) {}
        ConstIterator(const ConstIterator &aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) SCATTER_TABLE_DEBUG(, uiStamp(aRhs.uiStamp)) {}
        ~ConstIterator() {}

        const ConstIterator &operator=(const ConstIterator &aRhs) {
            pCurr = aRhs.pCurr;
            pEnd = aRhs.pEnd;
            SCATTER_TABLE_DEBUG(uiStamp = aRhs.uiStamp;)
            return *this;
        }

        bool operator==(const ConstIterator &aRhs) const { return pCurr == aRhs.pCurr; }
        bool operator!=(const ConstIterator &aRhs) const { return pCurr != aRhs.pCurr; }

        const ConstIterator &operator++() {
            do {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }

    protected:
        ConstIterator(EntryType *apCurr, const EntryType *apEnd SCATTER_TABLE_DEBUG(, unsigned int auiStamp))
            : pCurr(apCurr), pEnd(apEnd) SCATTER_TABLE_DEBUG(, uiStamp(auiStamp)) {}

        EntryType *pCurr;
        const EntryType *pEnd;
#ifdef F4_BETA
        unsigned int uiStamp;
#endif
    };

    struct Iterator : public ConstIterator {
        friend class BSTScatterTableBase<Traits>;

        Iterator() {}
        Iterator(const Iterator &aRhs) : ConstIterator(aRhs) {}

        const Iterator &operator=(const Iterator &aRhs) {
            ConstIterator::operator=(aRhs);
            return *this;
        }

        const Iterator &operator++() {
            ConstIterator::operator++();
            return *this;
        }

    protected:
        Iterator(EntryType *apCurr, const EntryType *apEnd SCATTER_TABLE_DEBUG(, unsigned int auiStamp))
            : ConstIterator(apCurr, apEnd SCATTER_TABLE_DEBUG(, auiStamp)) {}
    };

private:
    void Rehash() {
        EntryType *pOldTable = pTable;
        unsigned int uiOldSize = uiSize;
        BSASSERT(921, uiOldSize < 0x80000000, "Table size overflow");
        unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : DefaultSize;
        pTable = Allocate(uiNewSize);
        SetTableCounters(uiNewSize);
        InitializeTable(pTable);
        if (pOldTable) {
            EntryType *pEntry = pOldTable;
            for (unsigned int ui = uiOldSize; ui; ++pEntry) {
                --ui;
                if (pEntry->pNext) {
                    bool bSet = SetAt(pTable, Hash(pEntry->QKey()), pEntry);
                    BSASSERT(941, bSet, "Should not require a rehash while rehashing.");
                }
            }
            Deallocate(pOldTable);
        }
        SCATTER_TABLE_DEBUG(++uiStamp;)
    }

    template <class Functor>
    void KillTable(Functor &arFunctor, bool abFreeMemory) {
        if (pTable) {
            EntryType *pEntry = pTable;
            for (unsigned int ui = uiSize; ui; ++pEntry) {
                --ui;
                if (pEntry->pNext) {
                    arFunctor(pEntry->QKey(), pEntry->QValue());
                    DestructEntry(pEntry);
                }
            }
            if (abFreeMemory) {
                Deallocate(pTable);
                uiSize = 0;
                pTable = nullptr;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
        SCATTER_TABLE_DEBUG(++uiStamp;)
    }

protected:
    BSTScatterTableBase() : pTable(nullptr) {}
    BSTScatterTableBase(unsigned int auiSize) : BaseType(auiSize), pTable(auiSize ? Allocate(uiSize) : nullptr) {
        if (auiSize) {
            BSASSERT(1015, pTable, "Null table");
            InitializeTable(pTable);
        }
    }
    ~BSTScatterTableBase() { KillTable(NoOpFunctor, true); }

    void ReserveImpl(unsigned int auiSize) {
        if (auiSize && !pTable && !uiSize) {
            unsigned int uiNewSize = RoundUp(auiSize);
            pTable = Allocate(uiNewSize);
            if (pTable) {
                SetTableCounters(uiNewSize);
                InitializeTable(pTable);
            }
        }
    }

    template <class PreviousValue>
    bool SetAtImpl(const KT &aKey, const VT &aValue, PreviousValue &arPreviousValue) {
        unsigned int uiHashValue = Hash(aKey);
        bool bSet;
        while (!(bSet = SetAt(pTable, uiHashValue, aKey, aValue, arPreviousValue)))
            Rehash();
        return bSet;
    }

    bool SetAtImpl(const KT &aKey, const VT &aValue) {
        NoOpPreviousValueFunctor PreviousValue;
        return SetAtImpl(aKey, aValue, PreviousValue);
    }

    template <class PreviousValue>
    bool SetAtIfNotPresentImpl(const KT &aKey, const VT &aValue, PreviousValue &arPreviousValue) {
        unsigned int uiHashValue = Hash(aKey);
        int iResult;
        while ((iResult = SetAtIfNotPresent(pTable, uiHashValue, aKey, aValue, arPreviousValue)) == 0)
            Rehash();
        return iResult == 1;
    }

    bool SetAtIfNotPresentImpl(const KT &aKey, const VT &aValue) {
        NoOpPreviousValueFunctor PreviousValue;
        return SetAtIfNotPresentImpl(aKey, aValue, PreviousValue);
    }

    bool GetAtImpl(const KT &aKey, VT &aValue) const { return GetAt(pTable, Hash(aKey), aKey, aValue); }
    bool QContainsKeyImpl(const KT &aKey) const { return QContainsKey(pTable, Hash(aKey), aKey); }
    bool RemoveAtImpl(const KT &aKey, VT &aValue) { return RemoveAt(pTable, Hash(aKey), aKey, aValue); }
    bool RemoveImpl(const KT &aKey) { return Remove(pTable, Hash(aKey), aKey); }

    template <class Functor>
    bool ConditionalRemoveAtImpl(const KT &aKey, Functor &arFunctor) {
        return ConditionalRemoveAt(pTable, Hash(aKey), aKey, arFunctor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(NoOpFunctor, abFreeMemory); }

    template <class Functor>
    void ConditionalRemoveImpl(const Functor &arFunctor) {
        Iterator Curr = BeginImpl();
        Iterator End = EndImpl();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (Curr != End && eResult == BSContainer::Continue) {
            bool bRemove = false;
            eResult = arFunctor(Curr.pCurr->QKey(), Curr.pCurr->QValue(), bRemove);
            if (bRemove)
                Curr = RemoveAtImpl(Curr);
            else
                ++Curr;
        }
    }

    template <class Functor>
    void ConditionalRemoveImpl(Functor &arFunctor) {
        Iterator Curr = BeginImpl();
        Iterator End = EndImpl();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (Curr != End && eResult == BSContainer::Continue) {
            bool bRemove = false;
            eResult = arFunctor(Curr.pCurr->QKey(), Curr.pCurr->QValue(), bRemove);
            if (bRemove)
                Curr = RemoveAtImpl(Curr);
            else
                ++Curr;
        }
    }

    template <class Functor>
    void ClearEachImpl(const Functor &arFunctor, bool abFreeMemory) {
        KillTable(const_cast<Functor &>(arFunctor), abFreeMemory);
    }

    template <class Functor>
    void ClearEachImpl(Functor &arFunctor, bool abFreeMemory) {
        KillTable(arFunctor, abFreeMemory);
    }

    unsigned int QSizeImpl() const { return uiSize - uiFree; }
    unsigned int QAllocSizeImpl() const { return uiSize; }

    Iterator FindImpl(const KT &aKey) {
        EntryType *pEntry = nullptr;
        const EntryType *pEnd = nullptr;
        if (pTable) {
            pEnd = pTable + uiSize;
            pEntry = GetAt(pTable, Hash(aKey), aKey);
            if (!pEntry)
                pEntry = const_cast<EntryType *>(pEnd);
        }
        return Iterator(pEntry, pEnd SCATTER_TABLE_DEBUG(, uiStamp));
    }

    ConstIterator FindImpl(const KT &aKey) const { return const_cast<BSTScatterTableBase *>(this)->FindImpl(aKey); }

    ConstIterator BeginImpl() const {
        EntryType *pBegin = nullptr;
        const EntryType *pEnd = nullptr;
        if (pTable) {
            pEnd = pTable + uiSize;
            pBegin = GetOccupied(pTable, pEnd);
        }
        return ConstIterator(pBegin, pEnd SCATTER_TABLE_DEBUG(, uiStamp));
    }

    Iterator BeginImpl() {
        EntryType *pBegin = nullptr;
        const EntryType *pEnd = nullptr;
        if (pTable) {
            pEnd = pTable + uiSize;
            pBegin = GetOccupied(pTable, pEnd);
        }
        return Iterator(pBegin, pEnd SCATTER_TABLE_DEBUG(, uiStamp));
    }

    ConstIterator EndImpl() const {
        EntryType *pEnd = pTable ? pTable + uiSize : nullptr;
        return ConstIterator(pEnd, pEnd SCATTER_TABLE_DEBUG(, uiStamp));
    }

    Iterator EndImpl() {
        EntryType *pEnd = pTable ? pTable + uiSize : nullptr;
        return Iterator(pEnd, pEnd SCATTER_TABLE_DEBUG(, uiStamp));
    }

    void GetValueImpl(const ConstIterator &aWhere, VT &aValue) const {
        BSASSERT(1370, pTable ? aWhere.pEnd == pTable + uiSize : aWhere.pEnd == nullptr, "Bad Table iterator end");
        if (aWhere.pCurr) {
            BSASSERT(1373, aWhere.pCurr >= pTable && aWhere.pCurr < pTable + uiSize, "Bad Table iterator curr");
            BSASSERT(1375, aWhere.uiStamp == uiStamp, "Accessing using stale iterator");
            aValue = aWhere.pCurr->QValue();
        }
    }

    void GetKeyImpl(const ConstIterator &aWhere, KT &aKey) const {
        BSASSERT(1388, pTable ? aWhere.pEnd == pTable + uiSize : aWhere.pEnd == nullptr, "Bad Table iterator end");
        if (aWhere.pCurr) {
            BSASSERT(1391, aWhere.pCurr >= pTable && aWhere.pCurr < pTable + uiSize, "Bad Table iterator curr");
            BSASSERT(1393, aWhere.uiStamp == uiStamp, "Accessing using stale iterator");
            aKey = aWhere.pCurr->QKey();
        }
    }

    void GetAtImpl(const ConstIterator &aWhere, KT &aKey, VT &aValue) const {
        BSASSERT(1407, pTable ? aWhere.pEnd == pTable + uiSize : aWhere.pEnd == nullptr, "Bad Table iterator end");
        if (aWhere.pCurr) {
            BSASSERT(1410, aWhere.pCurr >= pTable && aWhere.pCurr < pTable + uiSize, "Bad Table iterator curr");
            BSASSERT(1412, aWhere.uiStamp == uiStamp, "Accessing using stale iterator");
            aKey = aWhere.pCurr->QKey();
            aValue = aWhere.pCurr->QValue();
        }
    }

    void SetValueImpl(const Iterator &aWhere, const VT &aValue) {
        BSASSERT(1425, pTable ? aWhere.pEnd == pTable + uiSize : aWhere.pEnd == nullptr, "Bad Table iterator end");
        if (aWhere.pCurr) {
            BSASSERT(1428, aWhere.pCurr >= pTable && aWhere.pCurr < pTable + uiSize, "Bad Table iterator curr");
            BSASSERT(1430, aWhere.uiStamp == uiStamp, "Accessing using stale iterator");
            aWhere.pCurr->SetValue(aValue);
        }
    }

    // Returns the iterator to the next entry. The rest of a chain can move to the place of the removed entry.
    Iterator RemoveAtImpl(const Iterator &aWhere) {
        BSASSERT(1443, pTable ? aWhere.pEnd == pTable + uiSize : aWhere.pEnd == nullptr, "Bad Table iterator end");
        BSASSERT(1445, aWhere.uiStamp == uiStamp, "Accessing using stale iterator");
        EntryType *pCurr = aWhere.pCurr;
        if (pCurr) {
            BSASSERT(1451, pCurr >= pTable && pCurr < pTable + uiSize, "Bad Table iterator curr");
            EntryType *pFree = pCurr->pNext;
            if (pFree) {
                if (pFree == pTerminator) {
                    EntryType *pPrev = HashToEntry(pTable, Hash(pCurr->QKey()));
                    if (pPrev != pCurr) {
                        while (pPrev->pNext != pCurr)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = pTerminator;
                    }
                    pFree = pCurr;
                    ++pCurr;
                } else {
                    *pCurr = *pFree;
                    if (pFree < pCurr)
                        ++pCurr;
                }
                DestructEntry(pFree);
                ++uiFree;
            } else {
                BSASSERT(1487, false, "Removing an empty entry, map must have been modified while current iterator is active.");
            }
            pCurr = GetOccupied(pCurr, aWhere.pEnd);
            SCATTER_TABLE_DEBUG(++uiStamp;)
        }
        return Iterator(pCurr, aWhere.pEnd SCATTER_TABLE_DEBUG(, uiStamp));
    }

    template <class Functor>
    void ForEachImpl(const Functor &arFunctor) const {
        ConstIterator Curr = BeginImpl();
        ConstIterator End = EndImpl();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (Curr != End && eResult == BSContainer::Continue) {
            eResult = arFunctor(Curr.pCurr->QKey(), Curr.pCurr->QValue());
            ++Curr;
        }
    }

    template <class Functor>
    void ForEachImpl(Functor &arFunctor) const {
        ConstIterator Curr = BeginImpl();
        ConstIterator End = EndImpl();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (Curr != End && eResult == BSContainer::Continue) {
            eResult = arFunctor(Curr.pCurr->QKey(), Curr.pCurr->QValue());
            ++Curr;
        }
    }

    void SwapImpl(BSTScatterTableBase &arOther) {
        BaseType::Swap(arOther);
        BSSwap(pTable, arOther.pTable);
    }

private:
    EntryType *pTable;
};

template <class Key, class Value, template <class, class> class StoragePolicy, template <class> class HashPolicy,
          template <class> class Allocator, int uiDefaultSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, StoragePolicy, HashPolicy<Key>,
                                                                         Allocator<BSTScatterTableEntry<Key, Value, StoragePolicy> >, uiDefaultSize> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, StoragePolicy, HashPolicy<Key>,
                                                      Allocator<BSTScatterTableEntry<Key, Value, StoragePolicy> >, uiDefaultSize> > BaseType;

protected:
    BSTScatterTable() {}
    BSTScatterTable(unsigned int auiSize) : BaseType(auiSize) {}
};

template <class T, class U>
struct BSTScatterTableDefaultKVStorage {
    typedef const T &KeyArgType;
    typedef const T &KeyRetType;
    typedef const U &ValueArgType;
    typedef const U &ValueRetType;

    BSTScatterTableDefaultKVStorage(const BSTScatterTableDefaultKVStorage &aRhs) : Key(aRhs.Key), Value(aRhs.Value) {}
    BSTScatterTableDefaultKVStorage(KeyArgType aKey, ValueArgType aValue) : Key(aKey), Value(aValue) {}

    KeyRetType QKey() const { return Key; }
    ValueRetType QValue() const { return Value; }
    void SetValue(ValueArgType aValue) { Value = aValue; }

    void Set(KeyArgType aKey, ValueArgType aValue) {
        Key = aKey;
        Value = aValue;
    }
    void Set(const BSTScatterTableDefaultKVStorage &aRhs) { Set(aRhs.Key, aRhs.Value); }

private:
    T Key;
    U Value;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy {
    BSTScatterTableDefaultHashPolicy() {}
    ~BSTScatterTableDefaultHashPolicy() {}

    unsigned int Hash(const T &aKey) const { return BSCRC32::CRC(aKey, 0); }

private:
    BSTScatterTableDefaultHashPolicy(const BSTScatterTableDefaultHashPolicy &);
    BSTScatterTableDefaultHashPolicy &operator=(const BSTScatterTableDefaultHashPolicy &);
};

template <class T>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}
    ~BSTScatterTableHeapAllocator() {}

    T *Allocate(unsigned int auiCount) const { return static_cast<T *>(MemoryManager::Instance().Allocate(sizeof(T) * auiCount)); }
    void Deallocate(T *apBlock) const { MemoryManager::Instance().Deallocate(apBlock); }

    static const bool bAllocatorFreeMemoryOnClearC = true;
};

template <class T, class U>
struct BSTDefaultScatterTable
    : public BSTScatterTable<T, U, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {
    BSTDefaultScatterTable() {}
    BSTDefaultScatterTable(unsigned int auiSize) : BSTScatterTable(auiSize) {}
};
