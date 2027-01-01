#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsbonemap.h"
#include "bsmain/bsbonemap.local.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

namespace {

FillBoneMapFunctor::FillBoneMapFunctor(BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> &arBoneMap, bool abTest) : rBoneMap(arBoneMap), bTest(abTest) {}

}  // namespace

void BSBoneMap::CopyMembers(BSBoneMap *pDest, NiCloningProcess &arCloneData) {
    NiExtraData::CopyMembers(pDest, arCloneData);
}

namespace {

BoneMapCompareFunc::BoneMapCompareFunc(const BSTHashMap<BSFixedString, NiAVObject *, BSTDefaultScatterTable> &armBoneNames) : rmBoneNames(armBoneNames), bIsEqual(false) {}

bool BoneMapCompareFunc::QIsEqual() const {
    return bIsEqual;
}

}  // namespace
