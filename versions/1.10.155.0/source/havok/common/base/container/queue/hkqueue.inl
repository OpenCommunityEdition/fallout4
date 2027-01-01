#pragma once
#include "havok/common/base/container/string/hkstring.h"

template <class T>
inline hkQueue<T>::hkQueue() : m_data(0), m_capacity(0), m_head(0), m_tail(0), m_elementsInUse(0) {}

template <class T>
inline hkQueue<T>::hkQueue(int capacity) : m_data(0), m_capacity(0), m_head(0), m_tail(0), m_elementsInUse(0) {
    setCapacity(capacity);
}

template <class T>
inline hkQueue<T>::~hkQueue() {
    releaseMemory();
}

template <class T>
inline hkBool hkQueue<T>::isEmpty() const {
    return m_elementsInUse == 0;
}

template <class T>
inline int hkQueue<T>::getSize() const {
    return m_elementsInUse;
}

template <class T>
inline int hkQueue<T>::getCapacity() const {
    return m_capacity;
}

template <class T>
inline const T *hkQueue<T>::getData() const {
    return m_data;
}

template <class T>
inline const T &hkQueue<T>::getElement(int i) const {
    int index = m_head + i;
    if (index >= m_capacity) {
        index -= m_capacity;
    }
    return m_data[index];
}

template <class T>
inline void hkQueue<T>::clear() {
    m_head = 0;
    m_tail = 0;
    m_elementsInUse = 0;
}

template <class T>
inline void hkQueue<T>::releaseMemory() {
    if (m_capacity) {
        hkDeallocateChunk<T>(m_data, m_capacity, 0);
    }
}

template <class T>
inline void hkQueue<T>::setCapacity(int capacity) {
    if (m_capacity < capacity) {
        if (2 * m_capacity >= capacity) {
            capacity = 2 * m_capacity;
        }
        T *data = hkAllocateChunk<T>(capacity, 0);
        if (data && m_data) {
            if (m_elementsInUse) {
                if (m_tail <= m_head) {
                    // the elements go around the end
                    const int numToEnd = m_capacity - m_head;
                    const int numFromStart = m_tail;
                    hkString::memCpy(data, m_data + m_head, numToEnd * sizeof(T));
                    hkString::memCpy(data + numToEnd, m_data, numFromStart * sizeof(T));
                } else {
                    hkString::memCpy(data, m_data + m_head, m_elementsInUse * sizeof(T));
                }
            }
            m_head = 0;
            m_tail = m_elementsInUse;
        }
        releaseMemory();
        m_data = data;
        m_capacity = capacity;
    }
}

template <class T>
inline void hkQueue<T>::increaseCapacity() {
    if (m_capacity == 0) {
        setCapacity(8);
    } else {
        setCapacity(2 * m_capacity);
    }
}

template <class T>
inline void hkQueue<T>::enqueue(const T &e) {
    if (m_elementsInUse >= m_capacity) {
        increaseCapacity();
    }
    if (m_tail == m_capacity) {
        m_tail = 0;
    }
    m_data[m_tail] = e;
    m_tail++;
    m_elementsInUse++;
}

template <class T>
inline void hkQueue<T>::enqueueInFront(const T &e) {
    if (m_elementsInUse >= m_capacity) {
        increaseCapacity();
    }
    if (m_head == 0) {
        m_head = m_capacity;
    }
    m_head--;
    m_data[m_head] = e;
    m_elementsInUse++;
}

template <class T>
inline void hkQueue<T>::dequeue(T &data) {
    data = m_data[m_head];
    m_head++;
    m_head = m_head == m_capacity ? 0 : m_head;
    m_elementsInUse--;
}

template <class T>
inline void hkQueue<T>::peek(T &data) const {
    data = m_data[m_head];
}

template <class T>
inline int hkQueue<T>::_getHead() const {
    return m_head;
}

template <class T>
inline int hkQueue<T>::_getTail() const {
    return m_tail;
}
