#pragma once
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"

class hkBool;
struct hkContainerHeapAllocator;
struct hkSubString;

class hkTrackerTypeTreeCache : public hkReferencedObject {
public:
    typedef hkTrackerTypeTreeNode Node;
    typedef hkStorageStringMap<int, hkContainerHeapAllocator> TextMap;
    typedef hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> ExpressionTypeMap;
    typedef hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> NamedTypeMap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    const hkTrackerTypeTreeNode * getTypeExpressionTree(const char *) const;
    hkBool getTypeExpressionTree(const char *, const hkTrackerTypeTreeNode **) const;
    void setTypeExpressionTree(const char *, const hkTrackerTypeTreeNode *);
    hkTrackerTypeTreeNode * newNode(hkTrackerTypeTreeNode::Type);
    const hkTrackerTypeTreeNode * newNamedNode(hkTrackerTypeTreeNode::Type, const char *, hkBool);
    const hkTrackerTypeTreeNode * newNamedNode(hkTrackerTypeTreeNode::Type, const hkSubString &, hkBool);
    const hkTrackerTypeTreeNode * getNamedNode(const char *) const;
    const char * newText(const char *);
    void clear();
    const hkTrackerTypeTreeNode * getBuiltInType(hkTrackerTypeTreeNode::Type) const;
    hkTrackerTypeTreeCache();
protected:
    const hkTrackerTypeTreeNode * m_builtInTypes[21];  // 0x10
    hkFreeList m_nodeFreeList;  // 0xb8
    hkStorageStringMap<int, hkContainerHeapAllocator> m_textMap;  // 0x128
    hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> m_namedTypeMap;  // 0x140
    hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator> m_expressionTypeMap;  // 0x158
};
