#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclSetupMeshSection;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

struct hclVertexSelectionInput {
    enum VertexSelectionType {
        VERTEX_SELECTION_ALL,
        VERTEX_SELECTION_NONE,
        VERTEX_SELECTION_CHANNEL,
        VERTEX_SELECTION_INVERSE_CHANNEL,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclVertexSelectionInput);
    static const hkClass &staticClass();
    hclVertexSelectionInput(hkFinishLoadedObjectFlag flag) : m_channelName(flag) {}
    hclVertexSelectionInput();
    hkResult getVertexSelectionArray(const hclSetupMeshSection *, hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    hkResult getVertexSelectionArray(const hclSetupMeshSection *, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    hkResult getVertexBoolArray(const hclSetupMeshSection *, hkArray<hkBool, hkContainerHeapAllocator> &) const;
    void setToAll() { m_type = VERTEX_SELECTION_ALL; }
    void setToNone() { m_type = VERTEX_SELECTION_NONE; }
    void setToChannel(const char *);
    void setToInverseChannel(const char *);
    static const hkInternalClassMember Members[];
    hkEnum<VertexSelectionType, unsigned int> m_type;
    hkStringPtr m_channelName;
};
