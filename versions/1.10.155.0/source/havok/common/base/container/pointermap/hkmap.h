#pragma once
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

// What an iterator points to: its value is the index of the element.
class Dummy;

// How keys are spread and compared. The key with all bits set marks an empty place.
template <class KEY>
struct hkMapOperations {
    static unsigned int hash(KEY key, unsigned int mod) {
        // the lowest bits of an address are always 0
        return (static_cast<unsigned int>(static_cast<unsigned __int64>(key) >> 4) * 2654435761U) & mod;
    }

    static void invalidate(KEY &key) { key = KEY(-1); }
    static unsigned int isValid(KEY key) { return key != KEY(-1); }
    static unsigned int equal(KEY key0, KEY key1) { return key0 == key1; }
};

// An open hash table whose size is a power of two. The functions that are not here are in hkmap.inl: only the files that
// instantiate a map include it.
template <class KEY, class VAL = KEY, class OPS = hkMapOperations<KEY> >
class hkMapBase {
public:
    class MustEndWithSemiColon {
    };
    enum InternalInitializer {
        UNINITIALIZED,
    };
    struct Pair {
        KEY key;
        VAL val;
    };
    typedef Dummy *Iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMapBase);
protected:
    hkMapBase(InternalInitializer) {}
public:
    hkMapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    hkMapBase(void *ptr, int sizeInBytes);
    ~hkMapBase();

    Dummy *getIterator() const {
        int i;
        for (i = 0; i <= m_hashMod; ++i) {
            if (OPS::isValid(m_elem[i].key)) {
                break;
            }
        }
        return reinterpret_cast<Dummy *>(static_cast<__int64>(i));
    }

    KEY getKey(Dummy *it) const { return m_elem[static_cast<int>(reinterpret_cast<__int64>(it))].key; }
    VAL getValue(Dummy *it) const { return m_elem[static_cast<int>(reinterpret_cast<__int64>(it))].val; }
    void setValue(Dummy *it, VAL val) { m_elem[static_cast<int>(reinterpret_cast<__int64>(it))].val = val; }

    Dummy *getNext(Dummy *it) const {
        int i;
        for (i = static_cast<int>(reinterpret_cast<__int64>(it)) + 1; i <= m_hashMod; ++i) {
            if (OPS::isValid(m_elem[i].key)) {
                break;
            }
        }
        return reinterpret_cast<Dummy *>(static_cast<__int64>(i));
    }

    hkBool isValid(Dummy *it) const { return static_cast<int>(reinterpret_cast<__int64>(it)) <= m_hashMod; }
    unsigned int insert(hkMemoryAllocator &alloc, KEY key, VAL val);
    unsigned int tryInsert(hkMemoryAllocator &alloc, KEY key, VAL val, hkResult &res);
    Dummy *findKey(KEY key) const;
    Dummy *findOrInsertKey(hkMemoryAllocator &alloc, KEY key, VAL val);
    hkBool hasKey(KEY key) const { return isValid(findKey(key)); }
    VAL getWithDefault(KEY key, VAL def) const;
    hkResult get(KEY key, VAL *out) const;
    hkResult remove(KEY key);
    void remove(Dummy *it);
    int getSize() const { return m_numElems & ~DONT_DEALLOCATE_FLAG; }
    int getCapacity() const { return (m_hashMod + 1) & ~DONT_DEALLOCATE_FLAG; }
    int getMemSize() const;
    void *getMemStart() const { return m_elem; }
    hkBool isOk() const;
    void clear();
    void clearAndDeallocate(hkMemoryAllocator &alloc);
    void reserve(hkMemoryAllocator &alloc, int numElements);
    hkBool wasReallocated() const { return (m_numElems & DONT_DEALLOCATE_FLAG) == 0; }
    void setOwnedData(void *ptr, int size, int capacity);
    static int getSizeInBytesFor(int numOfKeys);
    void init(void *ptr, int sizeInBytes);
protected:
    hkResult resizeTable(hkMemoryAllocator &alloc, int newcap);
    static unsigned int isPower2(unsigned int u) { return (u & (u - 1)) == 0; }
    // the highest bit of m_numElems
    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };
    Pair *m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class KEY, class VAL = KEY, class OPS = hkMapOperations<KEY>, class Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    enum InternalInitializer {
        UNINITIALIZED,
    };
    class MustEndWithSemiColon {
    };
    typedef hkMap<KEY, VAL, OPS, hkContainerTempAllocator> Temp;
    typedef hkMap<KEY, VAL, OPS, hkContainerDebugAllocator> Debug;
    typedef hkMap<KEY, VAL, OPS, hkContainerHeapAllocator> Heap;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMap);
    hkMap(int nelem = 0) {
        if (nelem) {
            reserve(nelem);
        }
    }

    hkMap(void *ptr, int sizeInBytes) : hkMapBase<KEY, VAL, OPS>(ptr, sizeInBytes) {}
    hkMap(InternalInitializer) : hkMapBase<KEY, VAL, OPS>(hkMapBase<KEY, VAL, OPS>::UNINITIALIZED) {}
    ~hkMap() { this->clearAndDeallocate(Allocator().get(this)); }
    unsigned int insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator().get(this), key, val); }
    unsigned int tryInsert(KEY key, VAL val, hkResult &res) {
        return hkMapBase<KEY, VAL, OPS>::tryInsert(Allocator().get(this), key, val, res);
    }

    Dummy *findOrInsertKey(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::findOrInsertKey(Allocator().get(this), key, val); }
    void swap(hkMap<KEY, VAL, OPS, Allocator> &other);
    void reserve(int numElements) { hkMapBase<KEY, VAL, OPS>::reserve(Allocator().get(this), numElements); }
};
