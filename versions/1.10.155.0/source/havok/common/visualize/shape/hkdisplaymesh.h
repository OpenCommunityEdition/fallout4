#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/visualize/hkdisplaygeometrybuilder.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"

class hkDisplayGeometry;
class hkMemoryAllocator;
class hkMeshBody;
class hkReferencedObject;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDisplayMesh : public hkDisplayGeometry {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayMesh);
    hkDisplayMesh(hkMeshBody *);
    hkMeshBody *getMesh() const;
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void serializeMeshData();
    void freeSerializedMeshData();
    int getSeriaizedMeshDataSize() const;
    const char *getSeriaizedMeshData() const;
protected:
    hkRefPtr<hkMeshBody> m_mesh;
    hkArray<char, hkContainerHeapAllocator> m_meshAsTagfile;
};

class hkForwardingDisplayGeometryBuilder : public hkDisplayGeometryBuilder {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkForwardingDisplayGeometryBuilder);
    virtual void buildDisplayGeometries(const hkReferencedObject *, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &);
};
