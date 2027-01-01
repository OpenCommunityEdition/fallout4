#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"

class hkThreadLocalBlockStreamAllocator;
template <class T> class hkBlockStream;

template <class T>
class hkBlockStream : public hkBlockStreamBase::Stream {
public:
    class Writer : public hkBlockStreamBase::Writer {
    public:
        T * write16(const T *);
        T * write16(const T *, int);
        T * write(const T *);
        T * write(const T *, int);
        T * advanceAndReserveNext(int, int);
        T * reserve(int numBytes);
        int getBlockBytesLeft() const;
        bool isValid();
    };
    class Reader : public hkBlockStreamBase::Reader {
    public:
        const T * advanceAndAccessNext(const T * thisElemSize);
        const T * advanceAndAccessNext(int thisElemSize);
        const T * access();
    };
    class Modifier : public hkBlockStreamBase::Modifier {
    public:
        T * advanceAndAccessNext(int thisElemSize);
        T * access();
    };
    class Consumer : public hkBlockStreamBase::Consumer {
        // TODO setToRange: DEPENDENT setToRange(hkThreadLocalBlockStreamAllocator *, hkBlockStream<T> *, hkBlockStream<T> *, const hkBlockStreamBase::Range *)
        // TODO setToRange: DEPENDENT setToRange(hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range *)
    public:
        const T * access();
        const T * consumeAndAccessNext(const T *);
        // TODO consumeAndAccessNext: const T * consumeAndAccessNext(DEPENDENT)
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBlockStream(const hkBlockStream<T> &);
    hkBlockStream();
    hkBlockStream(hkThreadLocalBlockStreamAllocator *, bool);
    ~hkBlockStream();
    void clearAndSteal(hkThreadLocalBlockStreamAllocator *, hkBlockStream<T> *);
};
