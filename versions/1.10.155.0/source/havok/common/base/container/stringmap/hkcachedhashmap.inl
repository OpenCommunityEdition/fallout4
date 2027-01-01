#pragma once
#include "havok/common/base/container/stringmap/hkcachedhashmap.h"
#include "havok/common/base/container/string/hkstring.h"

template <class OPS, class Allocator>
hkCachedHashMap<OPS, Allocator>::hkCachedHashMap(OPS) {
    const int capacity = 16;
    m_elem = Allocator().get(this).template _blockAlloc<Elem>(capacity);
    hkString::memSet(m_elem, 0xff, capacity * sizeof(Elem));
    m_numElems = 0;
    m_hashMod = capacity - 1;
}

template <class OPS, class Allocator>
hkCachedHashMap<OPS, Allocator>::~hkCachedHashMap() {
    Allocator().get(this).template _blockFree<Elem>(m_elem, m_hashMod + 1);
}

template <class OPS, class Allocator>
hkCachedHashMap<OPS, Allocator> &hkCachedHashMap<OPS, Allocator>::operator=(const hkCachedHashMap<OPS, Allocator> *other) {
    Allocator().get(this).template _blockFree<Elem>(m_elem, m_hashMod + 1);
    m_hashMod = other->m_hashMod;
    m_numElems = other->m_numElems;
    m_elem = Allocator().get(this).template _blockAlloc<Elem>(m_hashMod + 1);
    hkString::memCpy(m_elem, other->m_elem, (m_hashMod + 1) * sizeof(Elem));
    return *this;
}

template <class OPS, class Allocator>
Dummy *hkCachedHashMap<OPS, Allocator>::getIterator() const {
    int i;
    for (i = 0; i <= m_hashMod; ++i) {
        if (m_elem[i].hash != HASH_EMPTY) {
            break;
        }
    }
    return reinterpret_cast<Dummy *>(static_cast<__int64>(i));
}

template <class OPS, class Allocator>
unsigned __int64 hkCachedHashMap<OPS, Allocator>::getKey(Dummy *it) const {
    return m_elem[static_cast<int>(reinterpret_cast<__int64>(it))].key;
}

template <class OPS, class Allocator>
unsigned __int64 hkCachedHashMap<OPS, Allocator>::getValue(Dummy *it) const {
    return m_elem[static_cast<int>(reinterpret_cast<__int64>(it))].value;
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::setValue(Dummy *it, unsigned __int64 val) {
    m_elem[static_cast<int>(reinterpret_cast<__int64>(it))].value = val;
}

template <class OPS, class Allocator>
Dummy *hkCachedHashMap<OPS, Allocator>::getNext(Dummy *it) const {
    int i;
    for (i = static_cast<int>(reinterpret_cast<__int64>(it)) + 1; i <= m_hashMod; ++i) {
        if (m_elem[i].hash != HASH_EMPTY) {
            break;
        }
    }
    return reinterpret_cast<Dummy *>(static_cast<__int64>(i));
}

template <class OPS, class Allocator>
hkBool hkCachedHashMap<OPS, Allocator>::isValid(Dummy *it) const {
    return static_cast<int>(reinterpret_cast<__int64>(it)) <= m_hashMod;
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::insert(unsigned __int64 key, unsigned __int64 val) {
    const unsigned __int64 hash = m_ops.hash(key);
    if (2 * m_numElems > m_hashMod) {
        resizeTable(2 * m_hashMod + 2);
    }
    unsigned __int64 i = m_hashMod & hash;
    while (m_elem[i].hash != HASH_EMPTY) {
        if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key)) {
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    if (m_elem[i].hash == HASH_EMPTY) {
        m_numElems++;
    }
    m_elem[i].hash = hash;
    m_elem[i].key = key;
    m_elem[i].value = val;
}

template <class OPS, class Allocator>
Dummy *hkCachedHashMap<OPS, Allocator>::findKey(unsigned __int64 key) const {
    const unsigned __int64 hash = m_ops.hash(key);
    for (unsigned __int64 i = m_hashMod & hash; m_elem[i].hash != HASH_EMPTY; i = (i + 1) & m_hashMod) {
        if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key)) {
            return reinterpret_cast<Dummy *>(i);
        }
    }
    return reinterpret_cast<Dummy *>(static_cast<__int64>(m_hashMod + 1));
}

template <class OPS, class Allocator>
Dummy *hkCachedHashMap<OPS, Allocator>::findOrInsertKey(unsigned __int64 key, unsigned __int64 val) {
    if (2 * m_numElems > m_hashMod) {
        resizeTable(2 * m_hashMod + 2);
    }
    const unsigned __int64 hash = m_ops.hash(key);
    for (unsigned __int64 i = m_hashMod & hash;; i = (i + 1) & m_hashMod) {
        if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key)) {
            return reinterpret_cast<Dummy *>(i);
        }
        if (m_elem[i].hash == HASH_EMPTY) {
            m_elem[i].hash = hash;
            m_elem[i].key = key;
            m_elem[i].value = val;
            m_numElems++;
            return reinterpret_cast<Dummy *>(i);
        }
    }
}

template <class OPS, class Allocator>
hkResult hkCachedHashMap<OPS, Allocator>::get(unsigned __int64 key, unsigned __int64 *out) const {
    Dummy *it = findKey(key);
    if (isValid(it)) {
        *out = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template <class OPS, class Allocator>
unsigned __int64 hkCachedHashMap<OPS, Allocator>::getOrInsert(unsigned __int64 key, unsigned __int64 val) {
    Dummy *it = findKey(key);
    if (isValid(it)) {
        return getValue(it);
    }
    insert(key, val);
    return val;
}

template <class OPS, class Allocator>
unsigned __int64 hkCachedHashMap<OPS, Allocator>::getWithDefault(unsigned __int64 key, unsigned __int64 def) const {
    unsigned __int64 val = def;
    get(key, &val);
    return val;
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::remove(Dummy *it) {
    unsigned __int64 i = reinterpret_cast<unsigned __int64>(it);
    const unsigned __int64 mod = m_hashMod;
    m_numElems--;
    m_elem[i].hash = static_cast<unsigned __int64>(HASH_EMPTY);

    // as in hkMapBase::remove
    unsigned __int64 lo = (i + mod) & mod;
    while (m_elem[lo].hash != HASH_EMPTY) {
        lo = (lo + mod) & mod;
    }
    lo = (lo + 1) & mod;
    for (unsigned __int64 j = (i + 1) & mod; m_elem[j].hash != HASH_EMPTY; j = (j + 1) & mod) {
        const unsigned __int64 hash = m_elem[j].hash & mod;
        if ((j >= lo && hash > i) || (j < i && (hash > i || hash <= j)) || (hash > i && hash < lo)) {
            continue;
        }
        m_elem[i] = m_elem[j];
        i = j;
        m_elem[j].hash = static_cast<unsigned __int64>(HASH_EMPTY);
    }
}

template <class OPS, class Allocator>
hkResult hkCachedHashMap<OPS, Allocator>::remove(unsigned __int64 key) {
    Dummy *it = findKey(key);
    if (isValid(it)) {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::resizeTable(int newcap) {
    const int oldcap = m_hashMod + 1;
    Elem *oldelem = m_elem;
    m_elem = Allocator().get(this).template _blockAlloc<Elem>(newcap);
    hkString::memSet(m_elem, 0xff, newcap * sizeof(Elem));
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldcap; ++i) {
        if (oldelem[i].hash != HASH_EMPTY) {
            insert(oldelem[i].key, oldelem[i].value);
        }
    }
    Allocator().get(this).template _blockFree<Elem>(oldelem, oldcap);
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::clear() {
    for (int i = 0; i < m_hashMod + 1; ++i) {
        m_elem[i].hash = static_cast<unsigned __int64>(HASH_EMPTY);
    }
    m_numElems = 0;
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::swap(hkCachedHashMap<OPS, Allocator> &other) {
    Elem *elem = m_elem;
    const __int64 numElems = m_numElems;
    const __int64 hashMod = m_hashMod;
    m_elem = other.m_elem;
    m_numElems = other.m_numElems;
    m_hashMod = other.m_hashMod;
    other.m_elem = elem;
    other.m_numElems = static_cast<int>(numElems);
    other.m_hashMod = static_cast<int>(hashMod);
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::merge(const hkCachedHashMap<OPS, Allocator> &other) {
    for (int i = 0; i <= other.m_hashMod; ++i) {
        if (other.m_elem[i].hash != HASH_EMPTY) {
            insert(other.m_elem[i].key, other.m_elem[i].value);
        }
    }
}

template <class OPS, class Allocator>
int hkCachedHashMap<OPS, Allocator>::getCapacity() const {
    return m_hashMod + 1;
}

template <class OPS, class Allocator>
void hkCachedHashMap<OPS, Allocator>::reserve(int numElements) {
    if (numElements > m_hashMod + 1) {
        resizeTable(numElements);
    }
}
