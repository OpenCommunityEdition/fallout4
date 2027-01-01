#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSTArrayHeapAllocator;
class NiMatrix3;
struct BoneData;

struct OBJ_TREE {
    void Endian();
    float fTrunkFlexibility;
    float fBranchFlexibility;
    float fTrunkAmplitude;
    float fFrontAmplitude;
    float fBackAmplitude;
    float fSideAmplitude;
    float fFrontFrequency;
    float fBackFrequency;
    float fSideFrequency;
    float fLeafFlexibility;
    float fLeafAmplitude;
    float fLeafFrequency;
};

struct BoneData {
    NiMatrix3 kLocalBoneRotation;
    NiPoint3 kWorldBoneDir;
    unsigned int uiParentWorldBoneRotationIndex;
};

struct BaseTreeData : public BSIntrusiveRefCounted {
    BaseTreeData(unsigned int auiBranches) : kBranchBoneData(auiBranches, auiBranches) {}
    BSTArray<BoneData, BSTArrayHeapAllocator> kBranchBoneData;
    BSTArray<NiMatrix3, BSTArrayHeapAllocator> kParentWorldBoneRotations;
};
