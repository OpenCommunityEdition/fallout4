#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"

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
    HK_DECLARE_CLASS_ALLOCATOR(hkxMeshSection);
    static const hkClass &staticClass();
    hkxMeshSection(hkFinishLoadedObjectFlag);
    hkxMeshSection(const hkxMeshSection &);
    hkxMeshSection();
    unsigned int getNumTriangles() const;
    void getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &) const;
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    void appendGeometry(hkGeometry &, int);
    static const hkInternalClassMember Members[];
    hkRefPtr<hkxVertexBuffer> m_vertexBuffer;
    hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator> m_indexBuffers;
    hkRefPtr<hkxMaterial> m_material;
    hkArray<hkRefVariant, hkContainerHeapAllocator> m_userChannels;
    hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator> m_vertexAnimations;
    hkArray<float, hkContainerHeapAllocator> m_linearKeyFrameHints;
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_boneMatrixMap;
};
