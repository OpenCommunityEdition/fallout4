#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { class ChunkHeader; class ChunkList; }}

namespace hkbInternal {

namespace hks {

class GenericChunkHeader {
public:
    void setBlack() { m_flags |= 1; }
    void setWhite() { m_flags &= ~0x1; }
    int isBlack() const { return m_flags & 1; }
    int isWhite() const { return !isBlack(); }
    unsigned __int64 getSize() const { return m_flags >> 10; }
    hkbInternal::hks::AllocTypes getType() const { return static_cast<hkbInternal::hks::AllocTypes>((m_flags >> 2) & 0xff); }
    void setup(int color, hkbInternal::hks::AllocTypes type, unsigned __int64 size) { m_flags = (((size << 8) | type) << 2) | color; }
private:
    unsigned __int64 m_flags;  // 0x0
};

class ChunkHeader : public hkbInternal::hks::GenericChunkHeader {
public:
    void setNext(hkbInternal::hks::ChunkHeader * next) { m_next = next; }
    hkbInternal::hks::ChunkHeader * getNext() const { return m_next; }
private:
    hkbInternal::hks::ChunkHeader * m_next;  // 0x8
};

class ChunkList {
public:
    ChunkList();
    hkbInternal::hks::ChunkHeader * getStart() { return m_head.getNext(); }
    hkbInternal::hks::ChunkHeader * getStartPrev() { return &m_head; }
    int isStartPrev(const hkbInternal::hks::ChunkHeader * chunk) const { return chunk == &m_head; }

    void addToStart(hkbInternal::hks::ChunkHeader * chunk) {
        chunk->setNext(m_head.getNext());
        m_head.setNext(chunk);
    }

    void removeAfter(hkbInternal::hks::ChunkHeader * prev, hkbInternal::hks::ChunkHeader * chunk) { prev->setNext(chunk->getNext()); }
    void append(hkbInternal::hks::ChunkHeader * last, hkbInternal::hks::ChunkList & list) { last->setNext(list.getStart()); }

    void setList(hkbInternal::hks::ChunkList & list) {
        m_head.setNext(list.getStart());
        list.clearList();
    }

    void clearList() { m_head.setNext(0); }
private:
    hkbInternal::hks::ChunkHeader m_head;  // 0x0
};

}  // namespace hks

}  // namespace hkbInternal
