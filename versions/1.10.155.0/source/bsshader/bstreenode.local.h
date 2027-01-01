#pragma once
#include "gamebryo/gamebryoenums.h"

class BSTArrayHeapAllocator;
class NiAVObject;
class NiNode;
template <class T, class U> class BSTArray;

namespace {

class DoFindBones {
public:
    DoFindBones(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, BSTArray<NiAVObject *, BSTArrayHeapAllocator> &);
    BSVisit::BSVisitControl operator()(NiAVObject *);
private:
    DoFindBones & operator=(const DoFindBones &);
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> & rTrunkBones;  // 0x0
    BSTArray<NiAVObject *, BSTArrayHeapAllocator> & rBranchBones;  // 0x8
};

class DoFindBoneWithCollision {
public:
    DoFindBoneWithCollision(NiNode *&);
    BSVisit::BSVisitControl operator()(NiNode *);
private:
    DoFindBoneWithCollision & operator=(const DoFindBoneWithCollision &);
    NiNode *& pBone;  // 0x0
};

}  // namespace
