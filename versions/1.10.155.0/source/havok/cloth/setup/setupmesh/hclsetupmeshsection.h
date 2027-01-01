#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hclSetupMesh;
class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkMemoryAllocator;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hclSetupMeshSection {
public:
    struct Triangle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Triangle);
        static const hkClass &staticClass();
        Triangle(hkFinishLoadedObjectFlag) {}
        Triangle();
        ~Triangle() {}
        static const hkInternalClassMember Members[];
        unsigned int m_indices[3];
    };
    virtual ~hclSetupMeshSection();
    virtual const hclSetupMesh *getMeshInterface() const = 0;
    virtual hkBool hasNormals() const = 0;
    virtual hkBool hasTangents() const = 0;
    virtual hkBool hasBiTangents() const = 0;
    virtual unsigned int getNumberOfVertices() const = 0;
    virtual hkResult getVertexPosition(unsigned int, hkVector4f &) const = 0;
    virtual hkResult getVertexNormal(unsigned int, hkVector4f &) const = 0;
    virtual hkResult getVertexTangent(unsigned int, hkVector4f &) const = 0;
    virtual hkResult getVertexBiTangent(unsigned int, hkVector4f &) const = 0;
    virtual hkResult getVertexFloatValue(unsigned int, unsigned int, float &) const;
    virtual hkResult getVertexSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getVertexPositionArray(hkArrayBase<hkVector4f> &, hkMemoryAllocator &) const;
    virtual hkResult getVertexPositionArrayInWorldSpace(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    virtual hkResult getVertexFloatArray(unsigned int, hkArrayBase<float> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfTriangles() const = 0;
    virtual hkResult getTriangle(unsigned int, Triangle &) const = 0;
    virtual hkResult getTriangleSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getEdgeSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfBoneInfluences(unsigned int) const;
    virtual void getBoneInfluence(unsigned int, unsigned int, unsigned int &, float &) const;
    virtual hkResult getVertexNormalIDs(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    virtual hkResult constructGeometry(hkGeometry &) const;
    static const hkClass &staticClass();
    hclSetupMeshSection(hkFinishLoadedObjectFlag);
    hclSetupMeshSection();
    const char *getSectionName() const;
    void getWorldFromMeshTransform(hkMatrix4f &) const;
    hkResult getVertexSelectionArray(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    hkResult getVertexPositionArray(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
    hkResult getVertexFloatArray(unsigned int, hkArray<float, hkContainerHeapAllocator> &) const;
    hkResult getTriangleSelectionArray(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    hkResult getEdgeSelectionArray(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    void getTrianglePositions(unsigned int, hkVector4f &, hkVector4f &, hkVector4f &) const;
    hkAabb computeAabb() const;
    hkBool isValid() const;
    static const hkInternalClassMember Members[];
};
