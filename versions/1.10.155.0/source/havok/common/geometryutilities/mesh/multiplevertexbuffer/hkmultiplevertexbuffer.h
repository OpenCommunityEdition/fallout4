#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMemoryMeshVertexBuffer;
class hkMultipleVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkMultipleVertexBuffer : public hkMeshVertexBuffer {
public:
    struct VertexBufferInfo {
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        VertexBufferInfo(hkFinishLoadedObjectFlag);
        VertexBufferInfo();
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;  // 0x0
        hkMeshVertexBuffer::LockedVertices * m_lockedVertices;  // 0x8
        hkBool m_isLocked;  // 0x10
    };
    struct ElementInfo {
        static const hkClass & staticClass();
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkInternalClassMember Members[0];
        unsigned char m_vertexBufferIndex;  // 0x0
        unsigned char m_elementIndex;  // 0x1
    };
    struct LockedElement {
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned char m_vertexBufferIndex;  // 0x0
        unsigned char m_elementIndex;  // 0x1
        unsigned char m_lockedBufferIndex;  // 0x2
        unsigned char m_vertexFormatIndex;  // 0x3
        unsigned char m_lockFlags;  // 0x4
        unsigned char m_outputBufferIndex;  // 0x5
        signed char m_emulatedIndex;  // 0x6
    };
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMultipleVertexBuffer(const hkMultipleVertexBuffer &);
    hkMultipleVertexBuffer(hkFinishLoadedObjectFlag);
    hkMultipleVertexBuffer(const hkVertexFormat &, int);
    virtual hkMeshVertexBuffer * clone();
    virtual bool isSharable();
    virtual void getVertexFormat(hkVertexFormat &);
    virtual int getNumVertices();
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
    hkMeshVertexBuffer * getVertexBuffer(int) const;
    int getNumVertexBuffers() const;
    virtual const hkClass * getClassType() const;
protected:
    static bool _less(const hkMultipleVertexBuffer::LockedElement &, const hkMultipleVertexBuffer::LockedElement &);
    void _unlockVertexBuffers();
    hkMeshVertexBuffer::LockResult _lockElements(const hkMeshVertexBuffer::LockInput &, hkMeshVertexBuffer::LockedVertices &);
public:
    static const hkInternalClassMember Members[0];
protected:
    hkVertexFormat m_vertexFormat;  // 0x10
    hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator> m_lockedElements;  // 0x118
    hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;  // 0x128
    hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator> m_elementInfos;  // 0x130
    hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator> m_vertexBufferInfos;  // 0x140
    int m_numVertices;  // 0x150
    hkBool m_isLocked;  // 0x154
    unsigned int m_updateCount;  // 0x158
    hkBool m_writeLock;  // 0x15c
    hkBool m_isSharable;  // 0x15d
    hkBool m_constructionComplete;  // 0x15e
};
