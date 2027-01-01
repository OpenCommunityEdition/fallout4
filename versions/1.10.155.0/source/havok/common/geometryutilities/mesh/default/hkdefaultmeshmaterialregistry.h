#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshmaterialregistry.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

class hkClass;
class hkMemoryAllocator;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hkDefaultMeshMaterialRegistry : public hkMeshMaterialRegistry {
public:
    struct Entry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Entry);
        hkStringPtr m_name;
        hkRefPtr<hkMeshMaterial> m_material;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultMeshMaterialRegistry);
    virtual hkMeshMaterial *loadMaterial(const char *);
    virtual hkMeshMaterial *findMaterial(const char *);
    virtual void registerMaterial(const char *, hkMeshMaterial *);
    virtual void unregisterMaterial(const char *);
    virtual void getMaterials(hkArrayBase<hkMeshMaterial *> &, hkMemoryAllocator &);
    virtual const char *getMaterialName(hkMeshMaterial *);
    virtual void freeMaterials();
    virtual const hkClass *getClassType() const;
protected:
    int _findEntryIndex(const char *) const;
    hkArray<Entry, hkContainerHeapAllocator> m_entries;
};
