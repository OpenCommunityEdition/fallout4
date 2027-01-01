#pragma once
#include "havok/common/base/container/substring/hksubstring.h"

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
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkBool isNamedType(const char *) const;
    hkBool isNamedType() const;
    static hkBool isBuiltInType(hkTrackerTypeTreeNode::Type);
    static void dumpType(const hkTrackerTypeTreeNode *, hkOstream &);
    void dumpType(hkOstream &) const;
    hkTrackerTypeTreeNode(hkTrackerTypeTreeNode::Type);
    hkTrackerTypeTreeNode::Type m_type;  // 0x0
    hkSubString m_name;  // 0x8
    int m_dimension;  // 0x18
    const hkTrackerTypeTreeNode * m_contains;  // 0x20
    const hkTrackerTypeTreeNode * m_next;  // 0x28
};
