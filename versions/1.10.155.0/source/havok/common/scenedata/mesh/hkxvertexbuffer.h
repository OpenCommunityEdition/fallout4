#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexBuffer : public hkReferencedObject {
public:
    struct VertexData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexData);
        static const hkClass &staticClass();
        VertexData(hkFinishLoadedObjectFlag f) : m_vectorData(f), m_floatData(f), m_uint32Data(f), m_uint16Data(f), m_uint8Data(f) {}
        VertexData();
        void clear();
        void setSize(int);
        void expandBy(int);
        static const hkInternalClassMember Members[];
        hkArray<float, hkContainerHeapAllocator> m_vectorData;
        hkArray<float, hkContainerHeapAllocator> m_floatData;
        hkArray<unsigned int, hkContainerHeapAllocator> m_uint32Data;
        hkArray<unsigned short, hkContainerHeapAllocator> m_uint16Data;
        hkArray<unsigned char, hkContainerHeapAllocator> m_uint8Data;
        unsigned int m_numVerts;
        unsigned int m_vectorStride;
        unsigned int m_floatStride;
        unsigned int m_uint32Stride;
        unsigned int m_uint16Stride;
        unsigned int m_uint8Stride;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexBuffer);
    static const hkClass &staticClass();
    hkxVertexBuffer(hkFinishLoadedObjectFlag);
    hkxVertexBuffer();
    int getNumVertices() const { return m_data.m_numVerts; }
    int getVectorStride() const;
    int getFloatStride() const;
    int getUint32Stride() const;
    int getUint16Stride() const;
    int getUint8Stride() const;
    void setNumVertices(int, const hkxVertexDescription &);
    void expandNumVertices(int);
    void *getVertexDataPtr(const hkxVertexDescription::ElementDecl &);
    const void *getVertexDataPtr(const hkxVertexDescription::ElementDecl &) const;
    const hkxVertexDescription &getVertexDesc() const { return m_desc; }
    void copy(const hkxVertexBuffer &, bool);
    void copyVertex(const hkxVertexBuffer &, int, int);
    const VertexData &getVertexData() const;
    VertexData &getVertexData();
    static const hkInternalClassMember Members[];
protected:
    VertexData m_data;
    hkxVertexDescription m_desc;
};
