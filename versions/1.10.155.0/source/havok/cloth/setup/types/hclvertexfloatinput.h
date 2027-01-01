#pragma once
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclSetupMeshSection;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

struct hclVertexFloatInput {
    enum VertexFloatType {
        VERTEX_FLOAT_CONSTANT,
        VERTEX_FLOAT_CHANNEL,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclVertexFloatInput);
    static const hkClass &staticClass();
    hclVertexFloatInput(hkFinishLoadedObjectFlag flag) : m_channelName(flag) {}
    hclVertexFloatInput();
    void setToConstant(float);
    void setToChannel(const char *);
    hkResult getVertexFloatArray(const hclSetupMeshSection *, hkArray<float, hkContainerHeapAllocator> &) const;
    hkResult getVertexDistanceArray(const hclSetupMeshSection *, hkArray<float, hkContainerHeapAllocator> &) const;
    hkResult getVertexAngleArray(const hclSetupMeshSection *, hkArray<float, hkContainerHeapAllocator> &) const;
private:
    hkResult _getVertexValuesArray(hclSetupMesh::VertexChannelType, const hclSetupMeshSection *, hkArray<float, hkContainerHeapAllocator> &) const;
public:
    static const hkInternalClassMember Members[];
    hkEnum<VertexFloatType, unsigned int> m_type;
    float m_constantValue;
    hkStringPtr m_channelName;
};
