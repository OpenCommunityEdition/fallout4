#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpConvexVerticesConnectivity : public hkReferencedObject {
public:
    virtual void clear();
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexVerticesConnectivity);
    hkpConvexVerticesConnectivity(hkFinishLoadedObjectFlag);
    hkpConvexVerticesConnectivity() {}
    hkBool isClosed() const;
    void addFace(int *, int);
    int getNumFaces() const { return m_numVerticesPerFace.getSize(); }
    static const hkInternalClassMember Members[];
    hkArray<unsigned short, hkContainerHeapAllocator> m_vertexIndices;
    hkArray<unsigned char, hkContainerHeapAllocator> m_numVerticesPerFace;
};
