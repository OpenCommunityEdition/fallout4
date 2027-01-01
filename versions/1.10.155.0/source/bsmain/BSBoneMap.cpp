#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsbonemap.h"
#include "bsmain/bsbonemap.local.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSBoneMap::BSBoneMap() : NiExtraData(TagS) {}

namespace {

FillBoneMapFunctor::FillBoneMapFunctor(BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> &arBoneMap, bool abTest) :
                                       rBoneMap(arBoneMap), bTest(abTest) {}

}  // namespace

void BSBoneMap::Create(NiAVObject *ap3D) {
    if (ap3D) {
        NiExtraData *pExtraData = ap3D->GetExtraData(TagS);
        if (pExtraData)
            static_cast<BSBoneMap *>(pExtraData)->RefreshMap(ap3D);
        else
            ap3D->AddExtraData(TagS, new BSBoneMap(ap3D));
    }
}

void BSBoneMap::CopyMembers(BSBoneMap *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
}

void BSBoneMap::LoadBinary(NiStream &arStream) {
    NiExtraData::LoadBinary(arStream);
}

void BSBoneMap::LinkObject(NiStream &arStream) {
    NiExtraData::LinkObject(arStream);
}

bool BSBoneMap::RegisterStreamables(NiStream &arStream) {
    return NiExtraData::RegisterStreamables(arStream);
}

void BSBoneMap::SaveBinary(NiStream &arStream) {
    NiExtraData::SaveBinary(arStream);
}

namespace {

BoneMapCompareFunc::BoneMapCompareFunc(const BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> &armBoneNames) :
                                       rmBoneNames(armBoneNames), bIsEqual(false) {}

bool BoneMapCompareFunc::QIsEqual() const {
    return bIsEqual;
}

}  // namespace
