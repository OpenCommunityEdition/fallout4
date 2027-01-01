#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkMemoryAllocator;
class hkMeshMaterial;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkMeshMaterialRegistry : public hkReferencedObject {
public:
    virtual hkMeshMaterial *loadMaterial(const char *) = 0;
    virtual hkMeshMaterial *findMaterial(const char *) = 0;
    virtual void registerMaterial(const char *, hkMeshMaterial *) = 0;
    virtual void unregisterMaterial(const char *) = 0;
    virtual void getMaterials(hkArrayBase<hkMeshMaterial *> &, hkMemoryAllocator &) = 0;
    virtual const char *getMaterialName(hkMeshMaterial *) = 0;
    virtual void freeMaterials() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkMeshMaterialRegistry);
    void getMaterials(hkArray<hkMeshMaterial *, hkContainerHeapAllocator> &);
};
