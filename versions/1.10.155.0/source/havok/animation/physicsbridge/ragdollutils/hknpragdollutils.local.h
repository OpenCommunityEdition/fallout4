#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hknpPhysicsSystemData;
struct hkContainerHeapAllocator;

namespace hknpRagdollUtils {

namespace {

struct ConstraintTreeNode {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintTreeNode);
    int m_systemBodyIdx;  // 0x0
    hkArray<int, hkContainerHeapAllocator> m_systemChildConstraintIdxs;  // 0x8
    ConstraintTreeNode * m_parent;  // 0x18
    hkArray<ConstraintTreeNode *, hkContainerHeapAllocator> m_children;  // 0x20
};

class ConstraintTree {
    ConstraintTree(const ConstraintTree &);
public:
    ConstraintTree(const hknpPhysicsSystemData *);
    ~ConstraintTree();
    static ConstraintTreeNode * createConstraintTree(const hknpPhysicsSystemData *, hkArray<ConstraintTreeNode *, hkContainerHeapAllocator> &);
private:
    ConstraintTree & operator=(const ConstraintTree &);
public:
    ConstraintTreeNode * m_rootNode;  // 0x0
private:
    hkArray<ConstraintTreeNode *, hkContainerHeapAllocator> m_storage;  // 0x8
};

}  // namespace

}  // namespace hknpRagdollUtils
