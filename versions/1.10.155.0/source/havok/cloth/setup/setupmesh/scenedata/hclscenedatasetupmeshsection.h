#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"

class hclSceneDataSetupMesh;
class hclSetupMesh;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMemoryAllocator;
class hkVector4f;
class hkxMeshSection;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hclSceneDataSetupMeshSection : public hkReferencedObject, public hclSetupMeshSection {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclSceneDataSetupMeshSection);
    static const hkClass &staticClass();
    virtual const hclSetupMesh *getMeshInterface() const;
    virtual hkBool hasNormals() const;
    virtual hkBool hasTangents() const;
    virtual hkBool hasBiTangents() const;
    virtual unsigned int getNumberOfVertices() const;
    virtual hkResult getVertexPosition(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexNormal(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexTangent(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexBiTangent(unsigned int, hkVector4f &) const;
    virtual unsigned int getNumberOfTriangles() const;
    virtual hkResult getTriangle(unsigned int, hclSetupMeshSection::Triangle &) const;
    virtual hkResult getVertexFloatValue(unsigned int, unsigned int, float &) const;
    virtual hkResult getVertexSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getTriangleSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getEdgeSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfBoneInfluences(unsigned int) const;
    virtual void getBoneInfluence(unsigned int, unsigned int, unsigned int &, float &) const;
    virtual hkResult getVertexNormalIDs(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    hclSceneDataSetupMeshSection(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), hclSetupMeshSection(flag) {}
protected:
    hclSceneDataSetupMeshSection(const hclSceneDataSetupMesh *, const hkxMeshSection *);
    hkResult _getVertexVector(hkxVertexDescription::DataUsage, unsigned int, hkVector4f &) const;
public:
    virtual ~hclSceneDataSetupMeshSection();
    static const hkInternalClassMember Members[];
protected:
    const hclSceneDataSetupMesh *m_setupMesh;
    const hkxMeshSection *m_meshSection;
    hkBool m_skinnedSection;
};
