#pragma once
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class Dummy;

template <class KEY>
struct hkMultiMapOperations {
    static unsigned int hash(KEY key, unsigned int mod) {
        // the lowest bits of an address are always 0
        return (static_cast<unsigned int>(static_cast<unsigned __int64>(key) >> 4) * 2654435761U) & mod;
    }

    static void invalidate(KEY &key) { key = KEY(-1); }
    static unsigned int isValid(KEY key) { return key != KEY(-1); }
    static unsigned int equal(KEY key0, KEY key1) { return key0 == key1; }
};

struct hkMultiMapIntegralOperations {
    static unsigned int hash(unsigned __int64 key, unsigned int mod) { return (static_cast<unsigned int>(key) * 2654435761U) & mod; }
    static void invalidate(unsigned __int64 &key) { key = static_cast<unsigned __int64>(-1); }
    static unsigned int isValid(unsigned __int64 key) { return key != static_cast<unsigned __int64>(-1); }
    static unsigned int equal(unsigned __int64 key0, unsigned __int64 key1) { return key0 == key1; }
};

// As hkMap, but a key can be there more than once. The functions that are not here are in hkmultimap.inl: only the files that
// instantiate a map include it.
template <class KEY, class VAL = KEY, class OPS = hkMultiMapOperations<KEY>, class Allocator = hkContainerHeapAllocator>
class hkMultiMap {
public:
    class MustEndWithSemiColon {
    };
    struct Pair {
        KEY key;
        VAL val;
    };
    typedef hkMultiMap<KEY, VAL, OPS, Allocator> ThisType;
    typedef Dummy *Iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMultiMap);
    hkMultiMap();
    hkMultiMap(int numElements);
    hkMultiMap(void *ptr, int sizeInBytes);
    ~hkMultiMap();
    int findNumEntries(KEY key) const;
    int findNumEntries(KEY key, VAL val) const;
    int removeAll(KEY key);
    void insert(KEY key, VAL val);
    hkResult tryInsert(KEY key, VAL val);
    Dummy *findKey(KEY key) const;
    Dummy *findKeyWithValue(KEY key, VAL val) const;
    Dummy *findOrInsertKey(KEY key, VAL val);
    hkBool hasKey(KEY key) const { return isValid(findKey(key)); }
    VAL getWithDefault(KEY key, VAL def) const;
    hkResult get(KEY key, VAL *out) const;
    hkResult remove(KEY key, VAL val);
    hkResult remove(KEY key);
    void remove(Dummy *it);
    int getSize() const { return m_numElems & ~DONT_DEALLOCATE_FLAG; }
    int getCapacity() const { return (m_hashMod + 1) & ~DONT_DEALLOCATE_FLAG; }
    int getMemSize() const;
    void *getMemStart() const { return m_elem; }
    hkBool isOk() const;
    void clear();
    void swap(hkMultiMap<KEY, VAL, OPS, Allocator> &other);
    void reserve(int numElements);
    hkBool wasReallocated() const { return (m_numElems & DONT_DEALLOCATE_FLAG) == 0; }
    static int getSizeInBytesFor(int numOfKeys);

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

    // The next element with this key. They are all in one run, which can go on at the beginning of the table.
    Dummy *getNext(Dummy *it, KEY key) const {
        int i = static_cast<int>(reinterpret_cast<__int64>(it)) + 1;
        for (;;) {
            for (; i <= m_hashMod; ++i) {
                if (!OPS::isValid(m_elem[i].key)) {
                    return reinterpret_cast<Dummy *>(static_cast<__int64>(m_hashMod + 1));
                }
                if (OPS::equal(m_elem[i].key, key)) {
                    return reinterpret_cast<Dummy *>(static_cast<__int64>(i));
                }
            }
            i = 0;
        }
    }

    hkBool isValid(Dummy *it) const { return static_cast<int>(reinterpret_cast<__int64>(it)) <= m_hashMod; }
protected:
    hkResult resizeTable(int newcap);
    static bool isPower2(unsigned int u) { return (u & (u - 1)) == 0; }
    // the highest bit of m_numElems
    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };
    Pair *m_elem;
    int m_numElems;
    int m_hashMod;
};
