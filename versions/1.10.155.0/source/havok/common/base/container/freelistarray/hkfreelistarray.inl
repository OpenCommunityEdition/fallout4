#pragma once

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline hkFreeListArray<T, INDEX, GROWTH, OPS>::hkFreeListArray() : m_firstFree(-1) {}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline hkFreeListArray<T, INDEX, GROWTH, OPS>::~hkFreeListArray() {
    clear();
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline void hkFreeListArray<T, INDEX, GROWTH, OPS>::clear() {
    _clear(hkTrait::TraitBool<OperationsImplementIsEmpty::val>());
}

// The list of the free elements tells which ones are not used.
template <class T, class INDEX, int GROWTH, class OPS>
__forceinline void hkFreeListArray<T, INDEX, GROWTH, OPS>::_clear(CanNotCheckForEmpty) {
    hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int> > > isFree(m_elements.getSize(), hkBitFieldValue::ZERO);
    while (m_firstFree != -1) {
        isFree.set(m_firstFree);
        m_firstFree = OPS::getNext(m_elements[m_firstFree].m_pod);
    }
    for (int i = 0; i < m_elements.getSize(); ++i) {
        if (!isFree.get(i)) {
            m_elements[i].m_pod.~T();
        }
    }
    m_elements.clear();
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline void hkFreeListArray<T, INDEX, GROWTH, OPS>::_clear(CanCheckForEmpty) {
    for (int i = 0; i < m_elements.getSize(); ++i) {
        T &t = m_elements[i].m_pod;
        if (!OPS::isEmpty(t)) {
            t.~T();
        }
    }
    m_elements.clear();
}

template <class T, class INDEX, int GROWTH, class OPS>
inline void hkFreeListArray<T, INDEX, GROWTH, OPS>::grow(int growth) {
    const int oldSize = m_elements.getSize();
    const int newSize = hkMath::max2(oldSize ? oldSize * 2 : 1, oldSize + growth);
    const int numNew = newSize - oldSize;
    m_elements.reserveExactly(newSize);
    m_elements.expandByUnchecked(numNew);
    const int last = newSize - 1;
    for (int i = oldSize; i <= last; ++i) {
        T &t = (*this)[INDEX(i)];
        OPS::setEmpty(t, i < last ? i + 1 : m_firstFree);
    }
    m_firstFree = oldSize;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline INDEX hkFreeListArray<T, INDEX, GROWTH, OPS>::allocate() {
    if (m_firstFree < 0) {
        grow(GROWTH);
    }
    const int index = m_firstFree;
    T &t = (*this)[INDEX(index)];
    m_firstFree = OPS::getNext(t);
    ::new (reinterpret_cast<hkPlacementNewArg *>(&t)) T;
    return INDEX(index);
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline INDEX hkFreeListArray<T, INDEX, GROWTH, OPS>::allocate(const T &t) {
    if (m_firstFree < 0) {
        grow(GROWTH);
    }
    const int index = m_firstFree;
    T &element = (*this)[INDEX(index)];
    m_firstFree = OPS::getNext(element);
    ::new (reinterpret_cast<hkPlacementNewArg *>(&element)) T(t);
    return INDEX(index);
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline void hkFreeListArray<T, INDEX, GROWTH, OPS>::release(INDEX index) {
    T &t = (*this)[index];
    t.~T();
    OPS::setEmpty(t, m_firstFree);
    m_firstFree = index.value();
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline const T &hkFreeListArray<T, INDEX, GROWTH, OPS>::operator[](INDEX index) const {
    return m_elements[index.value()].m_pod;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline T &hkFreeListArray<T, INDEX, GROWTH, OPS>::operator[](INDEX index) {
    return m_elements[index.value()].m_pod;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline unsigned int hkFreeListArray<T, INDEX, GROWTH, OPS>::isAllocated(INDEX index) const {
    return _isAllocated(index, hkTrait::TraitBool<OperationsImplementIsEmpty::val>());
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline unsigned int hkFreeListArray<T, INDEX, GROWTH, OPS>::isFull() const {
    return m_firstFree == -1;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline unsigned int hkFreeListArray<T, INDEX, GROWTH, OPS>::_isAllocated(INDEX index, CanNotCheckForEmpty) const {
    for (int i = m_firstFree; i != -1; i = OPS::getNext(m_elements[i].m_pod)) {
        if (i == static_cast<int>(index.value())) {
            return 0;
        }
    }
    return 1;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline unsigned int hkFreeListArray<T, INDEX, GROWTH, OPS>::_isAllocated(INDEX index, CanCheckForEmpty) const {
    return !OPS::isEmpty((*this)[index]);
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline int hkFreeListArray<T, INDEX, GROWTH, OPS>::getCapacity() const {
    return m_elements.getSize();
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline const T *hkFreeListArray<T, INDEX, GROWTH, OPS>::getBuffer() const {
    return &m_elements.begin()->m_pod;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline INDEX hkFreeListArray<T, INDEX, GROWTH, OPS>::getMaxIndex() const {
    return INDEX(m_elements.getSize() - 1);
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline const T &hkFreeListArray<T, INDEX, GROWTH, OPS>::getAtWithCache(INDEX index) const {
    return (*this)[index];
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline const hkArray<T, hkContainerHeapAllocator> &hkFreeListArray<T, INDEX, GROWTH, OPS>::getStorage() const {
    return reinterpret_cast<const hkArray<T, hkContainerHeapAllocator> &>(m_elements);
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline hkFreeListArray<T, INDEX, GROWTH, OPS>::Iterator::Iterator(const hkFreeListArray<T, INDEX, GROWTH, OPS> &fla) : m_freeListArray(fla), m_index(-1) {
    next();
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline void hkFreeListArray<T, INDEX, GROWTH, OPS>::Iterator::next() {
    const int capacity = m_freeListArray.getCapacity();
    for (m_index++; m_index < capacity; m_index++) {
        if (m_freeListArray.isAllocated(getIndex())) {
            return;
        }
    }
    m_index = -1;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline bool hkFreeListArray<T, INDEX, GROWTH, OPS>::Iterator::isValid() const {
    return m_index != -1;
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline INDEX hkFreeListArray<T, INDEX, GROWTH, OPS>::Iterator::getIndex() const {
    return INDEX(m_index);
}

template <class T, class INDEX, int GROWTH, class OPS>
__forceinline const T &hkFreeListArray<T, INDEX, GROWTH, OPS>::Iterator::getValue() const {
    return m_freeListArray[getIndex()];
}
