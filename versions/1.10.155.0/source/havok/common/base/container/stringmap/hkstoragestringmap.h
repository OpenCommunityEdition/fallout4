#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"

// A map that has its own copies of the keys.
template <class V, class Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    typedef Dummy *Iterator;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStorageStringMap);
    ~hkStorageStringMap() { clear(); }

    const char *insert(const char *key, V value) {
        Dummy *it = this->findKey(key);
        if (!this->isValid(it)) {
            key = hkString::strDup(key, Allocator().get(this));
            hkStringMap<V, Allocator>::insert(key, value);
            return key;
        }
        const char *stored = this->getKey(it);
        this->setValue(it, value);
        return stored;
    }

    V getOrInsert(const char *key, V value) {
        Dummy *it = this->findKey(key);
        if (this->isValid(it)) {
            return this->getValue(it);
        }
        insert(key, value);
        return value;
    }

    hkResult remove(const char *key) {
        Dummy *it = this->findKey(key);
        if (this->isValid(it)) {
            remove(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    void remove(Dummy *it) {
        hkString::strFree(const_cast<char *>(this->getKey(it)), Allocator().get(this));
        hkStringMap<V, Allocator>::remove(it);
    }

    void clear() {
        for (Dummy *it = this->getIterator(); this->isValid(it); it = this->getNext(it)) {
            hkString::strFree(const_cast<char *>(this->getKey(it)), Allocator().get(this));
        }
        hkStringMap<V, Allocator>::clear();
    }

    void swap(hkStorageStringMap<V, Allocator> &other) { hkStringMap<V, Allocator>::swap(other); }

    void merge(const hkStringMap<V, Allocator> &other) {
        for (Dummy *it = other.getIterator(); other.isValid(it); it = other.getNext(it)) {
            insert(other.getKey(it), other.getValue(it));
        }
    }
};
