#pragma once
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// A list of elements of different sizes in blocks of 4 KB. T has getSizeInBytes(), unless every function is given the sizes.
template <class T>
class hkBlockStream : public hkBlockStreamBase::Stream {
public:
    class Writer : public hkBlockStreamBase::Writer {
    public:
        T *write16(const T *__restrict data);
        T *write16(const T *__restrict data, int numBytes);
        template <class U> U *write16(const U *__restrict data, int numBytes);
        T *write(const T *data);
        T *write(const T *data, int numBytes);
        T *advanceAndReserveNext(int thisElemSize, int maxBytesNext);
        template <class U> U *reserve();
        template <class U> U *reserve(int numBytes);
        T *reserve(int numBytes);
        int getBlockBytesLeft() const;
        bool isValid();
    };
    class Reader : public hkBlockStreamBase::Reader {
    public:
        const T *advanceAndAccessNext(const T *__restrict thisElem);
        const T *advanceAndAccessNext(int thisElemSize);
        template <class U> const U *advanceAndAccessNext();
        template <class U> const U *advanceAndAccessNext(int thisElemSize);
        const T *access();
        template <class U> const U *access();
    };
    class Modifier : public hkBlockStreamBase::Modifier {
    public:
        T *advanceAndAccessNext(int thisElemSize);
        template <class U> U *advanceAndAccessNext(int thisElemSize);
        template <class U> U *batchAdvanceAndAccessNext(unsigned int count, int thisElemSize);
        T *access();
        template <class U> U *access();
    };
    class Consumer : public hkBlockStreamBase::Consumer {
    public:
        void setToRange(hkThreadLocalBlockStreamAllocator *allocator, hkBlockStream<T> *stream, hkBlockStream<T> *streamPpu, const hkBlockStreamBase::Range *range);
        void setToRange(hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range *);
        const T *access();
        const T *consumeAndAccessNext(const T *__restrict thisElem);
        const T *consumeAndAccessNext(int thisElemSize);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkBlockStream);
    hkBlockStream(const hkBlockStream<T> &);
    hkBlockStream();
    hkBlockStream(hkThreadLocalBlockStreamAllocator *, bool);
    ~hkBlockStream();
    void clearAndSteal(hkThreadLocalBlockStreamAllocator *allocator, hkBlockStream<T> *stream);
};

#include "havok/common/base/container/blockstream/hkblockstream.inl"
