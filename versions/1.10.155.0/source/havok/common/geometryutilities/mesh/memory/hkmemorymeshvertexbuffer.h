#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryMeshVertexBuffer);
    hkMemoryMeshVertexBuffer(hkFinishLoadedObjectFlag);
    hkMemoryMeshVertexBuffer(const hkVertexFormat &, int);
    hkMemoryMeshVertexBuffer();
    virtual ~hkMemoryMeshVertexBuffer();
    virtual void getVertexFormat(hkVertexFormat &format) { format = m_format; }
    virtual int getNumVertices() { return m_numVertices; }
    virtual hkMeshVertexBuffer::LockResult lock(const hkMeshVertexBuffer::LockInput &, hkMeshVertexBuffer::LockedVertices &);
    virtual hkMeshVertexBuffer::LockResult partialLock(const hkMeshVertexBuffer::LockInput &, const hkMeshVertexBuffer::PartialLockInput &, hkMeshVertexBuffer::LockedVertices &);
    virtual void getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, float *);
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, const float *);
    virtual void getElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, int *);
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, const int *);
    virtual void unlock(const hkMeshVertexBuffer::LockedVertices &);
    virtual hkMeshVertexBuffer *clone();
    virtual bool isSharable() { return m_isSharable; }
    void getLockedVerticesBuffer(int, hkMeshVertexBuffer::LockedVertices::Buffer &);
    void getLockedVertices(int, int, hkMeshVertexBuffer::LockedVertices &);
    void setVertexFormat(const hkVertexFormat &);
    void setNumVerticesAndZero(int);
    void useExternalBuffer(void *, int, int);
    const unsigned char *getVertexData() const;
    unsigned char *getVertexData();
    int getVertexStride() const;
    unsigned char *expandOne();
    unsigned char *expandBy(int);
    static int calculateElementOffsets(const hkVertexFormat &, int *);
    static int calculateElementOffset(const hkVertexFormat &, hkVertexFormat::ComponentUsage, int);
protected:
    void handleEndian();
public:
    static const hkInternalClassMember Members[];
protected:
    hkVertexFormat m_format;
    int m_elementOffsets[32];
    hkArray<unsigned char, hkContainerHeapAllocator> m_memory;
    int m_vertexStride;
    hkBool m_locked;
    int m_numVertices;
    hkBool m_isBigEndian;
    hkBool m_isSharable;
};
