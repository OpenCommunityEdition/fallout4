#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
namespace hkTrait { template <int T> struct TraitBool; }

struct hkGeometry : public hkReferencedObject {
    enum GeometryType {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
    struct Triangle {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        char operator==(const hkTrait::TraitBool<1> &) const;
        void set(int a, int b, int c, int material);
        int getVertex(int) const;
        static const hkInternalClassMember Members[0];
        int m_a;  // 0x0
        int m_b;  // 0x4
        int m_c;  // 0x8
        int m_material;  // 0xc
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkGeometry(hkFinishLoadedObjectFlag);
    hkGeometry(const hkGeometry &);
    hkGeometry();
    void clear();
    hkBool isValid() const;
    hkVector4f & getVertex(int triangleIndex, int vertexIndex);
    const hkVector4f & getVertex(int triangleIndex, int vertexIndex) const;
    void getTriangle(int, hkVector4f *) const;
    hkResult appendGeometry(const hkGeometry &, const hkMatrix4f *);
    hkResult appendGeometry(const hkGeometry &, const hkTransformf &);
    static const hkInternalClassMember Members[0];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;  // 0x10
    hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> m_triangles;  // 0x20
};
