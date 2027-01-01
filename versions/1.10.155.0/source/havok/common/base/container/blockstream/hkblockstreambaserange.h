#pragma once
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

namespace hkBlockStreamBase {

// Some of the elements of a stream.
class __declspec(align(16)) Range {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Range);
    Range();
    void clearRange();
    bool isEmpty() const;
    int getNumElements() const { return m_numElements; }
    void setStartPoint(const hkBlockStreamBase::Writer *__restrict writer);
    void setEndPoint(const hkBlockStreamBase::Writer *);
    void setStartPointExclusive(hkBlockStreamBase::Writer *__restrict writer);
    void setEndPointExclusive(hkBlockStreamBase::Writer *__restrict writer);
    void setEntireStream(hkBlockStreamBase::Stream *__restrict stream);
    static hkBool compareRange(const hkBlockStreamBase::Range &, const hkBlockStreamBase::Range &);
    hkBlockStreamBase::Block *m_startBlock;
    unsigned short m_startByteLocation;
    unsigned short m_startBlockNumElements;
    int m_numElements;
};

class LinkedRange : public hkBlockStreamBase::Range {
public:
    LinkedRange();
    void clearRange();
    int getLinkedNumElements() const;

    template <class RANGE>
    void appendPersistentRange(RANGE *range);

    hkBlockStreamBase::LinkedRange *m_next;
};

}  // namespace hkBlockStreamBase

#include "havok/common/base/container/blockstream/hkblockstreambaserange.inl"
