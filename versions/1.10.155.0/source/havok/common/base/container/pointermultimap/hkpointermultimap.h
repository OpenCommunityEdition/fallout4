#pragma once
#include "havok/common/base/container/pointermultimap/hkmultimap.h"

template <int SIZE>
struct hkPointerMultiMapStorage {
    typedef unsigned __int64 Type;
};

template <class T>
struct hkPointerMultiMapSelectOperations {
    typedef hkMultiMapIntegralOperations Operations;
};

// A multimap of anything that fits into a pointer: one table of integers serves all of them.
template <class KEY, class VAL>
class hkPointerMultiMap {
public:
    typedef hkPointerMultiMap<KEY, VAL> ThisType;
    typedef unsigned __int64 Storage;
    typedef Dummy *Iterator;
    typedef hkMultiMapOperations<unsigned __int64> Operations;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPointerMultiMap);

    template <class T>
    static Storage StoreCast(T t) {
        return (Storage)t;
    }

    template <class T>
    static T LoadCast(Storage s) {
        return (T)s;
    }

private:
    hkPointerMultiMap(const hkPointerMultiMap<KEY, VAL> &);
public:
    hkPointerMultiMap() {}
    hkPointerMultiMap(void *ptr, int sizeInBytes) : m_map(ptr, sizeInBytes) {}
    void insert(KEY key, VAL val) { m_map.insert(StoreCast(key), StoreCast(val)); }
    hkResult tryInsert(KEY key, VAL val) { return m_map.tryInsert(StoreCast(key), StoreCast(val)); }
    Dummy *findKey(KEY key) const { return m_map.findKey(StoreCast(key)); }
    Dummy *findKeyWithValue(KEY key, VAL val) const { return m_map.findKeyWithValue(StoreCast(key), StoreCast(val)); }
    Dummy *findOrInsertKey(KEY key, VAL val) { return m_map.findOrInsertKey(StoreCast(key), StoreCast(val)); }
    hkBool hasKey(KEY key) const { return m_map.hasKey(StoreCast(key)); }
    VAL getWithDefault(KEY key, VAL def) const { return LoadCast<VAL>(m_map.getWithDefault(StoreCast(key), StoreCast(def))); }

    hkResult get(KEY key, VAL *out) const {
        Storage value;
        if (m_map.get(StoreCast(key), &value) == HK_SUCCESS) {
            *out = LoadCast<VAL>(value);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkResult remove(KEY key, VAL val) { return m_map.remove(StoreCast(key), StoreCast(val)); }
    hkResult remove(KEY key) { return m_map.remove(StoreCast(key)); }
    void remove(Dummy *it) { m_map.remove(it); }
    int removeAll(KEY key) { return m_map.removeAll(StoreCast(key)); }
    int getSize() const { return m_map.getSize(); }
    int getCapacity() const { return m_map.getCapacity(); }
    int getMemSize() const { return m_map.getMemSize(); }
    void *getMemStart() const { return m_map.getMemStart(); }
    hkBool isOk() const { return m_map.isOk(); }
    Dummy *getIterator() const { return m_map.getIterator(); }
    KEY getKey(Dummy *it) const { return LoadCast<KEY>(m_map.getKey(it)); }
    VAL getValue(Dummy *it) const { return LoadCast<VAL>(m_map.getValue(it)); }
    void setValue(Dummy *it, VAL val) { m_map.setValue(it, StoreCast(val)); }
    Dummy *getNext(Dummy *it) const { return m_map.getNext(it); }
    Dummy *getNext(Dummy *it, KEY key) const { return m_map.getNext(it, StoreCast(key)); }
    int findNumEntries(KEY key, VAL val) const { return m_map.findNumEntries(StoreCast(key), StoreCast(val)); }
    int findNumEntries(KEY key) const { return m_map.findNumEntries(StoreCast(key)); }
    hkBool isValid(Dummy *it) const { return m_map.isValid(it); }
    void clear() { m_map.clear(); }
    void reserve(int numElements) { m_map.reserve(numElements); }
    void swap(hkPointerMultiMap<KEY, VAL> &other) { m_map.swap(other.m_map); }
    hkBool wasReallocated() const { return m_map.wasReallocated(); }
    static int getSizeInBytesFor(int numOfKeys) { return hkMultiMap<Storage>::getSizeInBytesFor(numOfKeys); }
private:
    void operator=(const hkPointerMultiMap<KEY, VAL> &);
protected:
    hkMultiMap<Storage, Storage, Operations, hkContainerHeapAllocator> m_map;
};
