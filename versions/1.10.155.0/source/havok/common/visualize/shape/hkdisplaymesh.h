#pragma once
#include "havok/common/visualize/hkdisplaygeometrybuilder.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

class hkDisplayGeometry;
class hkMemoryAllocator;
class hkMeshBody;
class hkReferencedObject;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkDisplayMesh : public hkDisplayGeometry {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDisplayMesh(hkMeshBody *);
    hkMeshBody * getMesh() const;
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &);
    void serializeMeshData();
    void freeSerializedMeshData();
    int getSeriaizedMeshDataSize() const;
    const char * getSeriaizedMeshData() const;
protected:
    hkRefPtr<hkMeshBody> m_mesh;  // 0x70
    hkArray<char, hkContainerHeapAllocator> m_meshAsTagfile;  // 0x78
};

class hkForwardingDisplayGeometryBuilder : public hkDisplayGeometryBuilder {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void buildDisplayGeometries(const hkReferencedObject *, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &);
};
