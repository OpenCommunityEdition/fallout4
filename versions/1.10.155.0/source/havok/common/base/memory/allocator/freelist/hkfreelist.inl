#pragma once

inline void *hkFreeList::alloc() {
    Element *head = m_free;
    if (head) {
        m_numFreeElements--;
        m_free = head->m_next;
        return head;
    }
    if (m_top >= m_blockEnd) {
        return addSpace();
    }
    m_numFreeElements--;
    void *p = m_top;
    m_top += m_elementSize;
    return p;
}

inline void hkFreeList::free(void *p) {
    m_numFreeElements++;
    Element *element = static_cast<Element *>(p);
    element->m_next = m_free;
    m_free = element;
}

inline void hkFreeList::garbageCollect() {
    findGarbage();
    freeAllFreeBlocks();
}
