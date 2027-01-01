#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"

inline hknpIdxRange::hknpIdxRange(int start, int numElements) : m_start(start), m_numElements(numElements) {}

inline bool hknpIdxRange::isEmpty() const {
    return m_numElements == 0;
}

template <class TYPE>
inline void hknpGrid<TYPE>::setSize(int size) {
    m_entries.setSize(size);
    clearGrid();
}

template <class TYPE>
inline int hknpGrid<TYPE>::getSize() {
    return m_entries.getSize();
}

template <class TYPE>
inline void hknpGrid<TYPE>::clearGrid() {
    for (int i = 0; i < m_entries.getSize(); ++i) {
        m_entries[i].clearRange();
    }
}

// The first range of a cell is kept in the grid itself, the others in the stream of the writer, linked to it.
template <class TYPE>
template <class WRITER, class RANGE>
inline void hknpGrid<TYPE>::addRange(WRITER &writer, int index, const RANGE &range) {
    if (range.isEmpty()) {
        return;
    }
    TYPE *__restrict entry = &m_entries[index];
    if (entry->isEmpty()) {
        *entry = range;
    } else {
        RANGE *__restrict newRange = static_cast<RANGE *>(writer.reserveBytes(sizeof(RANGE)));
        *newRange = range;
        entry->appendPersistentRange(newRange);
        writer.advance(sizeof(RANGE));
    }
}
