#pragma once
#include "havok/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

struct hkStructuredBinaryStream {
    enum HeadType {
        BRANCH,
        VALUE,
        ARRAY,
    };
    struct DefaultSerializer {
    };
    struct WriterStream {
        WriterStream(hkArray<unsigned char, hkContainerHeapAllocator> &);
        void *expandBy(int);
        int getUsed() const;
        void *access(int);
    protected:
        hkArray<unsigned char, hkContainerHeapAllocator> &m_buffer;
    };
    struct FixedWriterStream {
        FixedWriterStream(void *, int);
        void *expandBy(int);
        int getUsed() const;
        void *access(int);
    protected:
        void *m_buffer;
        int m_bufferSize;
        int m_used;
    };
    struct ReaderStream {
        ReaderStream(const void *, int);
        ReaderStream(const hkArray<unsigned char, hkContainerHeapAllocator> &);
        const unsigned char *m_buffer;
        int m_length;
        int m_cursor;
    };
protected:
    ~hkStructuredBinaryStream();
    hkInplaceArray<int, 16, hkContainerHeapAllocator> m_scopes;
};
