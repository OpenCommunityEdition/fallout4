#pragma once
#include "havok/common/scenedata/graph/hkxnode.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/scenedata/attributes/hkxattributeholder.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

class hkxNodeSelectionSet : public hkxAttributeHolder {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxNodeSelectionSet);
    static const hkClass &staticClass();
    hkxNodeSelectionSet(hkFinishLoadedObjectFlag flag) : hkxAttributeHolder(flag), m_selectedNodes(flag), m_name(flag) {}
    hkxNodeSelectionSet();
    static const hkInternalClassMember Members[];
    hkArray<hkRefPtr<hkxNode>, hkContainerHeapAllocator> m_selectedNodes;
    hkStringPtr m_name;
};
