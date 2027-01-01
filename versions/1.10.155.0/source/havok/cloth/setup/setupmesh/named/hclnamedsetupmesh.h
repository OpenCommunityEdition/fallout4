#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hclSetupMeshSection;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkInternalClassMember;

class hclNamedSetupMesh : public hclSetupMesh {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclNamedSetupMesh);
    static const hkClass &staticClass();
    hclNamedSetupMesh(hkFinishLoadedObjectFlag flag) : hclSetupMesh(flag), m_name(flag), m_meshName(flag) {}
    hclNamedSetupMesh();
    virtual ~hclNamedSetupMesh();
    void setName(const char *);
    const char *getName() const;
    void setMeshName(const char *);
    virtual const char *getMeshName() const;
    virtual void getWorldFromMeshTransform(hkMatrix4f &) const;
    virtual unsigned int getNumberOfMeshSections() const;
    virtual const hclSetupMeshSection *getSetupMeshSection(unsigned int) const;
    virtual unsigned int getNumberOfVertexChannels() const;
    virtual int getVertexChannelIndex(const char *) const;
    virtual hclSetupMesh::VertexChannelType getVertexChannelType(unsigned int) const;
    virtual const char *getVertexChannelName(unsigned int) const;
    virtual unsigned int getNumberOfTriangleChannels() const;
    virtual int getTriangleChannelIndex(const char *) const;
    virtual hclSetupMesh::TriangleChannelType getTriangleChannelType(unsigned int) const;
    virtual const char *getTriangleChannelName(unsigned int) const;
    virtual unsigned int getNumberOfEdgeChannels() const;
    virtual int getEdgeChannelIndex(const char *) const;
    virtual hclSetupMesh::EdgeChannelType getEdgeChannelType(unsigned int) const;
    virtual const char *getEdgeChannelName(unsigned int) const;
    virtual hkBool isSkinned() const;
    virtual unsigned int getNumberOfBones() const;
    virtual const char *getBoneName(unsigned int) const;
    virtual void getBoneFromSkinTransform(unsigned int, hkMatrix4f &) const;
    virtual void setWrappedSetupMesh(const hclSetupMesh *);
    virtual const hclSetupMesh *getWrappedSetupMesh() const;
    static const hkInternalClassMember Members[];
protected:
    hkStringPtr m_name;
    hkStringPtr m_meshName;
    const hclSetupMesh *m_setupMesh;
};
