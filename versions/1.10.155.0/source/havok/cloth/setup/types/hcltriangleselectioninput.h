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

struct hclTriangleSelectionInput {
    enum TriangleSelectionType {
        TRIANGLE_SELECTION_ALL,
        TRIANGLE_SELECTION_NONE,
        TRIANGLE_SELECTION_CHANNEL,
        TRIANGLE_SELECTION_INVERSE_CHANNEL,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclTriangleSelectionInput);
    static const hkClass &staticClass();
    hclTriangleSelectionInput(hkFinishLoadedObjectFlag flag) : m_channelName(flag) {}
    hclTriangleSelectionInput();
    hkResult getTriangleSelectionArray(const hclSetupMeshSection *, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
    hkResult getTriangleBoolArray(const hclSetupMeshSection *, hkArray<hkBool, hkContainerHeapAllocator> &) const;
    void setToAll();
    void setToNone();
    void setToChannel(const char *);
    void setToInverseChannel(const char *);
    static const hkInternalClassMember Members[];
    hkEnum<TriangleSelectionType, unsigned int> m_type;
    hkStringPtr m_channelName;
};
