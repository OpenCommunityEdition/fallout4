#include <intrin.h>
#include "bscore/bsthashmap.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);

BSFlattenedBoneTree::FlattenedBone::~FlattenedBone() {
}

void BSFlattenedBoneTree::FlattenedBone::Clear() {
    spGBNode = 0;
    Name = BSFixedString::QEmptyString();
    uiChildCount = 0;
    bDeferredAttach = false;
    iParent = -1;
    iFirstChild = -1;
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

bool CanBeCollapsed(const NiNode &arNode) {
    return !arNode.GetControllers() && !arNode.GetCollisionObject() && !arNode.GetExtraDataSize();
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

NiAVObject *BSFlattenedBoneTree::GetObjectByName(const BSFixedString &arName) {
    bool bdefer = true;
    NiNode *presult = 0;
    int iboneIndex = GetBoneIndex(arName);
    if (iboneIndex >= 0)
        presult = GetOrCreateBoneNode(iboneIndex, bdefer);
    NiAVObject *pboneObj = presult;
    if (!presult)
        pboneObj = NiNode::GetObjectByName(arName);
    return pboneObj;
}

BSFlattenedBoneTree *BSFlattenedBoneTree::Find(NiAVObject *apRoot, int aDepth) {
    NiAVObject *pAVObject = 0;
    if (apRoot) {
        if (apRoot->IsFinalKindOf(&ms_RTTI)) {
            pAVObject = apRoot;
        } else if (aDepth > 0) {
            NiNode *pnode = apRoot->IsNode();
            if (pnode) {
                for (unsigned int i = 0; !pAVObject && i < pnode->GetArrayCount(); ++i) {
                    NiAVObject *child = pnode->GetAt(i);
                    pAVObject = Find(child, aDepth - 1);
                }
            }
        }
    }
    return static_cast<BSFlattenedBoneTree *>(pAVObject);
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
