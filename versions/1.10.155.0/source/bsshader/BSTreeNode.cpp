#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsshader/bstreenode.h"
#include "bsshader/bstreenode.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/gamebryoenums.h"

SettingT<INIPrefSettingCollection> BSTreeNode::fLeafAnimDampenDistStart("fLeafAnimDampenDistStart:Display", 3600.0f);
SettingT<INIPrefSettingCollection> BSTreeNode::fLeafAnimDampenDistEnd("fLeafAnimDampenDistEnd:Display", 4600.0f);

namespace {

DoFindBones::DoFindBones(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &arTrunkBones, BSTArray<NiAVObject *, BSTArrayHeapAllocator> &arBranchBones) : rTrunkBones(arTrunkBones), rBranchBones(arBranchBones) {}

DoFindBoneWithCollision::DoFindBoneWithCollision(NiNode *&apBone) : pBone(apBone) {}

BSVisit::BSVisitControl DoFindBoneWithCollision::operator()(NiNode *apNode) {
    if (apNode->GetCollisionObject()) {
        pBone = apNode;
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}

}  // namespace
