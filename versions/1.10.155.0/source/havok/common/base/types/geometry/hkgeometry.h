#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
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
        
        void set(int a, int b, int c, int material = -1) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }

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
    hkGeometry() {}
    void clear();
    hkBool isValid() const;
    hkVector4f &getVertex(int triangleIndex, int vertexIndex) { return m_vertices[(&m_triangles[triangleIndex].m_a)[vertexIndex]]; }
    const hkVector4f &getVertex(int triangleIndex, int vertexIndex) const { return m_vertices[(&m_triangles[triangleIndex].m_a)[vertexIndex]]; }
    void getTriangle(int triangleIndex, hkVector4f *__restrict vertices) const;
    hkResult appendGeometry(const hkGeometry &, const hkMatrix4f *);
    hkResult appendGeometry(const hkGeometry &, const hkTransformf &);
    static const hkInternalClassMember Members[];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

inline void hkGeometry::getTriangle(int triangleIndex, hkVector4f *__restrict vertices) const {
    const hkVector4f *v = m_vertices.begin();
    const Triangle &triangle = m_triangles[triangleIndex];
    vertices[0] = v[triangle.m_a];
    vertices[1] = v[triangle.m_b];
    vertices[2] = v[triangle.m_c];
}
