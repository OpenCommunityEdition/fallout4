#pragma once
#include "bscore/bscoretypes.h"

class BSTArrayHeapAllocator;
class NiTransform;
struct BSNavmeshVertex;
struct NavMeshWarningData;
template <class T, class U> class BSTArray;

namespace `anonymous-namespace' {

class NavMeshWarningTracker {
public:
    NavMeshWarningTracker(BSTArray<NavMeshWarningData, BSTArrayHeapAllocator> *);
    void Warn(const NavMeshWarningData &);
    unsigned int QWarningCount();
private:
    BSTArray<NavMeshWarningData, BSTArrayHeapAllocator> * pWarningArrayA;  // 0x0
    unsigned int uiWarningCount;  // 0x8
};

struct Transformer {
private:
    Transformer(const `anonymous-namespace'::Transformer &);
public:
    Transformer(const NiTransform &);
    BSContainer::ForEachResult operator()(BSNavmeshVertex &);
private:
    `anonymous-namespace'::Transformer & operator=(const `anonymous-namespace'::Transformer &);
    const NiTransform & Transform;  // 0x0
};

}  // namespace `anonymous-namespace'
