#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBlockStreamAllocator;
namespace hkBlockStreamBase { class Stream; struct Block; }

namespace hkBlockStreamBase {

struct Block {
    typedef unsigned short CountType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Block);
    Block();
    void setHeaderToZero();
    const void *begin() const;
    void *begin();
    const void *end() const;
    void *end();
    unsigned short getNumElements() const;
    unsigned short getBytesUsed() const;
    void setNumElements(unsigned short);
    void setBytesUsed(unsigned short);
    void atomicDecreaseElementCount(int);
protected:
    unsigned int m_numElementsAndBytesUsed;
public:
    int m_blockIndexInStream;
    hkBlockStreamBase::Block *m_next;
    hkBlockStreamAllocator *m_allocator;
    hkBlockStreamBase::Stream *m_blockStream;
    unsigned char m_data[4064];
};

}  // namespace hkBlockStreamBase
