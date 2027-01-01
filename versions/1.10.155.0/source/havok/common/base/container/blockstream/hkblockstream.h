#pragma once
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkThreadLocalBlockStreamAllocator;
template <class T> class hkBlockStream;
namespace hkBlockStreamBase { class Range; }

template <class T>
class hkBlockStream : public hkBlockStreamBase::Stream {
public:
    class Writer : public hkBlockStreamBase::Writer {
    public:
        T *write16(const T *);
        T *write16(const T *, int);
        T *write(const T *);
        T *write(const T *, int);
        T *advanceAndReserveNext(int, int);
        T *reserve(int numBytes);
        int getBlockBytesLeft() const;
        bool isValid();
    };
    class Reader : public hkBlockStreamBase::Reader {
    public:
        const T *advanceAndAccessNext(const T *thisElemSize);
        const T *advanceAndAccessNext(int thisElemSize);
        const T *access();
    };
    class Modifier : public hkBlockStreamBase::Modifier {
    public:
        T *advanceAndAccessNext(int thisElemSize);
        T *access();
    };
    class Consumer : public hkBlockStreamBase::Consumer {
    public:
        void setToRange(hkThreadLocalBlockStreamAllocator *, hkBlockStream<T> *, hkBlockStream<T> *, const hkBlockStreamBase::Range *);
        void setToRange(hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range *);
        const T *access();
        const T *consumeAndAccessNext(const T *);
        const T *consumeAndAccessNext(int);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBlockStream);
    hkBlockStream(const hkBlockStream<T> &);
    hkBlockStream();
    hkBlockStream(hkThreadLocalBlockStreamAllocator *, bool);
    ~hkBlockStream();
    void clearAndSteal(hkThreadLocalBlockStreamAllocator *, hkBlockStream<T> *);
};
