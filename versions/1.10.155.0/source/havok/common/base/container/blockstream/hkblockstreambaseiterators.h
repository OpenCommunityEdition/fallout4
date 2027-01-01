#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkThreadLocalBlockStreamAllocator;
namespace hkBlockStreamBase { class Range; class Stream; struct Block; }

namespace hkBlockStreamBase {

class Reader {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Reader);
    Reader();
    ~Reader();
    int getNumUnreadElementsInThisBlock() const;
    void setEmpty();
    void setToStartOfStream(const hkBlockStreamBase::Stream *);
    void setToRange(const hkBlockStreamBase::Range *);
    int getBlockBytesLeft() const;
    void initSpu(int dmaGroup, int numActiveBlocks, const char *what);
    void exitSpu();
protected:
    const void *advanceAndAccessNext(int thisElemSize);
    const void *access();
    const void *advanceToNewBlock();
    const hkBlockStreamBase::Block *m_currentBlock;
    const char *m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
};

class Writer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Writer);
    Writer();
    ~Writer();
    void setToStartOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    void setToEndOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    void advance(int);
    int getBlockBytesLeft() const;
    void batchReserveAndAdvance(int, int);
    void finalize();
    int getTotalNumElems();
    hkBlockStreamBase::Block *getCurrentBlock() const;
protected:
    void setCurrentBlockFull();
public:
    void *reserveBytes(int);
protected:
    void *allocateAndAccessNewBlock();
    void *advanceAndReserveNext(int, int);
    void finalizeLastBlock(hkBlockStreamBase::Block *, hkBlockStreamBase::Block *, int, int);
public:
    hkBlockStreamBase::Stream *m_blockStream;
protected:
    hkBlockStreamBase::Block *m_currentBlock;
    int m_currentByteLocation;
    int m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator *m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;
};

class Consumer : public hkBlockStreamBase::Reader {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Consumer);
    Consumer();
    void setToStartOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *, hkBlockStreamBase::Stream *);
    void setToRange(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *, hkBlockStreamBase::Stream *, const hkBlockStreamBase::Range *);
protected:
    const void *consumeAndAccessNext(int);
    const void *freeAndAdvanceToNewBlock();
    hkBlockStreamBase::Block *getCurrentBlock();
    char *getCurrentByteLocation();
    hkBlockStreamBase::Stream *m_blockStream;
    int m_numElementsToFreeInThisBlock;
    hkThreadLocalBlockStreamAllocator *m_allocator;
};

class RandomAccessConsumer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RandomAccessConsumer);
    RandomAccessConsumer(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    ~RandomAccessConsumer();
    void consume(hkBlockStreamBase::Block *, int);
protected:
    void consumeCurrentBlock();
    hkBlockStreamBase::Stream *m_blockStream;
    int m_debugOffset;
    hkThreadLocalBlockStreamAllocator *m_allocator;
    hkBlockStreamBase::Block *m_currentBlock;
    int m_numElementsToFreeInCurrentBlock;
};

class Modifier : public hkBlockStreamBase::Reader {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Modifier);
    Modifier();
    void setToStartOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *, hkBlockStreamBase::Stream *);
    void setToRange(const hkBlockStreamBase::Range *range);
protected:
    void *advanceAndAccessNext(int thisElemSize);
    void *batchAdvanceAndAccessNext(unsigned int count, int thisElemSize);
    void *access();
    void *advanceToNewBlock();
    hkBlockStreamBase::Block *getCurrentBlock();
    char *getCurrentByteLocation();
    hkThreadLocalBlockStreamAllocator *m_allocator;
};

}  // namespace hkBlockStreamBase
