#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiNode;
class RagDollData;
class TESFile;
class TESObjectREFR;
struct RagDollBone;

struct RagDollBone {
    char iBoneID;  // 0x0
    NiPoint3 BonePos;  // 0x4
    NiPoint3 BoneRot;  // 0x10
};

class RagDollData {
public:
    RagDollData();
    ~RagDollData();
    bool Load(TESFile * apFile);
    void Copy(RagDollData * apCopy);
    bool Compare(RagDollData * apCompare);
    bool UpdateDataFromReference(TESObjectREFR * apRef);
    bool UpdateReferenceFromData(TESObjectREFR * apRef);
    static unsigned char CountRagDollBones(NiNode * apNode);
protected:
    void CreateRagDollBoneArray(TESObjectREFR * apRef);
    bool UpdateRagDollDataFromNode(NiNode * apNode, unsigned int & aiBoneIndex, bool abInit);
    bool UpdateNodeFromRagDollData(NiNode * apNode, unsigned int & aiBoneIndex);
    void UpdateBip01NodeFromRagdollData(TESObjectREFR * apRef);
    void UpdateRagDollDataFromBip01Node(TESObjectREFR * apRef);
    unsigned char iBoneCount;  // 0x0
    RagDollBone * pBoneArray;  // 0x8
    NiPoint3 Bip01Rot;  // 0x10
};
