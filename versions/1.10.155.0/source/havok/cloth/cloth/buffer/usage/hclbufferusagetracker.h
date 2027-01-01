#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

class hclClothData;
struct hkContainerHeapAllocator;

class hclBufferUsageTracker {
public:
    struct BufferTracker {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void setNumberOfVertices(unsigned int);
        hkBitField m_componentRead[4];  // 0x0
        hkBitField m_componentReadBeforeWrite[4];  // 0x60
        hkBitField m_componentWritten[4];  // 0xc0
        hkBool m_trianglesRead;  // 0x120
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void trackClothDataBufferUsage(hclClothData *);
    void flagAllVerticesRead(unsigned int, hclBufferUsage::Component);
    void flagAllVerticesWritten(unsigned int, hclBufferUsage::Component);
    void flagVertexRead(unsigned int, unsigned int, hclBufferUsage::Component);
    void flagVertexWritten(unsigned int, unsigned int, hclBufferUsage::Component);
    void flagTrianglesRead(unsigned int);
    const hclClothData * getClothData() const;
protected:
    hclBufferUsageTracker(const hclClothData *);
    void getBufferUsageResult(unsigned int, hclBufferUsage &) const;
    hkBool isRead(unsigned int, hclBufferUsage::Component) const;
    hkBool isReadBeforeWrite(unsigned int, hclBufferUsage::Component) const;
    hkBool isWritten(unsigned int, hclBufferUsage::Component) const;
    hkBool isFullyWritten(unsigned int, hclBufferUsage::Component) const;
    hkBool areTrianglesRead(unsigned int) const;
    const hclClothData * m_clothData;  // 0x0
    hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator> m_bufferUsage;  // 0x8
};
