#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bscloningprocess.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tempeffects/bsdismember.local.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"

SettingT<INISettingCollection> BGSDismembermentManager::iNumSteps("iNumSteps:Dismemberment", 8);
SettingT<INISettingCollection> BGSDismembermentManager::bDisplayCutPlanes("bDisplayCutPlanes:Dismemberment", false);

namespace BSDismember {

SettingT<INISettingCollection> bDebugDismemberments("bDebugDismemberments:General", false);

BoneMapEntry::~BoneMapEntry() {}

const BSFixedString &BoneMapEntry::QKey() const {
    return pKey;
}

unsigned int BoneMapEntry::QValue() const {
    return 0;
}

void BoneMapEntry::SetValue(unsigned int auiValue) {}

FindRootFunctor::FindRootFunctor(BSTBTree<BSFixedString, unsigned int, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> &arMap) : rMap(arMap), pRoot(0), RootCount(0) {}

CloneBoneFunctor::CloneBoneFunctor(BSTBTree<BSFixedString, unsigned int, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> &arMap, const DISMEMBERMENT_CREATION_DATA &arInput, BSCloningProcess &arProc, NiNode *apRoot) : rMap(arMap), rInput(arInput), rProc(arProc), pRoot(apRoot), pHitBone(0), bStopCloning(false), bFoundHavok(false) {}

NiNode *CloneBoneFunctor::Clone() {
    return DoClone(rInput.spModelRoot, false, false);
}

NiNode *CloneBoneFunctor::QHitBone() const {
    return pHitBone;
}

}  // namespace BSDismember

BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData() {}

BGSDismembermentManager::DismemberStateRing::~DismemberStateRing() {}

void BGSDismembermentManager::AddDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) {
    if (arInput.eLimb <= BGSBodyPartDefs::LIMB_RIGHT_LEG_3 || arInput.bModelSwapDismemberment)
        StateRing.TryPush(arInput);
}
