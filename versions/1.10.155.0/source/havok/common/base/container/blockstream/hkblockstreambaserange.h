#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
namespace hkBlockStreamBase { class LinkedRange; class Range; class Stream; class Writer; struct Block; }

namespace hkBlockStreamBase {

class __declspec(align(16)) Range {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Range);
    Range();
    void clearRange();
    bool isEmpty() const;
    int getNumElements() const;
    void setStartPoint(const hkBlockStreamBase::Writer *);
    void setEndPoint(const hkBlockStreamBase::Writer *);
    void setStartPointExclusive(hkBlockStreamBase::Writer *);
    void setEndPointExclusive(hkBlockStreamBase::Writer *);
    void setEntireStream(hkBlockStreamBase::Stream *);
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
    hkBlockStreamBase::LinkedRange *m_next;
};

}  // namespace hkBlockStreamBase
