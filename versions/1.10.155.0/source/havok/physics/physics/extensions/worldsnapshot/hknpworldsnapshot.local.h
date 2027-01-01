#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"

class hkClass;
class hkReferencedObject;
class hkVtableClassRegistry;
class hknpDefaultExternMeshShapeGeometry;
class hknpExternMeshShapeGeometry;
struct hkContainerHeapAllocator;
namespace hkTrait { template <int T> struct TraitBool; }

namespace `anonymous-namespace' {

struct ObjectConverter : public hkPackfileWriter::AddObjectListener {
    struct ReplacedGeometry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        char operator==(const hkTrait::TraitBool<1> &) const;
        ReplacedGeometry(const hknpExternMeshShapeGeometry *, const hknpDefaultExternMeshShapeGeometry *);
        const hknpExternMeshShapeGeometry * m_original;  // 0x0
        const hknpDefaultExternMeshShapeGeometry * m_replacement;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ObjectConverter(const hkVtableClassRegistry *);
    virtual ~ObjectConverter();
    virtual void addObjectCallback(const void *&, const hkClass *&);
    hkArray<ObjectConverter::ReplacedGeometry, hkContainerHeapAllocator> m_replacedGeometries;  // 0x10
    hkArray<hkReferencedObject *, hkContainerHeapAllocator> m_objects;  // 0x20
    const hkVtableClassRegistry * m_vTableClassRegistry;  // 0x30
};

}  // namespace `anonymous-namespace'
