#pragma once
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"

class hkBool;
struct hkContainerHeapAllocator;
struct hkSubString;

class hkTrackerTypeTreeCache : public hkReferencedObject {
public:
    typedef hkTrackerTypeTreeNode Node;
    typedef hkStorageStringMap<int, hkContainerHeapAllocator> TextMap;
    typedef hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> ExpressionTypeMap;
    typedef hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> NamedTypeMap;
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerTypeTreeCache);
    const hkTrackerTypeTreeNode *getTypeExpressionTree(const char *) const;
    hkBool getTypeExpressionTree(const char *, const hkTrackerTypeTreeNode **) const;
    void setTypeExpressionTree(const char *, const hkTrackerTypeTreeNode *);
    hkTrackerTypeTreeNode *newNode(hkTrackerTypeTreeNode::Type);
    const hkTrackerTypeTreeNode *newNamedNode(hkTrackerTypeTreeNode::Type, const char *, hkBool);
    const hkTrackerTypeTreeNode *newNamedNode(hkTrackerTypeTreeNode::Type, const hkSubString &, hkBool);
    const hkTrackerTypeTreeNode *getNamedNode(const char *) const;
    const char *newText(const char *);
    void clear();
    const hkTrackerTypeTreeNode *getBuiltInType(hkTrackerTypeTreeNode::Type aeType) const { return m_builtInTypes[aeType]; }
    hkTrackerTypeTreeCache();
protected:
    const hkTrackerTypeTreeNode *m_builtInTypes[21];
    hkFreeList m_nodeFreeList;
    hkStorageStringMap<int, hkContainerHeapAllocator> m_textMap;
    hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> m_namedTypeMap;
    hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> m_expressionTypeMap;
};
