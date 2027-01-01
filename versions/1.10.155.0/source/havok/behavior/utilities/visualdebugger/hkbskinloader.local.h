#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/geometryutilities/mesh/default/hkdefaultmeshmaterialregistry.h"

class hkMemoryMeshMaterial;
class hkMeshMaterial;
struct hkContainerHeapAllocator;
template <class T> class hkRefPtr;

class hkPruneRedundantMaterialRegistry : public hkDefaultMeshMaterialRegistry {
public:
    virtual hkMeshMaterial *findMaterial(const char *);
    virtual void registerMaterial(const char *, hkMeshMaterial *);
protected:
    hkArray<hkRefPtr<hkMemoryMeshMaterial>, hkContainerHeapAllocator> m_dummyMaterials;
};
