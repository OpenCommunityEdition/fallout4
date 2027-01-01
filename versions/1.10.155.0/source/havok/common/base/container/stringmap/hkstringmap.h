#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/stringmap/hkcachedhashmap.h"

// The keys are addresses of strings.
struct hkStringMapOperations {
    unsigned int equal(unsigned __int64 key0, unsigned __int64 key1) const {
        return hkString::strCmp(reinterpret_cast<const char *>(key0), reinterpret_cast<const char *>(key1)) == 0;
    }

    unsigned __int64 hash(unsigned __int64 key) const {
        unsigned __int64 h = 0;
        for (const char *s = reinterpret_cast<const char *>(key); *s; ++s) {
            h = 31 * h + *s;
        }
        return h & 0x7fffffffffffffffULL;  // never the mark of an empty place
    }
};

// A map from strings, which it does not copy. Its values fit into a pointer.
template <class V, class Allocator = hkContainerHeapAllocator>
class hkStringMap {
public:
    typedef Dummy *Iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStringMap);
    hkStringMap() : m_map(hkStringMapOperations()) {}
    void insert(const char *key, V value) { m_map.insert(reinterpret_cast<unsigned __int64>(key), (unsigned __int64)value); }
    Dummy *findKey(const char *key) const { return m_map.findKey(reinterpret_cast<unsigned __int64>(key)); }
    Dummy *findOrInsertKey(const char *key, V value) {
        return m_map.findOrInsertKey(reinterpret_cast<unsigned __int64>(key), (unsigned __int64)value);
    }

    hkBool hasKey(const char *key) const { return m_map.hasKey(reinterpret_cast<unsigned __int64>(key)); }
    V getOrInsert(const char *key, V value) { return (V)m_map.getOrInsert(reinterpret_cast<unsigned __int64>(key), (unsigned __int64)value); }
    V getWithDefault(const char *key, V def) const { return (V)m_map.getWithDefault(reinterpret_cast<unsigned __int64>(key), (unsigned __int64)def); }
    hkResult get(const char *key, V *out) const {
        unsigned __int64 value;
        if (m_map.get(reinterpret_cast<unsigned __int64>(key), &value) == HK_SUCCESS) {
            *out = (V)value;
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkResult remove(const char *key) { return m_map.remove(reinterpret_cast<unsigned __int64>(key)); }
    void remove(Dummy *it) { m_map.remove(it); }
    int getSize() const { return m_map.getSize(); }
    hkBool isOk() const { return m_map.isOk(); }
    Dummy *getIterator() const { return m_map.getIterator(); }
    const char *getKey(Dummy *it) const { return reinterpret_cast<const char *>(m_map.getKey(it)); }
    V getValue(Dummy *it) const { return (V)m_map.getValue(it); }
    void setValue(Dummy *it, V value) { m_map.setValue(it, (unsigned __int64)value); }
    Dummy *getNext(Dummy *it) const { return m_map.getNext(it); }
    hkBool isValid(Dummy *it) const { return m_map.isValid(it); }
    void clear() { m_map.clear(); }
    
    // Gives back the memory too.
    void reset() {
        hkCachedHashMap<hkStringMapOperations, Allocator> empty((hkStringMapOperations()));
        m_map.swap(empty);
    }

    void swap(hkStringMap<V, Allocator> &other) { m_map.swap(other.m_map); }
    void merge(const hkStringMap<V, Allocator> &other) { m_map.merge(other.m_map); }
    int getCapacity() const { return m_map.getCapacity(); }
    void reserve(int numElements) { m_map.reserve(numElements); }
protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
