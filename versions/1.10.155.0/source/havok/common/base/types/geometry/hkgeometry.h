#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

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

struct hkGeometry : public hkReferencedObject {
    enum GeometryType {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
    struct Triangle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        static const hkClass &staticClass();
        HK_DECLARE_POD_TYPE();
        void set(int a, int b, int c, int material);
        int getVertex(int) const;
        static const hkInternalClassMember Members[];
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkGeometry);
    static const hkClass &staticClass();
    hkGeometry(hkFinishLoadedObjectFlag);
    hkGeometry(const hkGeometry &);
    hkGeometry();
    void clear();
    hkBool isValid() const;
    hkVector4f &getVertex(int triangleIndex, int vertexIndex);
    const hkVector4f &getVertex(int triangleIndex, int vertexIndex) const;
    void getTriangle(int, hkVector4f *) const;
    hkResult appendGeometry(const hkGeometry &, const hkMatrix4f *);
    hkResult appendGeometry(const hkGeometry &, const hkTransformf &);
    static const hkInternalClassMember Members[];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};
