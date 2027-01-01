#pragma once
#include "havok/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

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
        void * expandBy(int);
        int getUsed() const;
        void * access(int);
    protected:
        hkArray<unsigned char, hkContainerHeapAllocator> & m_buffer;  // 0x0
    };
    struct FixedWriterStream {
        FixedWriterStream(void *, int);
        void * expandBy(int);
        int getUsed() const;
        void * access(int);
    protected:
        void * m_buffer;  // 0x0
        int m_bufferSize;  // 0x8
        int m_used;  // 0xc
    };
    struct ReaderStream {
        ReaderStream(const void *, int);
        ReaderStream(const hkArray<unsigned char, hkContainerHeapAllocator> &);
        const unsigned char * m_buffer;  // 0x0
        int m_length;  // 0x8
        int m_cursor;  // 0xc
    };
protected:
    ~hkStructuredBinaryStream();
    hkInplaceArray<int, 16, hkContainerHeapAllocator> m_scopes;  // 0x0
};
