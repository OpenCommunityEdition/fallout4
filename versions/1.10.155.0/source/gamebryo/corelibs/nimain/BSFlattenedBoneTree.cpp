#include <intrin.h>
#include "bscore/bsthashmap.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);

BSFlattenedBoneTree::FlattenedBone::~FlattenedBone() {
}

namespace {

void ChildBoneAccum::AddChild(int aChildIndex) {
    unsigned short usChildCount = uiChildCount;
    uiChildCount = usChildCount + 1;
    if (usChildCount == 0)
        iFirstChild = aChildIndex;
}

bool IsCollapsibleNodeType(const NiAVObject *apObj) {
    if (!apObj)
        return false;
    if (const_cast<NiAVObject *>(apObj)->IsExactKindOf(&NiNode::ms_RTTI))
        return true;
    return false;
}

}  // namespace

BSFlattenedBoneTree::BSFlattenedBoneTree(unsigned int auiNumChildren) : NiNode(auiNumChildren), iBoneCount(0), iExpandedBoneCount(0),
                                         pBoneA(0) {}

void BSFlattenedBoneTree::UpdateDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags) {
    AttachDeferredNodes();
    NiNode::UpdateDownwardPass(arUpdateData, auFlags);
    UpdateBoneArray();
}

void BSFlattenedBoneTree::UpdateSelectedDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags) {
    if (!(static_cast<unsigned char>(arUpdateData.QFlags() >> 1) & 1))
        AttachDeferredNodes();
    NiNode::UpdateSelectedDownwardPass(arUpdateData, auFlags);
    UpdateBoneArray();
}

void BSFlattenedBoneTree::UpdateRigidDownwardPass(NiUpdateData &arUpdateData, unsigned int auFlags) {
    AttachDeferredNodes();
    NiNode::UpdateRigidDownwardPass(arUpdateData, auFlags);
    UpdateBoneArray();
}

void BSFlattenedBoneTree::UpdateTransformAndBounds(NiUpdateData &arData) {
    AttachDeferredNodes();
    NiNode::UpdateTransformAndBounds(arData);
}

NiNode *BSFlattenedBoneTree::GetOrCreateBoneNode(const BSFixedString &arBoneName, bool &arDefer) {
    int iboneIndex = GetBoneIndex(arBoneName);
    if (iboneIndex >= 0)
        return GetOrCreateBoneNode(iboneIndex, arDefer);
    return 0;
}

NiNode *BSFlattenedBoneTree::GetBoneNode(const BSFixedString &arBoneName) {
    NiNode *pNode = 0;
    int iboneIndex = GetBoneIndex(arBoneName);
    if (iboneIndex >= 0) {
        BSFlattenedBoneTree::FlattenedBone *slot = &pBoneA[iboneIndex];
        if (slot->spGBNode)
            pNode = slot->spGBNode;
    }
    return pNode;
}

NiNode *BSFlattenedBoneTree::GetBoneNode(int aiBone) const {
    NiNode *presult = 0;
    if (aiBone < 0)
        return const_cast<BSFlattenedBoneTree *>(this);
    BSFlattenedBoneTree::FlattenedBone *bone = &pBoneA[aiBone];
    if (bone->spGBNode)
        presult = bone->spGBNode;
    return presult;
}

bool BSFlattenedBoneTree::RemoveAVObjectFromScenegraph(NiNode *apRoot, NiAVObject *apObject) {
    if (apRoot) {
        if (apObject) {
            BSFlattenedBoneTree *pboneTree = Find(apRoot, 1);
            if (pboneTree) {
                int boneIndex = pboneTree->GetBoneIndex(apObject->GetName());
                if (boneIndex < 0)
                    return false;
                pboneTree->RemoveBone(boneIndex);
                return true;
            }
            apObject->DetachFromScenegraph();
            return false;
        }
    }
    return false;
}
