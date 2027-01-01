#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmeshsection.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclExtendedUserSetupMesh;
class hclSetupMesh;
class hkMemoryAllocator;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hclExtendedUserSetupMeshSection : public hkReferencedObject, public hclSetupMeshSection {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclExtendedUserSetupMeshSection);
    virtual const hclSetupMesh *getMeshInterface() const;
    virtual hkBool hasNormals() const;
    virtual hkBool hasTangents() const;
    virtual hkBool hasBiTangents() const;
    virtual unsigned int getNumberOfVertices() const;
    virtual hkResult getVertexPosition(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexNormal(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexTangent(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexBiTangent(unsigned int, hkVector4f &) const;
    virtual hkResult getVertexFloatValue(unsigned int, unsigned int, float &) const;
    virtual hkResult getVertexSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfTriangles() const;
    virtual hkResult getTriangle(unsigned int, hclSetupMeshSection::Triangle &) const;
    virtual hkResult getTriangleSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual hkResult getEdgeSelectionArray(unsigned int, hkArrayBase<unsigned int> &, hkMemoryAllocator &) const;
    virtual unsigned int getNumberOfBoneInfluences(unsigned int) const;
    virtual void getBoneInfluence(unsigned int, unsigned int, unsigned int &, float &) const;
    virtual hkResult getVertexNormalIDs(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
protected:
    hclExtendedUserSetupMeshSection(const hclExtendedUserSetupMesh *, unsigned int, hkBool, hkBool);
    virtual ~hclExtendedUserSetupMeshSection();
    const hclExtendedUserSetupMesh *m_setupMesh;
    unsigned int m_sectionIndex;
    hkBool m_useUserSkinData;
    hkBool m_useUserNormalIDs;
};
