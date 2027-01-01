#pragma once
#include "gamebryo/gamebryoenums.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
template <class T, class U> class BSTArray;

namespace `anonymous-namespace' {

class DoFindBones {
public:
    DoFindBones(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, BSTArray<NiAVObject *, BSTArrayHeapAllocator> &);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    `anonymous-namespace'::DoFindBones & operator=(const `anonymous-namespace'::DoFindBones &);
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> & rTrunkBones;  // 0x0
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> & rBranchBones;  // 0x8
};

class DoFindBoneWithCollision {
public:
    DoFindBoneWithCollision(NiNode *&);
    BSVisit::BSVisitControl operator()(NiNode *);
private:
    `anonymous-namespace'::DoFindBoneWithCollision & operator=(const `anonymous-namespace'::DoFindBoneWithCollision &);
    NiNode *& pBone;  // 0x0
};

}  // namespace `anonymous-namespace'
