#pragma once

class hkBool;
namespace hkBlockStreamBase { class LinkedRange; class Range; class Stream; class Writer; struct Block; }

namespace hkBlockStreamBase {

class Range {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    hkBlockStreamBase::Block * m_startBlock;  // 0x0
    unsigned short m_startByteLocation;  // 0x8
    unsigned short m_startBlockNumElements;  // 0xa
    int m_numElements;  // 0xc
};

class LinkedRange : public hkBlockStreamBase::Range {
public:
    LinkedRange();
    void clearRange();
    int getLinkedNumElements() const;
    hkBlockStreamBase::LinkedRange * m_next;  // 0x10
};

}  // namespace hkBlockStreamBase
