#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMemoryMeshVertexBuffer;
class hkMultipleVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

extern const hkClass hkMultipleVertexBufferClass;

class hkMultipleVertexBuffer : public hkMeshVertexBuffer {
public:
    struct VertexBufferInfo {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(VertexBufferInfo);
        VertexBufferInfo(hkFinishLoadedObjectFlag f) : m_vertexBuffer(f) {}
        VertexBufferInfo() : m_isLocked(false) {}
        static const hkInternalClassMember Members[];
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkMeshVertexBuffer::LockedVertices *m_lockedVertices;
        hkBool m_isLocked;
    };
    struct ElementInfo {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ElementInfo);
        static const hkInternalClassMember Members[];
        unsigned char m_vertexBufferIndex;
        unsigned char m_elementIndex;
    };
    struct LockedElement {
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        unsigned char m_vertexBufferIndex;
        unsigned char m_elementIndex;
        unsigned char m_lockedBufferIndex;
        unsigned char m_vertexFormatIndex;
        unsigned char m_lockFlags;
        unsigned char m_outputBufferIndex;
        signed char m_emulatedIndex;
    };
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMultipleVertexBuffer);
    hkMultipleVertexBuffer(const hkMultipleVertexBuffer &);
    hkMultipleVertexBuffer(hkFinishLoadedObjectFlag);
    hkMultipleVertexBuffer(const hkVertexFormat &, int);
    virtual hkMeshVertexBuffer *clone();
    virtual bool isSharable() { return m_isSharable; }
    virtual void getVertexFormat(hkVertexFormat &format) { format = m_vertexFormat; }
    virtual int getNumVertices() { return m_numVertices; }
    virtual hkMeshVertexBuffer::LockResult lock(const hkMeshVertexBuffer::LockInput &, hkMeshVertexBuffer::LockedVertices &);
    virtual hkMeshVertexBuffer::LockResult partialLock(const hkMeshVertexBuffer::LockInput &, const hkMeshVertexBuffer::PartialLockInput &, hkMeshVertexBuffer::LockedVertices &);
    virtual void getElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, float *);
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices &, int, const float *);
    virtual void getElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, int *);
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices &, int, const int *);
    virtual void unlock(const hkMeshVertexBuffer::LockedVertices &);
    void addElement(int, int);
    void addVertexBuffer(hkMeshVertexBuffer *);
    void completeConstruction();
    unsigned int getUpdateCount() const;
    hkMeshVertexBuffer *getVertexBuffer(int) const;
    int getNumVertexBuffers() const;
    virtual const hkClass *getClassType() const { return &hkMultipleVertexBufferClass; }
protected:
    static bool _less(const LockedElement &, const LockedElement &);
    void _unlockVertexBuffers();
    hkMeshVertexBuffer::LockResult _lockElements(const hkMeshVertexBuffer::LockInput &, hkMeshVertexBuffer::LockedVertices &);
public:
    static const hkInternalClassMember Members[];
protected:
    hkVertexFormat m_vertexFormat;
    hkArray<LockedElement, hkContainerHeapAllocator> m_lockedElements;
    hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;
    hkArray<ElementInfo, hkContainerHeapAllocator> m_elementInfos;
    hkArray<VertexBufferInfo, hkContainerHeapAllocator> m_vertexBufferInfos;
    int m_numVertices;
    hkBool m_isLocked;
    unsigned int m_updateCount;
    hkBool m_writeLock;
    hkBool m_isSharable;
    hkBool m_constructionComplete;
};
