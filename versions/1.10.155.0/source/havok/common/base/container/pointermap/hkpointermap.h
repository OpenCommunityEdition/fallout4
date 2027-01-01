#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"

template <int SIZE>
struct hkPointerMapStorage {
    typedef unsigned __int64 Type;
};

template <class T, class STORAGE>
struct hkPointerMapCast {
    static STORAGE StoreCast(T t) { return (STORAGE)t; }
    static T LoadCast(STORAGE s) { return (T)s; }
};

// A map of anything that fits into a pointer: one table of integers serves all of them.
template <class KEY, class VAL, class Allocator = hkContainerHeapAllocator>
class hkPointerMap {
public:
    enum InternalInitializer {
        UNINITIALIZED,
    };
    typedef unsigned __int64 Storage;
    typedef hkMap<Storage, Storage, hkMapOperations<Storage>, Allocator> MapType;
    typedef Dummy *Iterator;
    typedef hkPointerMap<KEY, VAL, hkContainerTempAllocator> Temp;
    typedef hkPointerMap<KEY, VAL, hkContainerDebugAllocator> Debug;
    typedef hkPointerMap<KEY, VAL, hkContainerHeapAllocator> Heap;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkPointerMap);

    template <class T>
    static Storage StoreCast(T t) {
        return hkPointerMapCast<T, Storage>::StoreCast(t);
    }

    template <class T>
    static T LoadCast(Storage s) {
        return hkPointerMapCast<T, Storage>::LoadCast(s);
    }

private:
    hkPointerMap(const hkPointerMap<KEY, VAL, Allocator> &);
protected:
    hkPointerMap(InternalInitializer) : m_map(MapType::UNINITIALIZED) {}
public:
    hkPointerMap() {}
    hkPointerMap(void *ptr, int sizeInBytes) : m_map(ptr, sizeInBytes) {}
    ~hkPointerMap() {}
    void init(void *ptr, int sizeInBytes) { m_map.init(ptr, sizeInBytes); }
    unsigned int insert(KEY key, VAL val) { return m_map.insert(StoreCast(key), StoreCast(val)); }
    unsigned int tryInsert(KEY key, VAL val, hkResult &res) { return m_map.tryInsert(StoreCast(key), StoreCast(val), res); }
    Dummy *findKey(KEY key) const { return m_map.findKey(StoreCast(key)); }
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

    hkResult remove(KEY key) { return m_map.remove(StoreCast(key)); }
    void remove(Dummy *it) { m_map.remove(it); }
    int getSize() const { return m_map.getSize(); }
    int getCapacity() const { return m_map.getCapacity(); }
    int getMemSize() const { return m_map.getMemSize(); }
    void *getMemStart() const { return m_map.getMemStart(); }
    hkBool isOk() const { return m_map.isOk(); }
    Dummy *getIterator() const { return m_map.getIterator(); }
    KEY getKey(Dummy *i) const { return LoadCast<KEY>(m_map.getKey(i)); }
    VAL getValue(Dummy *i) const { return LoadCast<VAL>(m_map.getValue(i)); }
    void setValue(Dummy *i, VAL val) { m_map.setValue(i, StoreCast(val)); }
    Dummy *getNext(Dummy *i) const { return m_map.getNext(i); }
    hkBool isValid(Dummy *i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }
    void reserve(int numElements) { m_map.reserve(numElements); }
    void swap(hkPointerMap<KEY, VAL, Allocator> &other) { m_map.swap(other.m_map); }
    hkBool wasReallocated() const { return m_map.wasReallocated(); }
    void setOwnedData(void *ptr, int size, int capacity) { m_map.setOwnedData(ptr, size, capacity); }
    static int getSizeInBytesFor(int numOfKeys) { return MapType::getSizeInBytesFor(numOfKeys); }
protected:
    MapType m_map;
};
