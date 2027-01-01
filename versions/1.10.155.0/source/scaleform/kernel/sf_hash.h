#pragma once
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_alg.h"

namespace Scaleform {

// Hash functors: the value itself, and a hash of its bytes.
template <class C>
class IdentityHash {
public:
    UPInt operator()(const C &data) const { return (UPInt)data; }
};

template <class C>
class FixedSizeHash {
public:
    static UPInt SDBM_Hash(const void *data_in, UPInt size, UPInt seed = 5381) {
        const UByte *data = (const UByte *)data_in;
        UPInt h = seed;
        while (size > 0) {
            size--;
            h = h * 65599 + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C &data) const {
        const UByte *p = (const UByte *)&data;
        return SDBM_Hash(p, sizeof(C));
    }
};

// Entries of the table. NextInChain is the index of the next entry with the same hash, -1 at the end of a chain and -2 when empty.
template <class C, class HashF>
class HashsetEntry {
public:
    SPInt NextInChain;
    C Value;

    HashsetEntry() : NextInChain(-2) { }
    HashsetEntry(const HashsetEntry &e) : NextInChain(e.NextInChain), Value(e.Value) { }
    HashsetEntry(const C &key, SPInt next) : NextInChain(next), Value(key) { }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }

    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) { }

    void Clear() {
        Value.~C();
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

// An entry that keeps the hash of its value.
template <class C, class HashF>
class HashsetCachedEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;

    HashsetCachedEntry() : NextInChain(-2) { }
    HashsetCachedEntry(const HashsetCachedEntry &e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    HashsetCachedEntry(const C &key, SPInt next) : NextInChain(next), Value(key) { }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }

    UPInt GetCachedHash(UPInt) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }

    void Clear() {
        Value.~C();
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

// A set in an open table with chains. An entry whose natural place is taken by another chain moves that entry away, so that a chain
// always begins at its own index. The heap of the table comes with every call that can allocate.
template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, class Allocator = AllocatorGH<C>,
          class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase {
    enum { HashMinSize = 8 };

public:
    SF_MEMORY_REDEFINE_NEW(HashSetBase, 2)

    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    HashSetBase() : pTable(NULL) { }
    HashSetBase(int sizeHint) : pTable(NULL) { SetCapacity(this, sizeHint); }
    explicit HashSetBase(void *pheapAddr) : pTable(NULL) { SF_UNUSED(pheapAddr); }
    HashSetBase(void *pheapAddr, int sizeHint) : pTable(NULL) { SetCapacity(pheapAddr, sizeHint); }
    HashSetBase(const SelfType &src) : pTable(NULL) { Assign(this, src); }

    ~HashSetBase() {
        if (pTable) {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++) {
                Entry *e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = NULL;
        }
    }

    void Assign(void *pheapAddr, const SelfType &src) {
        Clear();
        if (src.IsEmpty() == false) {
            SetCapacity(pheapAddr, src.GetSize());
            for (ConstIterator it = src.Begin(); it != src.End(); ++it)
                Add(pheapAddr, *it);
        }
    }

    void Clear() {
        if (pTable) {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++) {
                Entry *e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = NULL;
        }
    }

    bool IsEmpty() const { return pTable == NULL || pTable->EntryCount == 0; }

    // Replaces the value that equals key, or adds it.
    template <class CRef>
    void Set(void *pheapAddr, const CRef &key) {
        UPInt hashValue = HashF()(key);
        SPInt index = (SPInt)-1;

        if (pTable != NULL)
            index = findIndexCore(key, hashValue & pTable->SizeMask);

        if (index >= 0)
            E(index).Value = key;
        else
            add(pheapAddr, key, hashValue);
    }

    // For keys that are known to be new.
    template <class CRef>
    inline void Add(void *pheapAddr, const CRef &key) {
        UPInt hashValue = HashF()(key);
        add(pheapAddr, key, hashValue);
    }

    template <class K>
    void RemoveAlt(const K &key) {
        if (pTable == NULL)
            return;

        UPInt hashValue = AltHashF()(key);
        SPInt index = hashValue & pTable->SizeMask;

        Entry *e = &E(index);

        // The chain of this hash does not exist.
        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (UPInt)index)
            return;

        SPInt naturalIndex = index;
        SPInt prevIndex = -1;

        while (e->GetCachedHash(pTable->SizeMask) != (UPInt)naturalIndex || !(e->Value == key)) {
            prevIndex = index;
            index = e->NextInChain;
            if (index == -1)
                return;
            e = &E(index);
        }

        if (naturalIndex == index) {
            // The head of a chain must stay at its place: move the next entry there.
            if (!e->IsEndOfChain()) {
                Entry *enext = &E(e->NextInChain);
                e->Clear();
                new (e) Entry(*enext);
                e = enext;
            }
        } else {
            E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        pTable->EntryCount--;
    }

    template <class CRef>
    void Remove(const CRef &key) {
        RemoveAlt(key);
    }

    template <class K>
    C *Get(const K &key) {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    template <class K>
    const C *Get(const K &key) const {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    template <class K>
    const C *GetAlt(const K &key) const {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    template <class K>
    C *GetAlt(const K &key) {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    template <class K>
    bool GetAlt(const K &key, C *pval) const {
        SPInt index = findIndexAlt(key);
        if (index >= 0) {
            if (pval)
                *pval = E(index).Value;
            return true;
        }
        return false;
    }

    UPInt GetSize() const { return pTable == NULL ? 0 : (UPInt)pTable->EntryCount; }

    // Keeps the table at most 80% full.
    void CheckExpand(void *pheapAddr) {
        if (pTable == NULL)
            setRawCapacity(pheapAddr, HashMinSize);
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            setRawCapacity(pheapAddr, (pTable->SizeMask + 1) * 2);
    }

    void Resize(void *pheapAddr, UPInt n) { SetCapacity(pheapAddr, n); }

    void SetCapacity(void *pheapAddr, UPInt newSize) {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    struct ConstIterator {
        const C &operator*() const { return pHash->E(Index).Value; }
        const C *operator->() const { return &pHash->E(Index).Value; }

        void operator++() {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator &it) const {
            if (IsEnd() && it.IsEnd())
                return true;
            return pHash == it.pHash && Index == it.Index;
        }
        bool operator!=(const ConstIterator &it) const { return !(*this == it); }

        bool IsEnd() const { return pHash == NULL || pHash->pTable == NULL || Index > (SPInt)pHash->pTable->SizeMask; }

        ConstIterator() : pHash(NULL), Index(0) { }
        ConstIterator(const SelfType *h, SPInt index) : pHash(h), Index(index) { }

        const SelfType *GetContainer() const { return pHash; }
        SPInt GetIndex() const { return Index; }

    protected:
        friend class HashSetBase<C, HashF, AltHashF, Allocator, Entry>;

        const SelfType *pHash;
        SPInt Index;
    };
    friend struct ConstIterator;

    struct Iterator : public ConstIterator {
        C &operator*() const { return const_cast<SelfType *>(this->pHash)->E(this->Index).Value; }
        C *operator->() const { return &const_cast<SelfType *>(this->pHash)->E(this->Index).Value; }

        Iterator() : ConstIterator(NULL, 0) { }
        Iterator(const SelfType *h, SPInt index) : ConstIterator(h, index) { }

        // Removes the element. The next ++ leads to the element after it.
        void Remove() { RemoveAlt(operator*()); }

        template <class K>
        void RemoveAlt(const K &key) {
            SelfType *phash = const_cast<SelfType *>(this->pHash);
            UPInt hashValue = AltHashF()(key);
            SPInt index = hashValue & phash->pTable->SizeMask;

            Entry *e = &phash->E(index);

            if (e->IsEmpty() || e->GetCachedHash(phash->pTable->SizeMask) != (UPInt)index)
                return;

            SPInt naturalIndex = index;
            SPInt prevIndex = -1;

            while (e->GetCachedHash(phash->pTable->SizeMask) != (UPInt)naturalIndex || !(e->Value == key)) {
                prevIndex = index;
                index = e->NextInChain;
                if (index == -1)
                    return;
                e = &phash->E(index);
            }

            if (index == (SPInt)this->Index) {
                if (naturalIndex == index) {
                    // The next entry of the chain comes here, so that ++ has to find it again.
                    if (!e->IsEndOfChain()) {
                        Entry *enext = &phash->E(e->NextInChain);
                        e->Clear();
                        new (e) Entry(*enext);
                        e = enext;
                        --this->Index;
                    }
                } else {
                    phash->E(prevIndex).NextInChain = e->NextInChain;
                }

                e->Clear();
                phash->pTable->EntryCount--;
            }
        }

    private:
        friend class HashSetBase<C, HashF, AltHashF, Allocator, Entry>;
    };
    friend struct Iterator;

    Iterator Begin() {
        if (pTable == 0)
            return Iterator(NULL, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }
    Iterator End() { return Iterator(NULL, 0); }

    ConstIterator Begin() const { return const_cast<SelfType *>(this)->Begin(); }
    ConstIterator End() const { return const_cast<SelfType *>(this)->End(); }

    template <class K>
    Iterator Find(const K &key) {
        SPInt index = findIndex(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(NULL, 0);
    }

    template <class K>
    Iterator FindAlt(const K &key) {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(NULL, 0);
    }

    template <class K>
    ConstIterator Find(const K &key) const {
        return const_cast<SelfType *>(this)->Find(key);
    }

    template <class K>
    ConstIterator FindAlt(const K &key) const {
        return const_cast<SelfType *>(this)->FindAlt(key);
    }

private:
    template <class K>
    SPInt findIndex(const K &key) const {
        if (pTable == NULL)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    SPInt findIndexAlt(const K &key) const {
        if (pTable == NULL)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    // hashValue is already an index of the table.
    template <class K>
    SPInt findIndexCore(const K &key, UPInt hashValue) const {
        UPInt index = hashValue;
        const Entry *e = &E(index);

        if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != index)
            return -1;

        while (1) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    template <class CRef>
    void add(void *pheapAddr, const CRef &key, UPInt hashValue) {
        CheckExpand(pheapAddr);
        hashValue &= pTable->SizeMask;

        pTable->EntryCount++;

        SPInt index = hashValue;
        Entry *naturalEntry = &(E(index));

        if (naturalEntry->IsEmpty()) {
            new (naturalEntry) Entry(key, -1);
        } else {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());

            Entry *blankEntry = &E(blankIndex);

            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index) {
                // The new value becomes the head of the chain.
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            } else {
                // An entry of another chain is here. Move it and link its chain to the new place.
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;) {
                    Entry *e = &E(collidedIndex);
                    if (e->NextInChain == index) {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }

                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }

        naturalEntry->SetCachedHash(hashValue);
    }

    Entry &E(UPInt index) { return *(((Entry *)(pTable + 1)) + index); }
    const Entry &E(UPInt index) const { return *(((Entry *)(pTable + 1)) + index); }

    // Moves everything to a table for newSize entries, rounded up to a power of 2.
    void setRawCapacity(void *pheapAddr, UPInt newSize) {
        if (newSize == 0) {
            Clear();
            return;
        }

        if (newSize < HashMinSize) {
            newSize = HashMinSize;
        } else {
            int bits = Alg::UpperBit(newSize - 1) + 1;
            newSize = UPInt(1) << bits;
        }

        SelfType newHash;
        newHash.pTable = (TableType *)Allocator::Alloc(pheapAddr, sizeof(TableType) + sizeof(Entry) * newSize, __FILE__, __LINE__);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;

        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;

        if (pTable) {
            for (i = 0, n = pTable->SizeMask; i <= n; i++) {
                Entry *e = &E(i);
                if (e->IsEmpty() == false) {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }
            Allocator::Free(pTable);
        }

        pTable = newHash.pTable;
        newHash.pTable = NULL;
    }

    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        // The entries follow.
    };
    TableType *pTable;
};

// A set whose table is in the heap that holds the set, or in the global heap.
template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, class Allocator = AllocatorGH<C>,
          class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    typedef HashSet<C, HashF, AltHashF, Allocator, Entry> SelfType;

    HashSet() { }
    HashSet(int sizeHint) : BaseType(sizeHint) { }
    explicit HashSet(void *pheap) : BaseType(pheap) { }
    HashSet(void *pheap, int sizeHint) : BaseType(pheap, sizeHint) { }
    HashSet(const SelfType &src) : BaseType(src) { }
    ~HashSet() { }

    void operator=(const SelfType &src) { BaseType::Assign(this, src); }

    template <class CRef>
    void Set(const CRef &key) {
        BaseType::Set(this, key);
    }

    template <class CRef>
    inline void Add(const CRef &key) {
        BaseType::Add(this, key);
    }

    void CheckExpand() { BaseType::CheckExpand(this); }
    void Resize(UPInt n) { BaseType::SetCapacity(this, n); }
    void SetCapacity(UPInt newSize) { BaseType::SetCapacity(this, newSize); }
};

template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, int SID = 2, class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry> {
public:
    typedef HashSetLH<C, HashF, AltHashF, SID, Entry> SelfType;
    typedef HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry> BaseType;

    HashSetLH() { }
    HashSetLH(int sizeHint) : BaseType(sizeHint) { }
    HashSetLH(const SelfType &src) : BaseType(src) { }
    ~HashSetLH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

// A set in a given heap.
template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, int SID = 2, class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
    void *pHeap;

public:
    typedef HashSetDH<C, HashF, AltHashF, SID, Entry> SelfType;
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> BaseType;

    explicit HashSetDH(void *pheap) : pHeap(pheap) { }
    HashSetDH(void *pheap, int sizeHint) : BaseType(pheap, sizeHint), pHeap(pheap) { }
    HashSetDH(const SelfType &src) : BaseType(src.pHeap), pHeap(src.pHeap) { BaseType::Assign(pHeap, src); }
    ~HashSetDH() { }

    void operator=(const SelfType &src) {
        BaseType::Assign(src.pHeap, src);
        pHeap = src.pHeap;
    }

    template <class CRef>
    void Set(const CRef &key) {
        BaseType::Set(pHeap, key);
    }

    template <class CRef>
    inline void Add(const CRef &key) {
        BaseType::Add(pHeap, key);
    }

    void CheckExpand() { BaseType::CheckExpand(pHeap); }
    void Resize(UPInt n) { BaseType::SetCapacity(pHeap, n); }
    void SetCapacity(UPInt newSize) { BaseType::SetCapacity(pHeap, newSize); }
};

// Sets for values whose hash costs nothing to compute.
template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, class Allocator = AllocatorGH<C> >
class HashSetUncached : public HashSet<C, HashF, AltHashF, Allocator, HashsetEntry<C, HashF> > {
public:
    typedef HashSetUncached<C, HashF, AltHashF, Allocator> SelfType;
    typedef HashSet<C, HashF, AltHashF, Allocator, HashsetEntry<C, HashF> > BaseType;

    HashSetUncached() { }
    HashSetUncached(int sizeHint) : BaseType(sizeHint) { }
    HashSetUncached(const SelfType &src) : BaseType(src) { }
    ~HashSetUncached() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, int SID = 2>
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > {
public:
    typedef HashSetUncachedLH<C, HashF, AltHashF, SID> SelfType;
    typedef HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > BaseType;

    HashSetUncachedLH() { }
    HashSetUncachedLH(int sizeHint) : BaseType(sizeHint) { }
    HashSetUncachedLH(const SelfType &src) : BaseType(src) { }
    ~HashSetUncachedLH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

// A key with its value, as the element of a set that compares only the key.
template <class C, class U, class HashF>
struct HashNode {
    typedef HashNode<C, U, HashF> SelfType;
    typedef C FirstType;
    typedef U SecondType;

    C First;
    U Second;

    // Key and value that are not in a node yet, so that adding does not copy them twice.
    struct NodeRef {
        const C *pFirst;
        const U *pSecond;

        NodeRef(const C &f, const U &s) : pFirst(&f), pSecond(&s) { }
        NodeRef(const NodeRef &src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

        inline UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C &() const { return *pFirst; }
    };

    HashNode(const HashNode &src) : First(src.First), Second(src.Second) { }
    HashNode(const NodeRef &src) : First(*src.pFirst), Second(*src.pSecond) { }
    void operator=(const NodeRef &src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    template <class K>
    bool operator==(const K &src) const {
        return First == src;
    }

    template <class K>
    static UPInt CalcHash(const K &data) {
        return HashF()(data);
    }
    inline UPInt GetHash() const { return HashF()(First); }

    // Hash functors for nodes and NodeRefs, and for anything that compares with the key.
    struct NodeHashF {
        template <class K>
        UPInt operator()(const K &data) const {
            return data.GetHash();
        }
    };
    struct NodeAltHashF {
        template <class K>
        UPInt operator()(const K &data) const {
            return HashNode<C, U, HashF>::CalcHash(data);
        }
    };
};

// Table entries for nodes, which can also be made from a NodeRef.
template <class C, class HashF>
class HashsetNodeEntry {
public:
    SPInt NextInChain;
    C Value;

    HashsetNodeEntry() : NextInChain(-2) { }
    HashsetNodeEntry(const HashsetNodeEntry &e) : NextInChain(e.NextInChain), Value(e.Value) { }
    HashsetNodeEntry(const C &key, SPInt next) : NextInChain(next), Value(key) { }
    HashsetNodeEntry(const typename C::NodeRef &keyRef, SPInt next) : NextInChain(next), Value(keyRef) { }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) { }

    void Clear() {
        Value.~C();
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    SPInt NextInChain;
    UPInt HashValue;
    C Value;

    HashsetCachedNodeEntry() : NextInChain(-2) { }
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry &e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    HashsetCachedNodeEntry(const C &key, SPInt next) : NextInChain(next), Value(key) { }
    HashsetCachedNodeEntry(const typename C::NodeRef &keyRef, SPInt next) : NextInChain(next), Value(keyRef) { }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }

    void Clear() {
        Value.~C();
        NextInChain = -2;
    }
    void Free() { Clear(); }
};

// A map from C to U, over a set of nodes.
template <class C, class U, class HashF = FixedSizeHash<C>, class Allocator = AllocatorGH<C>, class HashNode = HashNode<C, U, HashF>,
          class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
          class Container = HashSet<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, Allocator, Entry> >
class Hash {
public:
    SF_MEMORY_REDEFINE_NEW(Hash, 2)

    typedef U ValueType;
    typedef Hash<C, U, HashF, Allocator, HashNode, Entry, Container> SelfType;

    Container mHash;

    Hash() { }
    Hash(int sizeHint) : mHash(sizeHint) { }
    explicit Hash(void *pheap) : mHash(pheap) { }
    Hash(void *pheap, int sizeHint) : mHash(pheap, sizeHint) { }
    Hash(const SelfType &src) : mHash(src.mHash) { }
    ~Hash() { }

    void operator=(const SelfType &src) { mHash = src.mHash; }

    inline void Clear() { mHash.Clear(); }
    inline bool IsEmpty() const { return mHash.IsEmpty(); }

    inline void Set(const C &key, const U &value) {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }

    // For keys that are known to be new.
    inline void Add(const C &key, const U &value) {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }

    inline void Remove(const C &key) { mHash.RemoveAlt(key); }

    template <class K>
    inline void RemoveAlt(const K &key) {
        mHash.RemoveAlt(key);
    }

    // Copies the value to pvalue, which can be null.
    bool Get(const C &key, U *pvalue) const {
        const HashNode *p = mHash.GetAlt(key);
        if (p) {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }

    template <class K>
    bool GetAlt(const K &key, U *pvalue) const {
        const HashNode *p = mHash.GetAlt(key);
        if (p) {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }

    inline U *Get(const C &key) {
        HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    inline const U *Get(const C &key) const {
        const HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }

    template <class K>
    inline U *GetAlt(const K &key) {
        HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
    template <class K>
    inline const U *GetAlt(const K &key) const {
        const HashNode *p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }

    inline UPInt GetSize() const { return mHash.GetSize(); }
    inline void Resize(UPInt n) { mHash.Resize(n); }
    inline void SetCapacity(UPInt newSize) { mHash.SetCapacity(newSize); }

    typedef typename Container::ConstIterator ConstIterator;
    typedef typename Container::Iterator Iterator;

    inline Iterator Begin() { return mHash.Begin(); }
    inline Iterator End() { return mHash.End(); }
    inline ConstIterator Begin() const { return mHash.Begin(); }
    inline ConstIterator End() const { return mHash.End(); }

    Iterator Find(const C &key) { return mHash.FindAlt(key); }
    ConstIterator Find(const C &key) const { return mHash.FindAlt(key); }

    template <class K>
    Iterator FindAlt(const K &key) {
        return mHash.FindAlt(key);
    }
    template <class K>
    ConstIterator FindAlt(const K &key) const {
        return mHash.FindAlt(key);
    }
};

template <class C, class U, class HashF = FixedSizeHash<C>, int SID = 2, class HashNode = HashNode<C, U, HashF>,
          class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> {
public:
    typedef HashLH<C, U, HashF, SID, HashNode, Entry> SelfType;
    typedef Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> BaseType;

    HashLH() { }
    HashLH(int sizeHint) : BaseType(sizeHint) { }
    HashLH(const SelfType &src) : BaseType(src) { }
    ~HashLH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

template <class C, class U, class HashF = FixedSizeHash<C>, int SID = 2, class HashNode = HashNode<C, U, HashF>,
          class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                           HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, Entry> > {
public:
    typedef HashDH<C, U, HashF, SID, HashNode, Entry> SelfType;
    typedef Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                 HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, Entry> > BaseType;

    explicit HashDH(void *pheap) : BaseType(pheap) { }
    HashDH(void *pheap, int sizeHint) : BaseType(pheap, sizeHint) { }
    HashDH(const SelfType &src) : BaseType(src) { }
    ~HashDH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

// Maps whose key's hash costs nothing to compute.
template <class C, class U, class HashF = FixedSizeHash<C>, class Allocator = AllocatorGH<C> >
class HashUncached : public Hash<C, U, HashF, Allocator, HashNode<C, U, HashF>,
                                 HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> > {
public:
    typedef HashUncached<C, U, HashF, Allocator> SelfType;
    typedef Hash<C, U, HashF, Allocator, HashNode<C, U, HashF>,
                 HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> > BaseType;

    HashUncached() { }
    HashUncached(int sizeHint) : BaseType(sizeHint) { }
    HashUncached(const SelfType &src) : BaseType(src) { }
    ~HashUncached() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

template <class C, class U, class HashF = FixedSizeHash<C>, int SID = 2>
class HashUncachedLH : public HashLH<C, U, HashF, SID, HashNode<C, U, HashF>,
                                     HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> > {
public:
    typedef HashUncachedLH<C, U, HashF, SID> SelfType;
    typedef HashLH<C, U, HashF, SID, HashNode<C, U, HashF>,
                   HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> > BaseType;

    HashUncachedLH() { }
    HashUncachedLH(int sizeHint) : BaseType(sizeHint) { }
    HashUncachedLH(const SelfType &src) : BaseType(src) { }
    ~HashUncachedLH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

template <class C, class U, class HashF = FixedSizeHash<C>, int SID = 2>
class HashUncachedDH : public HashDH<C, U, HashF, SID, HashNode<C, U, HashF>,
                                     HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> > {
public:
    typedef HashUncachedDH<C, U, HashF, SID> SelfType;
    typedef HashDH<C, U, HashF, SID, HashNode<C, U, HashF>,
                   HashsetNodeEntry<HashNode<C, U, HashF>, typename HashNode<C, U, HashF>::NodeHashF> > BaseType;

    explicit HashUncachedDH(void *pheap) : BaseType(pheap) { }
    HashUncachedDH(void *pheap, int sizeHint) : BaseType(pheap, sizeHint) { }
    HashUncachedDH(const SelfType &src) : BaseType(src) { }
    ~HashUncachedDH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

// Maps whose key is its own hash.
template <class C, class U, class Allocator = AllocatorGH<C>, class HashF = IdentityHash<C> >
class HashIdentity : public HashUncached<C, U, HashF, Allocator> {
public:
    typedef HashIdentity<C, U, Allocator, HashF> SelfType;
    typedef HashUncached<C, U, HashF, Allocator> BaseType;

    HashIdentity() { }
    HashIdentity(int sizeHint) : BaseType(sizeHint) { }
    HashIdentity(const SelfType &src) : BaseType(src) { }
    ~HashIdentity() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

template <class C, class U, int SID = 2, class HashF = IdentityHash<C> >
class HashIdentityLH : public HashUncachedLH<C, U, HashF, SID> {
public:
    typedef HashIdentityLH<C, U, SID, HashF> SelfType;
    typedef HashUncachedLH<C, U, HashF, SID> BaseType;

    HashIdentityLH() { }
    HashIdentityLH(int sizeHint) : BaseType(sizeHint) { }
    HashIdentityLH(const SelfType &src) : BaseType(src) { }
    ~HashIdentityLH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

template <class C, class U, int SID = 2, class HashF = IdentityHash<C> >
class HashIdentityDH : public HashUncachedDH<C, U, HashF, SID> {
public:
    typedef HashIdentityDH<C, U, SID, HashF> SelfType;
    typedef HashUncachedDH<C, U, HashF, SID> BaseType;

    explicit HashIdentityDH(void *pheap) : BaseType(pheap) { }
    HashIdentityDH(void *pheap, int sizeHint) : BaseType(pheap, sizeHint) { }
    HashIdentityDH(const SelfType &src) : BaseType(src) { }
    ~HashIdentityDH() { }

    void operator=(const SelfType &src) { BaseType::operator=(src); }
};

}  // namespace Scaleform
