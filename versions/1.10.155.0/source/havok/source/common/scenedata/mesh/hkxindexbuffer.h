#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxIndexBuffer : public hkReferencedObject {
public:
    enum IndexType {
        INDEX_TYPE_INVALID,
        INDEX_TYPE_TRI_LIST,
        INDEX_TYPE_TRI_STRIP,
        INDEX_TYPE_TRI_FAN,
        INDEX_TYPE_MAX_ID,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxIndexBuffer(hkFinishLoadedObjectFlag);
    hkxIndexBuffer();
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &);
    static const hkInternalClassMember Members[0];
    hkEnum<hkxIndexBuffer::IndexType, signed char> m_indexType;  // 0x10
    hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;  // 0x18
    hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;  // 0x28
    unsigned int m_vertexBaseOffset;  // 0x38
    unsigned int m_length;  // 0x3c
};
