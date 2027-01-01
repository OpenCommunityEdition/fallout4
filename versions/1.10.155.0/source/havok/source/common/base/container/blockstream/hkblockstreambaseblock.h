#pragma once

class hkBlockStreamAllocator;
namespace hkBlockStreamBase { class Stream; struct Block; }

namespace hkBlockStreamBase {

struct Block {
    typedef unsigned short CountType;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Block();
    void setHeaderToZero();
    const void * begin() const;
    void * begin();
    const void * end() const;
    void * end();
    unsigned short getNumElements() const;
    unsigned short getBytesUsed() const;
    void setNumElements(unsigned short);
    void setBytesUsed(unsigned short);
    void atomicDecreaseElementCount(int);
protected:
    unsigned int m_numElementsAndBytesUsed;  // 0x0
public:
    int m_blockIndexInStream;  // 0x4
    hkBlockStreamBase::Block * m_next;  // 0x8
    hkBlockStreamAllocator * m_allocator;  // 0x10
    hkBlockStreamBase::Stream * m_blockStream;  // 0x18
    unsigned char m_data[4064];  // 0x20
};

}  // namespace hkBlockStreamBase
