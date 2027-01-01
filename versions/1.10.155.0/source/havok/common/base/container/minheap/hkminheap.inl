#pragma once

template <class T, class OPS>
int hkMinHeap<T, OPS>::upHeap(int index) {
    int parent = getParent(index);
    while (parent >= 0 && !OPS::lessThan(m_contents[parent], m_contents[index])) {
        OPS::swap(m_contents[index], m_contents[parent]);
        OPS::setIndex(m_contents[index], index);
        index = parent;
        parent = getParent(index);
    }
    OPS::setIndex(m_contents[index], index);
    return index;
}

template <class T, class OPS>
void hkMinHeap<T, OPS>::addEntry(const T &in) {
    const int index = m_contents.getSize();
    OPS::setIndex(in, index);
    m_contents.pushBack(in);
    upHeap(index);
}

template <class T, class OPS>
int hkMinHeap<T, OPS>::_getSmallerChild(int index) const {
    const int left = getLeftChild(index);
    const int right = getRightChild(index);
    if (right >= m_contents.getSize()) {
        return left;
    }
    return OPS::lessThan(m_contents[left], m_contents[right]) ? left : right;
}

template <class T, class OPS>
int hkMinHeap<T, OPS>::setEntry(int index, const T &in) {
    const unsigned int isLess = OPS::lessThan(in, m_contents[index]);
    m_contents[index] = in;
    OPS::setIndex(m_contents[index], index);
    return isLess ? upHeap(index) : downHeap(index);
}

template <class T, class OPS>
int hkMinHeap<T, OPS>::downHeap(int index) {
    const int size = m_contents.getSize();
    int child = _getSmallerChild(index);
    while (child < size && OPS::lessThan(m_contents[child], m_contents[index])) {
        OPS::swap(m_contents[index], m_contents[child]);
        OPS::setIndex(m_contents[index], index);
        index = child;
        child = _getSmallerChild(index);
    }
    OPS::setIndex(m_contents[index], index);
    return index;
}

template <class T, class OPS>
void hkMinHeap<T, OPS>::removeEntry(int index) {
    const int last = m_contents.getSize() - 1;
    if (index == last) {
        m_contents.popBack();
        return;
    }
    T *contents = m_contents.begin();
    const unsigned int isLess = OPS::lessThan(contents[last], contents[index]);
    contents[index] = contents[last];
    OPS::setIndex(contents[index], index);
    m_contents.popBack();
    if (isLess) {
        upHeap(index);
    } else {
        downHeap(index);
    }
}

template <class T, class OPS>
unsigned int hkMinHeap<T, OPS>::isOk() const {
    for (int i = 1; i < m_contents.getSize(); ++i) {
        if (OPS::lessThan(m_contents[i], m_contents[getParent(i)]) || !OPS::hasIndex(m_contents[i], i)) {
            return 0;
        }
    }
    return 1;
}
