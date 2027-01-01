#pragma once
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class Dummy;

// A hash table that keeps the hash of every key, for keys that are slow to compare. The bodies are in hkcachedhashmap.inl:
// only the files that instantiate it include it.
template <class OPS, class Allocator = hkContainerHeapAllocator>
class hkCachedHashMap {
public:
    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };
    typedef hkCachedHashMap<OPS, Allocator> ThisType;
    typedef Dummy *Iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCachedHashMap);
    hkCachedHashMap(OPS ops);
    ~hkCachedHashMap();
    hkCachedHashMap<OPS, Allocator> &operator=(const hkCachedHashMap<OPS, Allocator> *other);
    Dummy *getIterator() const;
    unsigned __int64 getKey(Dummy *it) const;
    unsigned __int64 getValue(Dummy *it) const;
    void setValue(Dummy *it, unsigned __int64 val);
    Dummy *getNext(Dummy *it) const;
    hkBool isValid(Dummy *it) const;
    void insert(unsigned __int64 key, unsigned __int64 val);
    Dummy *findKey(unsigned __int64 key) const;
    Dummy *findOrInsertKey(unsigned __int64 key, unsigned __int64 val);
    hkBool hasKey(unsigned __int64 key) const { return isValid(findKey(key)); }
    unsigned __int64 getOrInsert(unsigned __int64 key, unsigned __int64 val);
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
    hkResult get(unsigned __int64 key, unsigned __int64 *out) const;
    hkResult remove(unsigned __int64 key);
    void remove(Dummy *it);
    int getSize() const { return m_numElems; }
    hkBool isOk() const;
    void clear();
    void swap(hkCachedHashMap<OPS, Allocator> &other);
    void merge(const hkCachedHashMap<OPS, Allocator> &other);
    int getCapacity() const;
    void reserve(int numElements);

protected:
    void resizeTable(int newcap);
    // marks an empty place
    enum {
        HASH_EMPTY = -1,
    };
    Elem *m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};
