#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class Dummy;
class hkBool;
struct hkContainerHeapAllocator;
struct hkResult;
template <class KEY, class VAL, class OPS, class Allocator> class hkMultiMap;

template <class KEY>
struct hkMultiMapOperations {
    static unsigned int hash(KEY key, unsigned int mod);
    static void invalidate(KEY &key);
    static unsigned int isValid(KEY key);
    static unsigned int equal(KEY key0, KEY key1);
};

struct hkMultiMapIntegralOperations {
    static unsigned int hash(unsigned __int64, unsigned int);
    static void invalidate(unsigned __int64 &);
    static unsigned int isValid(unsigned __int64);
    static unsigned int equal(unsigned __int64, unsigned __int64);
};

template <class KEY, class VAL, class OPS, class Allocator>
class hkMultiMap {
public:
    class MustEndWithSemiColon {
    };
    struct Pair {
        KEY key;
        KEY val;
    };
    typedef hkMultiMap<KEY, KEY, OPS, hkContainerHeapAllocator> ThisType;
    typedef Dummy *Iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMultiMap);
    hkMultiMap(void *, int);
    hkMultiMap(int);
    hkMultiMap();
    ~hkMultiMap();
    int findNumEntries(KEY, KEY) const;
    int findNumEntries(KEY) const;
    int removeAll(KEY);
    Dummy *getIterator() const;
    KEY getKey(Dummy *) const;
    KEY getValue(Dummy *it) const;
    void setValue(Dummy *, KEY);
    Dummy *getNext(Dummy *it, KEY key) const;
    Dummy *getNext(Dummy *) const;
    hkBool isValid(Dummy *it) const;
    void insert(KEY key, KEY val);
    hkResult tryInsert(KEY, KEY);
    Dummy *findKey(KEY key) const;
    Dummy *findKeyWithValue(KEY key, KEY val) const;
    Dummy *findOrInsertKey(KEY, KEY);
    hkBool hasKey(KEY) const;
    KEY getWithDefault(KEY, KEY) const;
    hkResult get(KEY, KEY *) const;
    hkResult remove(KEY key, KEY val);
    hkResult remove(KEY it);
    void remove(Dummy *it);
    int getSize() const;
    int getCapacity() const;
    int getMemSize() const;
    void *getMemStart() const;
    hkBool isOk() const;
    void clear();
    void swap(hkMultiMap<KEY, KEY, OPS, hkContainerHeapAllocator> &);
    void reserve(int);
    hkBool wasReallocated() const;
    static int getSizeInBytesFor(int);
protected:
    hkResult resizeTable(int newcap);
    static bool isPower2(unsigned int);
    typename hkMultiMap<KEY, KEY, OPS, hkContainerHeapAllocator>::Pair *m_elem;
    int m_numElems;
    int m_hashMod;
};
