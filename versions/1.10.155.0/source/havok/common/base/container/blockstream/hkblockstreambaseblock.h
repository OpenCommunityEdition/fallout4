#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"

class hkBlockStreamAllocator;
namespace hkBlockStreamBase { class Stream; class Writer; }

namespace hkBlockStreamBase {

// 4 KB: a header of 32 bytes and the elements, which follow each other without gaps and can differ in size.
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
    void setNumElements(unsigned short num);
    void setBytesUsed(unsigned short bytes);
    void atomicDecreaseElementCount(int num);
protected:
    friend class Writer;
    unsigned int m_numElementsAndBytesUsed;
public:
    int m_blockIndexInStream;
    hkBlockStreamBase::Block *m_next;
    hkBlockStreamAllocator *m_allocator;
    hkBlockStreamBase::Stream *m_blockStream;
    unsigned char m_data[4064];
};

}  // namespace hkBlockStreamBase

#include "havok/common/base/container/blockstream/hkblockstreambaseblock.inl"
