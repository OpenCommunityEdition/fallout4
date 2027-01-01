#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexBuffer : public hkReferencedObject {
public:
    struct VertexData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        VertexData(hkFinishLoadedObjectFlag);
        VertexData();
        void clear();
        void setSize(int);
        void expandBy(int);
        static const hkInternalClassMember Members[0];
        hkArray<float, hkContainerHeapAllocator> m_vectorData;  // 0x0
        hkArray<float, hkContainerHeapAllocator> m_floatData;  // 0x10
        hkArray<unsigned int, hkContainerHeapAllocator> m_uint32Data;  // 0x20
        hkArray<unsigned short, hkContainerHeapAllocator> m_uint16Data;  // 0x30
        hkArray<unsigned char, hkContainerHeapAllocator> m_uint8Data;  // 0x40
        unsigned int m_numVerts;  // 0x50
        unsigned int m_vectorStride;  // 0x54
        unsigned int m_floatStride;  // 0x58
        unsigned int m_uint32Stride;  // 0x5c
        unsigned int m_uint16Stride;  // 0x60
        unsigned int m_uint8Stride;  // 0x64
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxVertexBuffer(hkFinishLoadedObjectFlag);
    hkxVertexBuffer();
    int getNumVertices() const;
    int getVectorStride() const;
    int getFloatStride() const;
    int getUint32Stride() const;
    int getUint16Stride() const;
    int getUint8Stride() const;
    void setNumVertices(int, const hkxVertexDescription &);
    void expandNumVertices(int);
    void * getVertexDataPtr(const hkxVertexDescription::ElementDecl &);
    const void * getVertexDataPtr(const hkxVertexDescription::ElementDecl &) const;
    const hkxVertexDescription & getVertexDesc() const;
    void copy(const hkxVertexBuffer &, bool);
    void copyVertex(const hkxVertexBuffer &, int, int);
    const hkxVertexBuffer::VertexData & getVertexData() const;
    hkxVertexBuffer::VertexData & getVertexData();
    static const hkInternalClassMember Members[0];
protected:
    hkxVertexBuffer::VertexData m_data;  // 0x10
    hkxVertexDescription m_desc;  // 0x78
};
