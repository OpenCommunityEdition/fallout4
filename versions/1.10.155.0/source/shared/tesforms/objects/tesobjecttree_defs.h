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
    float fTrunkFlexibility;  // 0x0
    float fBranchFlexibility;  // 0x4
    float fTrunkAmplitude;  // 0x8
    float fFrontAmplitude;  // 0xc
    float fBackAmplitude;  // 0x10
    float fSideAmplitude;  // 0x14
    float fFrontFrequency;  // 0x18
    float fBackFrequency;  // 0x1c
    float fSideFrequency;  // 0x20
    float fLeafFlexibility;  // 0x24
    float fLeafAmplitude;  // 0x28
    float fLeafFrequency;  // 0x2c
};

struct BoneData {
    NiMatrix3 kLocalBoneRotation;  // 0x0
    NiPoint3 kWorldBoneDir;  // 0x30
    unsigned int uiParentWorldBoneRotationIndex;  // 0x3c
};

struct BaseTreeData : public BSIntrusiveRefCounted {
    BaseTreeData(unsigned int auiBranches);
    BSTArray<BoneData, BSTArrayHeapAllocator> kBranchBoneData;  // 0x8
    BSTArray<NiMatrix3, BSTArrayHeapAllocator> kParentWorldBoneRotations;  // 0x20
};
