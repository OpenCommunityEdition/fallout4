#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hknpPhysicsSystemData;
struct hkContainerHeapAllocator;

namespace hknpRagdollUtils {

namespace `anonymous-namespace' {

struct ConstraintTreeNode {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    int m_systemBodyIdx;  // 0x0
    hkArray<int, hkContainerHeapAllocator> m_systemChildConstraintIdxs;  // 0x8
    hknpRagdollUtils::`anonymous-namespace'::ConstraintTreeNode * m_parent;  // 0x18
    hkArray<ConstraintTreeNode *, hkContainerHeapAllocator> m_children;  // 0x20
};

class ConstraintTree {
    ConstraintTree(const hknpRagdollUtils::`anonymous-namespace'::ConstraintTree &);
public:
    ConstraintTree(const hknpPhysicsSystemData *);
    ~ConstraintTree();
    static hknpRagdollUtils::`anonymous-namespace'::ConstraintTreeNode * createConstraintTree(const hknpPhysicsSystemData *, hkArray<ConstraintTreeNode *, hkContainerHeapAllocator> &);
private:
    hknpRagdollUtils::`anonymous-namespace'::ConstraintTree & operator=(const hknpRagdollUtils::`anonymous-namespace'::ConstraintTree &);
public:
    hknpRagdollUtils::`anonymous-namespace'::ConstraintTreeNode * m_rootNode;  // 0x0
private:
    hkArray<ConstraintTreeNode *, hkContainerHeapAllocator> m_storage;  // 0x8
};

}  // namespace `anonymous-namespace'

}  // namespace hknpRagdollUtils
