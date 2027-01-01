#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkVector4f;
class hkxIndexBuffer;
class hkxMaterial;
class hkxMeshSection;
class hkxVertexAnimation;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;

class hkxMeshSection : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxMeshSection(hkFinishLoadedObjectFlag);
    hkxMeshSection(const hkxMeshSection &);
    hkxMeshSection();
    unsigned int getNumTriangles() const;
    void getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &) const;
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void appendGeometry(hkGeometry &, int);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkxVertexBuffer> m_vertexBuffer;  // 0x10
    hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator> m_indexBuffers;  // 0x18
    hkRefPtr<hkxMaterial> m_material;  // 0x28
    hkArray<hkRefVariant, hkContainerHeapAllocator> m_userChannels;  // 0x30
    hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator> m_vertexAnimations;  // 0x40
    hkArray<float, hkContainerHeapAllocator> m_linearKeyFrameHints;  // 0x50
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_boneMatrixMap;  // 0x60
};
