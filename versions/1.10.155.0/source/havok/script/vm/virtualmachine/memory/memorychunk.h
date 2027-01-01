#pragma once
#include "havok/havokenums.h"

namespace hkbInternal { namespace hks { class ChunkHeader; class ChunkList; }}

namespace hkbInternal {

namespace hks {

class GenericChunkHeader {
public:
    void setBlack();
    void setWhite();
    int isBlack() const;
    int isWhite() const;
    unsigned __int64 getSize() const;
    hkbInternal::hks::AllocTypes getType() const;
    void setup(int, hkbInternal::hks::AllocTypes, unsigned __int64);
private:
    unsigned __int64 m_flags;  // 0x0
};

class ChunkHeader : public hkbInternal::hks::GenericChunkHeader {
public:
    void setNext(hkbInternal::hks::ChunkHeader *);
    hkbInternal::hks::ChunkHeader * getNext() const;
private:
    hkbInternal::hks::ChunkHeader * m_next;  // 0x8
};

class ChunkList {
public:
    ChunkList();
    hkbInternal::hks::ChunkHeader * getStart();
    hkbInternal::hks::ChunkHeader * getStartPrev();
    int isStartPrev(const hkbInternal::hks::ChunkHeader *) const;
    void addToStart(hkbInternal::hks::ChunkHeader *);
    void removeAfter(hkbInternal::hks::ChunkHeader *, hkbInternal::hks::ChunkHeader *);
    void append(hkbInternal::hks::ChunkHeader *, hkbInternal::hks::ChunkList &);
    void setList(hkbInternal::hks::ChunkList &);
    void clearList();
private:
    hkbInternal::hks::ChunkHeader m_head;  // 0x0
};

}  // namespace hks

}  // namespace hkbInternal
