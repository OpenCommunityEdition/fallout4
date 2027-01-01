#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkThreadLocalBlockStreamAllocator;
namespace hkBlockStreamBase { class Range; class Stream; struct Block; }

namespace hkBlockStreamBase {

class Reader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Reader();
    ~Reader();
    int getNumUnreadElementsInThisBlock() const;
    void setEmpty();
    void setToStartOfStream(const hkBlockStreamBase::Stream *);
    void setToRange(const hkBlockStreamBase::Range *);
    int getBlockBytesLeft() const;
    void initSpu(int dmaGroup, int numActiveBlocks, const char * what);
    void exitSpu();
protected:
    const void * advanceAndAccessNext(int thisElemSize);
    const void * access();
    const void * advanceToNewBlock();
    const hkBlockStreamBase::Block * m_currentBlock;  // 0x0
    const char * m_currentByteLocation;  // 0x8
    int m_numElementsToReadInOtherBlocks;  // 0x10
    int m_numElementsToReadInThisBlock;  // 0x14
};

class Writer {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Writer();
    ~Writer();
    void setToStartOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    void setToEndOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    void advance(int);
    int getBlockBytesLeft() const;
    void batchReserveAndAdvance(int, int);
    void finalize();
    int getTotalNumElems();
    hkBlockStreamBase::Block * getCurrentBlock() const;
protected:
    void setCurrentBlockFull();
public:
    void * reserveBytes(int);
protected:
    void * allocateAndAccessNewBlock();
    void * advanceAndReserveNext(int, int);
    void finalizeLastBlock(hkBlockStreamBase::Block *, hkBlockStreamBase::Block *, int, int);
public:
    hkBlockStreamBase::Stream * m_blockStream;  // 0x0
protected:
    hkBlockStreamBase::Block * m_currentBlock;  // 0x8
    int m_currentByteLocation;  // 0x10
    int m_currentBlockNumElems;  // 0x14
    hkThreadLocalBlockStreamAllocator * m_tlAllocator;  // 0x18
    hkBool m_finalized;  // 0x20
    int m_accessSize;  // 0x24
};

class Consumer : public hkBlockStreamBase::Reader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Consumer();
    void setToStartOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *, hkBlockStreamBase::Stream *);
    void setToRange(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *, hkBlockStreamBase::Stream *, const hkBlockStreamBase::Range *);
protected:
    const void * consumeAndAccessNext(int);
    const void * freeAndAdvanceToNewBlock();
    hkBlockStreamBase::Block * getCurrentBlock();
    char * getCurrentByteLocation();
    hkBlockStreamBase::Stream * m_blockStream;  // 0x18
    int m_numElementsToFreeInThisBlock;  // 0x20
    hkThreadLocalBlockStreamAllocator * m_allocator;  // 0x28
};

class RandomAccessConsumer {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    RandomAccessConsumer(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *);
    ~RandomAccessConsumer();
    void consume(hkBlockStreamBase::Block *, int);
protected:
    void consumeCurrentBlock();
    hkBlockStreamBase::Stream * m_blockStream;  // 0x0
    int m_debugOffset;  // 0x8
    hkThreadLocalBlockStreamAllocator * m_allocator;  // 0x10
    hkBlockStreamBase::Block * m_currentBlock;  // 0x18
    int m_numElementsToFreeInCurrentBlock;  // 0x20
};

class Modifier : public hkBlockStreamBase::Reader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    Modifier();
    void setToStartOfStream(hkThreadLocalBlockStreamAllocator *, hkBlockStreamBase::Stream *, hkBlockStreamBase::Stream *);
    void setToRange(const hkBlockStreamBase::Range * range);
protected:
    void * advanceAndAccessNext(int thisElemSize);
    void * batchAdvanceAndAccessNext(unsigned int count, int thisElemSize);
    void * access();
    void * advanceToNewBlock();
    hkBlockStreamBase::Block * getCurrentBlock();
    char * getCurrentByteLocation();
    hkThreadLocalBlockStreamAllocator * m_allocator;  // 0x18
};

}  // namespace hkBlockStreamBase
