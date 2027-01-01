#pragma once
#include "havok/common/base/container/substring/hksubstring.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkBool;
class hkOstream;
class hkTrackerTypeTreeNode;

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_CLASS_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_NAMED,
        TYPE_ENUM,
        TYPE_CLASS,
        TYPE_ARRAY,
        TYPE_INT_VALUE,
        TYPE_END,
    };
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkBool isNamedType(const char *) const;
    hkBool isNamedType() const;
    static hkBool isBuiltInType(Type);
    static void dumpType(const hkTrackerTypeTreeNode *, hkOstream &);
    void dumpType(hkOstream &) const;
    hkTrackerTypeTreeNode(Type);
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode *m_contains;
    const hkTrackerTypeTreeNode *m_next;
};
