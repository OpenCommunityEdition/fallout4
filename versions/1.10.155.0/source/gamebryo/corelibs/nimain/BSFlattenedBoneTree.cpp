#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.local.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);

namespace {

void ChildBoneAccum::AddChild(int aChildIndex) {
    unsigned short usChildCount = uiChildCount;
    uiChildCount = usChildCount + 1;
    if (usChildCount == 0)
        iFirstChild = aChildIndex;
}

}  // namespace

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

NiNode * BSFlattenedBoneTree::GetOrCreateBoneNode(const BSFixedString &arBoneName, bool &arDefer) {
    int iboneIndex = GetBoneIndex(arBoneName);
    if (iboneIndex >= 0)
        return GetOrCreateBoneNode(iboneIndex, arDefer);
    return 0;
}

NiNode * BSFlattenedBoneTree::GetBoneNode(const BSFixedString &arBoneName) {
    NiNode * pNode = 0;
    int iboneIndex = GetBoneIndex(arBoneName);
    if (iboneIndex >= 0) {
        BSFlattenedBoneTree::FlattenedBone * slot = &pBoneA[iboneIndex];
        if (slot->spGBNode)
            pNode = slot->spGBNode;
    }
    return pNode;
}
