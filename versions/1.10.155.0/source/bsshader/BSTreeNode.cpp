#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bstreenode.h"
#include "bsshader/bstreenode.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/gamebryoenums.h"

SettingT<INIPrefSettingCollection> BSTreeNode::fLeafAnimDampenDistStart("fLeafAnimDampenDistStart:Display", 3600.0f);
SettingT<INIPrefSettingCollection> BSTreeNode::fLeafAnimDampenDistEnd("fLeafAnimDampenDistEnd:Display", 4600.0f);

BSTreeNode::~BSTreeNode() {
}

void BSTreeNode::LinkObject(NiStream &arStream) {
    BSLeafAnimNode::LinkObject(arStream);
    unsigned int i = 0;
    while (i < kTrunkBones.QSize())
        (&kTrunkBones.GetFirst())[i++] = static_cast<NiAVObject *>(arStream.GetObjectFromLinkID());
    for (unsigned int j = 0; j < kBranchBones.QSize(); ++j)
        (&kBranchBones.GetFirst())[j] = static_cast<NiAVObject *>(arStream.GetObjectFromLinkID());
}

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

bool BSTreeNode::RegisterStreamables(NiStream &arStream) {
    if (!BSLeafAnimNode::RegisterStreamables(arStream))
        return false;
    for (unsigned int i = 0; i < kTrunkBones.QSize(); ++i)
        kTrunkBones[i]->RegisterStreamables(arStream);
    for (unsigned int j = 0; j < kBranchBones.QSize(); ++j)
        kBranchBones[j]->RegisterStreamables(arStream);
    return true;
}

void BSTreeNode::SaveBinary(NiStream &arStream) {
    BSLeafAnimNode::SaveBinary(arStream);
    unsigned int i = kTrunkBones.QSize();
    NiBinaryStream *writer = &arStream.Ostr();
    NiStreamSaveBinary(arStream, i);
    for (unsigned int j = 0; j < kTrunkBones.QSize(); ++j)
        arStream.SaveLinkID(kTrunkBones[j]);
    i = kBranchBones.QSize();
    writer = &arStream.Ostr();
    NiStreamSaveBinary(arStream, i);
    for (unsigned int k = 0; k < kBranchBones.QSize(); ++k)
        arStream.SaveLinkID(kBranchBones[k]);
}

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
