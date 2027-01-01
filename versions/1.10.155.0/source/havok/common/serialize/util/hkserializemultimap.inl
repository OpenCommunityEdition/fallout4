#pragma once

template <class KEY, class VAL, class MAP>
int hkSerializeMultiMap<KEY, VAL, MAP>::getFreeIndex() {
    int index;
    if (m_freeChainStart != -1) {
        index = m_freeChainStart;
        m_freeChainStart = m_valueChain[index].next;
    } else {
        index = m_valueChain.getSize();
        m_valueChain.expandOne();
    }
    return index;
}

template <class KEY, class VAL, class MAP>
int hkSerializeMultiMap<KEY, VAL, MAP>::getFirstIndex(KEY key) const {
    return m_indexMap.getWithDefault(key, -1);
}

template <class KEY, class VAL, class MAP>
unsigned int hkSerializeMultiMap<KEY, VAL, MAP>::insert(KEY key, const VAL &value) {
    const int firstIndex = m_indexMap.getWithDefault(key, -1);
    const int index = getFreeIndex();
    Value &v = m_valueChain[index];
    v.value = value;
    v.next = firstIndex;
    return m_indexMap.insert(key, index);
}

template <class KEY, class VAL, class MAP>
int hkSerializeMultiMap<KEY, VAL, MAP>::addPendingValue(const VAL &value, int oldIndex) {
    const int index = getFreeIndex();
    Value &v = m_valueChain[index];
    v.value = value;
    v.next = oldIndex;
    return index;
}

template <class KEY, class VAL, class MAP>
void hkSerializeMultiMap<KEY, VAL, MAP>::realizePendingKey(KEY key, int index) {
    m_indexMap.insert(key, index);
}

template <class KEY, class VAL, class MAP>
void hkSerializeMultiMap<KEY, VAL, MAP>::clear() {
    m_valueChain.clear();
    m_indexMap.clear();
    m_freeChainStart = -1;
}

// Returns the index of the element after the removed one. That is the same index if it took the place of the removed one.
template <class KEY, class VAL, class MAP>
int hkSerializeMultiMap<KEY, VAL, MAP>::removeByIndex(KEY key, int index) {
    int nextIndex = m_valueChain[index].next;
    int freeIndex = nextIndex;
    if (nextIndex != -1) {
        m_valueChain[index] = m_valueChain[nextIndex];
        nextIndex = index;
    } else {
        Dummy *it = m_indexMap.findKey(key);
        freeIndex = m_indexMap.getValue(it);
        if (freeIndex == index) {
            m_indexMap.setValue(it, -1);
            freeIndex = index;
        } else if (m_valueChain[freeIndex].next == index) {
            m_valueChain[freeIndex].next = -1;
            freeIndex = index;
        } else {
            m_indexMap.setValue(it, m_valueChain[freeIndex].next);
            m_valueChain[index].value = m_valueChain[freeIndex].value;
        }
    }
    m_valueChain[freeIndex].next = m_freeChainStart;
    m_freeChainStart = freeIndex;
    return nextIndex;
}

template <class KEY, class VAL, class MAP>
void hkSerializeMultiMap<KEY, VAL, MAP>::removeByValue(KEY key, const VAL &value) {
    for (int i = getFirstIndex(key); i != -1; i = getNextIndex(i)) {
        if (m_valueChain[i].value == value) {
            removeByIndex(key, i);
            return;
        }
    }
}

template <class KEY, class VAL, class MAP>
void hkSerializeMultiMap<KEY, VAL, MAP>::removeKey(KEY key) {
    Dummy *it = m_indexMap.findKey(key);
    const int firstIndex = m_indexMap.getValue(it);
    m_indexMap.remove(it);
    if (firstIndex != -1) {
        int lastIndex = firstIndex;
        while (m_valueChain[lastIndex].next != -1) {
            lastIndex = m_valueChain[lastIndex].next;
        }
        m_valueChain[lastIndex].next = m_freeChainStart;
        m_freeChainStart = firstIndex;
    }
}

template <class KEY, class VAL, class MAP>
void hkSerializeMultiMap<KEY, VAL, MAP>::changeKey(KEY oldKey, KEY newKey) {
    Dummy *it = m_indexMap.findKey(oldKey);
    const int firstIndex = m_indexMap.getValue(it);
    m_indexMap.remove(it);
    m_indexMap.insert(newKey, firstIndex);
}
