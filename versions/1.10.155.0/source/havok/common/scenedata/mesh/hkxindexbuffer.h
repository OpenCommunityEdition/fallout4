#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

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
    HK_DECLARE_CLASS_ALLOCATOR(hkxIndexBuffer);
    static const hkClass &staticClass();
    hkxIndexBuffer(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_indices16(f), m_indices32(f) {}
    hkxIndexBuffer();
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &);
    static const hkInternalClassMember Members[];
    hkEnum<IndexType, signed char> m_indexType;
    hkArray<unsigned short, hkContainerHeapAllocator> m_indices16;
    hkArray<unsigned int, hkContainerHeapAllocator> m_indices32;
    unsigned int m_vertexBaseOffset;
    unsigned int m_length;
};
