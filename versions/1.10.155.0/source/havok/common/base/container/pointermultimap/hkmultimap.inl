#pragma once
#include "havok/common/base/container/pointermultimap/hkmultimap.h"

template <class KEY, class VAL, class OPS, class Allocator>
hkMultiMap<KEY, VAL, OPS, Allocator>::hkMultiMap() {
    const int capacity = 16;
    m_elem = Allocator().get(this).template _blockAlloc<Pair>(capacity);
    m_numElems = 0;
    m_hashMod = capacity - 1;
    if (m_elem) {
        clear();
    }
}

template <class KEY, class VAL, class OPS, class Allocator>
hkMultiMap<KEY, VAL, OPS, Allocator>::hkMultiMap(int numElements) {
    m_numElems = 0;
    const int minCapacity = numElements * 3;
    int capacity = 4;
    while (capacity < minCapacity) {
        capacity *= 2;
    }
    m_elem = Allocator().get(this).template _blockAlloc<Pair>(capacity);
    m_hashMod = capacity - 1;
    clear();
}

template <class KEY, class VAL, class OPS, class Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::findNumEntries(KEY key) const {
    int numEntries = 0;
    for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        if (OPS::equal(m_elem[i].key, key)) {
            numEntries++;
        }
    }
    return numEntries;
}

template <class KEY, class VAL, class OPS, class Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::findNumEntries(KEY key, VAL val) const {
    int numEntries = 0;
    for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        if (OPS::equal(m_elem[i].key, key) && m_elem[i].val == val) {
            numEntries++;
        }
    }
    return numEntries;
}

// What is behind a removed element moves, so the search begins again.
template <class KEY, class VAL, class OPS, class Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::removeAll(KEY key) {
    int numRemoved = 0;
    const unsigned int start = OPS::hash(key, m_hashMod);
    unsigned int i = start;
    while (OPS::isValid(m_elem[i].key)) {
        if (OPS::equal(m_elem[i].key, key)) {
            remove(reinterpret_cast<Dummy *>(static_cast<unsigned __int64>(i)));
            numRemoved++;
            i = start;
        } else {
            i = (i + 1) & m_hashMod;
        }
    }
    return numRemoved;
}

template <class KEY, class VAL, class OPS, class Allocator>
hkMultiMap<KEY, VAL, OPS, Allocator>::hkMultiMap(void *ptr, int sizeInBytes) {
    const int numElems = static_cast<int>(static_cast<unsigned int>(sizeInBytes) / sizeof(Pair));
    m_elem = static_cast<Pair *>(ptr);
    m_numElems = static_cast<int>(DONT_DEALLOCATE_FLAG);
    m_hashMod = numElems - 1;
    for (int i = 0; i < numElems; ++i) {
        OPS::invalidate(m_elem[i].key);
    }
}

template <class KEY, class VAL, class OPS, class Allocator>
void hkMultiMap<KEY, VAL, OPS, Allocator>::clear() {
    const int capacity = m_hashMod + 1;
    for (int i = 0; i < capacity; ++i) {
        OPS::invalidate(m_elem[i].key);
    }
    m_numElems &= static_cast<int>(DONT_DEALLOCATE_FLAG);
}

template <class KEY, class VAL, class OPS, class Allocator>
void hkMultiMap<KEY, VAL, OPS, Allocator>::swap(hkMultiMap<KEY, VAL, OPS, Allocator> &other) {
    Pair *elem = m_elem;
    const __int64 numElems = m_numElems;
    const __int64 hashMod = m_hashMod;
    m_elem = other.m_elem;
    m_numElems = other.m_numElems;
    m_hashMod = other.m_hashMod;
    other.m_elem = elem;
    other.m_numElems = static_cast<int>(numElems);
    other.m_hashMod = static_cast<int>(hashMod);
}

template <class KEY, class VAL, class OPS, class Allocator>
hkMultiMap<KEY, VAL, OPS, Allocator>::~hkMultiMap() {
    if ((m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG)) == 0) {
        Allocator().get(this).template _blockFree<Pair>(m_elem, m_hashMod + 1);
    }
}

template <class KEY, class VAL, class OPS, class Allocator>
void hkMultiMap<KEY, VAL, OPS, Allocator>::insert(KEY key, VAL val) {
    if (2 * getSize() > m_hashMod) {
        resizeTable(2 * m_hashMod + 2);
    }
    unsigned int i = OPS::hash(key, m_hashMod);
    while (OPS::isValid(m_elem[i].key)) {
        i = (i + 1) & m_hashMod;
    }
    m_numElems += 1;
    m_elem[i].key = key;
    m_elem[i].val = val;
}

template <class KEY, class VAL, class OPS, class Allocator>
hkResult hkMultiMap<KEY, VAL, OPS, Allocator>::tryInsert(KEY key, VAL val) {
    if (2 * getSize() > m_hashMod) {
        const hkResult res = resizeTable(2 * m_hashMod + 2);
        if (res != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    unsigned int i = OPS::hash(key, m_hashMod);
    while (OPS::isValid(m_elem[i].key)) {
        i = (i + 1) & m_hashMod;
    }
    m_numElems += 1;
    m_elem[i].key = key;
    m_elem[i].val = val;
    return HK_SUCCESS;
}

template <class KEY, class VAL, class OPS, class Allocator>
Dummy *hkMultiMap<KEY, VAL, OPS, Allocator>::findKey(KEY key) const {
    for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        if (OPS::equal(m_elem[i].key, key)) {
            return reinterpret_cast<Dummy *>(static_cast<unsigned __int64>(i));
        }
    }
    return reinterpret_cast<Dummy *>(static_cast<__int64>(m_hashMod + 1));
}

template <class KEY, class VAL, class OPS, class Allocator>
Dummy *hkMultiMap<KEY, VAL, OPS, Allocator>::findKeyWithValue(KEY key, VAL val) const {
    for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        const Pair &p = m_elem[i];
        if (OPS::equal(p.key, key) && p.val == val) {
            return reinterpret_cast<Dummy *>(static_cast<unsigned __int64>(i));
        }
    }
    return reinterpret_cast<Dummy *>(static_cast<__int64>(m_hashMod + 1));
}

template <class KEY, class VAL, class OPS, class Allocator>
Dummy *hkMultiMap<KEY, VAL, OPS, Allocator>::findOrInsertKey(KEY key, VAL val) {
    if (2 * (m_numElems + 1) > m_hashMod) {
        resizeTable(2 * m_hashMod + 2);
    }
    for (unsigned int i = OPS::hash(key, m_hashMod);; i = (i + 1) & m_hashMod) {
        if (OPS::equal(m_elem[i].key, key)) {
            return reinterpret_cast<Dummy *>(static_cast<unsigned __int64>(i));
        }
        if (!OPS::isValid(m_elem[i].key)) {
            m_elem[i].key = key;
            m_elem[i].val = val;
            m_numElems += 1;
            return reinterpret_cast<Dummy *>(static_cast<unsigned __int64>(i));
        }
    }
}

template <class KEY, class VAL, class OPS, class Allocator>
hkResult hkMultiMap<KEY, VAL, OPS, Allocator>::get(KEY key, VAL *out) const {
    Dummy *it = findKey(key);
    if (isValid(it)) {
        *out = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template <class KEY, class VAL, class OPS, class Allocator>
VAL hkMultiMap<KEY, VAL, OPS, Allocator>::getWithDefault(KEY key, VAL def) const {
    for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        if (OPS::equal(m_elem[i].key, key)) {
            return m_elem[i].val;
        }
    }
    return def;
}

template <class KEY, class VAL, class OPS, class Allocator>
void hkMultiMap<KEY, VAL, OPS, Allocator>::remove(Dummy *it) {
    unsigned int i = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(it));
    m_numElems--;
    OPS::invalidate(m_elem[i].key);

    // the first element of the run that i was in
    unsigned int lo = (i + m_hashMod) & m_hashMod;
    while (OPS::isValid(m_elem[lo].key)) {
        lo = (lo + m_hashMod) & m_hashMod;
    }
    lo = (lo + 1) & m_hashMod;

    // elements behind the hole move into it, unless that were before the place where their search begins
    for (unsigned int j = (i + 1) & m_hashMod; OPS::isValid(m_elem[j].key); j = (j + 1) & m_hashMod) {
        const unsigned int hash = OPS::hash(m_elem[j].key, m_hashMod);
        if ((j >= lo && hash > i) || (j < i && (hash > i || hash <= j)) || (hash > i && hash < lo)) {
            continue;
        }
        m_elem[i].key = m_elem[j].key;
        m_elem[i].val = m_elem[j].val;
        OPS::invalidate(m_elem[j].key);
        i = j;
    }
}

template <class KEY, class VAL, class OPS, class Allocator>
hkResult hkMultiMap<KEY, VAL, OPS, Allocator>::remove(KEY key) {
    Dummy *it = findKey(key);
    if (isValid(it)) {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template <class KEY, class VAL, class OPS, class Allocator>
hkResult hkMultiMap<KEY, VAL, OPS, Allocator>::remove(KEY key, VAL val) {
    Dummy *it = findKeyWithValue(key, val);
    if (isValid(it)) {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template <class KEY, class VAL, class OPS, class Allocator>
void hkMultiMap<KEY, VAL, OPS, Allocator>::reserve(int numElements) {
    const int minCapacity = numElements * 3;
    int capacity = 4;
    while (capacity < minCapacity) {
        capacity *= 2;
    }
    resizeTable(capacity);
}

template <class KEY, class VAL, class OPS, class Allocator>
hkResult hkMultiMap<KEY, VAL, OPS, Allocator>::resizeTable(int newcap) {
    const int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
    const int oldcap = m_hashMod + 1;
    Pair *oldelem = m_elem;
    Pair *p = Allocator().get(this).template _blockAlloc<Pair>(newcap);
    if (p == 0) {
        return HK_FAILURE;
    }
    m_elem = p;
    for (int i = 0; i < newcap; ++i) {
        OPS::invalidate(m_elem[i].key);
    }
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldcap; ++i) {
        if (OPS::isValid(oldelem[i].key)) {
            insert(oldelem[i].key, oldelem[i].val);
        }
    }
    if (dontDeallocate == 0) {
        Allocator().get(this).template _blockFree<Pair>(oldelem, oldcap);
    }
    return HK_SUCCESS;
}

template <class KEY, class VAL, class OPS, class Allocator>
hkBool hkMultiMap<KEY, VAL, OPS, Allocator>::isOk() const {
    for (int i = 0; i <= m_hashMod; ++i) {
        if (OPS::isValid(m_elem[i].key)) {
            unsigned int j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key)) {
                j = (j + 1) & m_hashMod;
            }
        }
    }
    return true;
}

template <class KEY, class VAL, class OPS, class Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::getSizeInBytesFor(int numOfKeys) {
    int capacity = 4;
    while (capacity < numOfKeys) {
        capacity *= 2;
    }
    return capacity * 2 * static_cast<int>(sizeof(Pair));
}

template <class KEY, class VAL, class OPS, class Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::getMemSize() const {
    return (m_hashMod + 1) * static_cast<int>(sizeof(Pair));
}
