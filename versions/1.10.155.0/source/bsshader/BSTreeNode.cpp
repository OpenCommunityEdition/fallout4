#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bstreenode.h"
#include "bsshader/bstreenode.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/gamebryoenums.h"

SettingT<INIPrefSettingCollection> BSTreeNode::fLeafAnimDampenDistStart("fLeafAnimDampenDistStart:Display", 3600.0f);
SettingT<INIPrefSettingCollection> BSTreeNode::fLeafAnimDampenDistEnd("fLeafAnimDampenDistEnd:Display", 4600.0f);

namespace {

DoFindBones::DoFindBones(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &arTrunkBones,
                         BSTArray<NiAVObject *, BSTArrayHeapAllocator> &arBranchBones) : rTrunkBones(arTrunkBones),
                         rBranchBones(arBranchBones) {}

DoFindBoneWithCollision::DoFindBoneWithCollision(NiNode *&apBone) : pBone(apBone) {}

BSVisit::BSVisitControl DoFindBoneWithCollision::operator()(NiNode *apNode) {
    if (apNode->GetCollisionObject()) {
        pBone = apNode;
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}

}  // namespace

bool BSTreeNode::IsEqual(NiObject *apObject) {
    return BSLeafAnimNode::IsEqual(apObject);
}

void BSTreeNode::OnVisible(NiCullingProcess &arCuller) {
    BSLeafAnimNode::OnVisible(arCuller);
}

void BSTreeNode::CopyMembers(BSTreeNode *pDest, NiCloningProcess &arCloneData) {
    BSLeafAnimNode::CopyMembers(pDest, arCloneData);
    kTrunkBones.CopyTo(pDest->kTrunkBones);
    kBranchBones.CopyTo(pDest->kBranchBones);
    pDest->fDistanceBetweenLODTrees = fDistanceBetweenLODTrees;
    pDest->uiBranchAnimationRangeStart = uiBranchAnimationRangeStart;
    pDest->uiNumBranchesToAnimate = uiNumBranchesToAnimate;
}

BSMultiBoundNode *BSTreeNode::GetMultiBoundNode() {
    if (*m_kChildren.QBase())
        return (*m_kChildren.QBase())->IsMultiBoundNode();
    return 0;
}
