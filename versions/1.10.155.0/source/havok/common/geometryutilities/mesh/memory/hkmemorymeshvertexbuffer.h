#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryMeshVertexBuffer(hkFinishLoadedObjectFlag);
    hkMemoryMeshVertexBuffer(const hkVertexFormat &, int);
    hkMemoryMeshVertexBuffer();
    virtual ~hkMemoryMeshVertexBuffer();
    virtual void getVertexFormat(hkVertexFormat &);
    virtual int getNumVertices();
    virtual hkMeshVertexBuffer::LockResult lock(const hkMeshVertexBuffer::LockInput &, hkMeshVertexBuffer::LockedVertices &);
    virtual hkMeshVertexBuffer::LockResult partialLock(const hkMeshVertexBuffer::LockInput &, const hkMeshVertexBuffer::PartialLockInput &, hkMeshVertexBuffer::LockedVertices &);
    virtual void getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, float *);
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, const float *);
    virtual void getElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, int *);
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, const int *);
    virtual void unlock(const hkMeshVertexBuffer::LockedVertices &);
    virtual hkMeshVertexBuffer * clone();
    virtual bool isSharable();
    void getLockedVerticesBuffer(int, hkMeshVertexBuffer::LockedVertices::Buffer &);
    void getLockedVertices(int, int, hkMeshVertexBuffer::LockedVertices &);
    void setVertexFormat(const hkVertexFormat &);
    void setNumVerticesAndZero(int);
    void useExternalBuffer(void *, int, int);
    const unsigned char * getVertexData() const;
    unsigned char * getVertexData();
    int getVertexStride() const;
    unsigned char * expandOne();
    unsigned char * expandBy(int);
    static int calculateElementOffsets(const hkVertexFormat &, int *);
    static int calculateElementOffset(const hkVertexFormat &, hkVertexFormat::ComponentUsage, int);
protected:
    void handleEndian();
public:
    static const hkInternalClassMember Members[0];
protected:
    hkVertexFormat m_format;  // 0x10
    int m_elementOffsets[32];  // 0x114
    hkArray<unsigned char, hkContainerHeapAllocator> m_memory;  // 0x198
    int m_vertexStride;  // 0x1a8
    hkBool m_locked;  // 0x1ac
    int m_numVertices;  // 0x1b0
    hkBool m_isBigEndian;  // 0x1b4
    hkBool m_isSharable;  // 0x1b5
};
