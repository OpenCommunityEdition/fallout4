#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclSetupMeshSection;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkInternalClassMember;

class hclSetupMesh : public hkReferencedObject {
public:
    enum EdgeChannelType {
        HCL_EDGE_CHANNEL_INVALID,
        HCL_EDGE_CHANNEL_SELECTION,
    };
    enum VertexChannelType {
        HCL_VERTEX_CHANNEL_INVALID,
        HCL_VERTEX_CHANNEL_FLOAT,
        HCL_VERTEX_CHANNEL_DISTANCE,
        HCL_VERTEX_CHANNEL_ANGLE,
        HCL_VERTEX_CHANNEL_SELECTION,
    };
    enum TriangleChannelType {
        HCL_TRIANGLE_CHANNEL_INVALID,
        HCL_TRIANGLE_CHANNEL_SELECTION,
    };
    virtual const char *getMeshName() const = 0;
    virtual void getWorldFromMeshTransform(hkMatrix4f &) const = 0;
    virtual unsigned int getNumberOfMeshSections() const = 0;
    virtual const hclSetupMeshSection *getSetupMeshSection(unsigned int) const = 0;
    virtual hkBool isSkinned() const;
    virtual unsigned int getNumberOfBones() const;
    virtual const char *getBoneName(unsigned int) const;
    virtual void getBoneFromSkinTransform(unsigned int, hkMatrix4f &) const;
    virtual unsigned int getNumberOfVertexChannels() const;
    virtual int getVertexChannelIndex(const char *) const;
    virtual VertexChannelType getVertexChannelType(unsigned int) const;
    virtual const char *getVertexChannelName(unsigned int) const;
    virtual unsigned int getNumberOfTriangleChannels() const;
    virtual int getTriangleChannelIndex(const char *) const;
    virtual TriangleChannelType getTriangleChannelType(unsigned int) const;
    virtual const char *getTriangleChannelName(unsigned int) const;
    virtual unsigned int getNumberOfEdgeChannels() const;
    virtual int getEdgeChannelIndex(const char *) const;
    virtual EdgeChannelType getEdgeChannelType(unsigned int) const;
    virtual const char *getEdgeChannelName(unsigned int) const;
    virtual void setWrappedSetupMesh(const hclSetupMesh *);
    virtual const hclSetupMesh *getWrappedSetupMesh() const;
    HK_DECLARE_CLASS_ALLOCATOR(hclSetupMesh);
    static const hkClass &staticClass();
    hclSetupMesh(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hclSetupMesh();
    hkBool allSectionsHaveNormals() const;
    hkBool allSectionsHaveTangents() const;
    hkBool allSectionsHaveBiTangents() const;
    hkBool isValid() const;
    static const hkInternalClassMember Members[];
};
