#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsdecalnode.h"
#include "shared/misc/bgsdecalnode.local.h"
#include "shared/tempeffects/bstempeffect.h"

void BGSDecalNode::AttachChildEffect(BSTempEffect *apDecal, bool bFirstAvail) {
    NiNode::AttachChild(apDecal->Get3D(), bFirstAvail);
}

namespace {

RemoveDecalFunctor::RemoveDecalFunctor(BSTempEffect *apEffect) : pEffect(apEffect) {}

BSContainer::ForEachResult RemoveDecalFunctor::operator()(const NiPointer<BSTempEffect> &arEffectPtr, bool &arbShouldDelete) const {
    if (arEffectPtr == pEffect) {
        arbShouldDelete = true;
        return BSContainer::Stop;
    }
    arbShouldDelete = false;
    return BSContainer::Continue;
}

RemoveTempDecalFunctor::RemoveTempDecalFunctor(NiAVObject *apAVObj) : pAVObj(apAVObj) {}

}  // namespace

NiObject *BGSDecalNode::CreateClone(NiCloningProcess &arCloningProcess) {
    return BGSDecalManager::QInstance().CreateDecalNode(0, false);
}

void BGSDecalNode::ProcessClone(NiCloningProcess &arCloningProcess) {}

void BGSDecalNode::CopyMembers(BGSDecalNode *apDecalNode, NiCloningProcess &arCloningProcess) {}
