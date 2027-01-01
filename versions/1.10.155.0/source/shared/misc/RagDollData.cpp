#include <string.h>
#include "bscore/newoverloads.inl"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/ragdolldata.h"

RagDollData::RagDollData() : iBoneCount(0), pBoneArray(0), Bip01Rot(NiPoint3::ZERO) {}

void RagDollData::Copy(RagDollData *apCopy) {
    if (apCopy) {
        delete[] pBoneArray;
        iBoneCount = apCopy->iBoneCount;
        Bip01Rot = apCopy->Bip01Rot;
        pBoneArray = new RagDollBone[iBoneCount];
        ourMemcpy(pBoneArray, apCopy->pBoneArray, static_cast<unsigned __int64>(iBoneCount) * 28);
    }
}
