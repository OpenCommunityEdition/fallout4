#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"

class hkClass;
class hkReferencedObject;
class hkVtableClassRegistry;
class hknpDefaultExternMeshShapeGeometry;
class hknpExternMeshShapeGeometry;
struct hkContainerHeapAllocator;
namespace hkTrait { template <bool B> struct TraitBool; }

namespace {

struct ObjectConverter : public hkPackfileWriter::AddObjectListener {
    struct ReplacedGeometry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ReplacedGeometry);
        char operator==(const hkTrait::TraitBool<1> &) const;
        ReplacedGeometry(const hknpExternMeshShapeGeometry *, const hknpDefaultExternMeshShapeGeometry *);
        const hknpExternMeshShapeGeometry *m_original;
        const hknpDefaultExternMeshShapeGeometry *m_replacement;
    };
    HK_DECLARE_CLASS_ALLOCATOR(ObjectConverter);
    ObjectConverter(const hkVtableClassRegistry *);
    virtual ~ObjectConverter();
    virtual void addObjectCallback(const void *&, const hkClass *&);
    hkArray<ReplacedGeometry, hkContainerHeapAllocator> m_replacedGeometries;
    hkArray<hkReferencedObject *, hkContainerHeapAllocator> m_objects;
    const hkVtableClassRegistry *m_vTableClassRegistry;
};

}  // namespace
