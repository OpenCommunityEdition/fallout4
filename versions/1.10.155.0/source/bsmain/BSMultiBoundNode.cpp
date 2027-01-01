#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsninode.h"
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

BSMultiBoundNode::BSMultiBoundNode() : CullingMode(BSCullingProcess::BSCP_CULL_NORMAL), fLastAccumTime(0.0f) {}

BSMultiBoundNode *BSMultiBoundNode::IsMultiBoundNode() {
    return this;
}

void BSMultiBoundNode::UpdateUpwardPass(NiUpdateData &arData) {
    NiNode::UpdateUpwardPass(arData);
    UpdateWorldBound();
}

BSMultiBoundRoom *BSMultiBoundNode::GetMultiBoundRoom() {
    return 0;
}

BSMultiBoundNode::BSMultiBoundNode(NiNode *apNode) : BSNiNode(apNode, true), CullingMode(BSCullingProcess::BSCP_CULL_NORMAL),
                                   fLastAccumTime(0.0f) {}

BSMultiBoundNode::~BSMultiBoundNode() {
    spMultiBound = 0;
}

NiObject *BSMultiBoundNode::CreateClone(NiCloningProcess &arCloneData) {
    BSMultiBoundNode *pobj = new BSMultiBoundNode;
    CopyMembers(pobj, arCloneData);
    return pobj;
}

void BSMultiBoundNode::CopyMembers(BSMultiBoundNode *pDest, NiCloningProcess &arCloneData) {
    BSNiNode::CopyMembers(pDest, arCloneData);
    NiObject *pCreateClone = spMultiBound->CreateClone(arCloneData);
    pDest->spMultiBound = static_cast<BSMultiBound *>(pCreateClone);
    pDest->CullingMode = CullingMode;
}

void BSMultiBoundNode::LoadBinary(NiStream &arStream) {
    NiNode::LoadBinary(arStream);
    arStream.ReadLinkID();
    if (arStream.m_BSStreamHeader.uiVersion >= 78)
        NiStreamLoadBinary(arStream, CullingMode);
}

void BSMultiBoundNode::LinkObject(NiStream &arStream) {
    NiNode::LinkObject(arStream);
    NiObject *pObjectFromLinkID = arStream.GetObjectFromLinkID();
    spMultiBound = static_cast<BSMultiBound *>(pObjectFromLinkID);
}

bool BSMultiBoundNode::RegisterStreamables(NiStream &arStream) {
    if (!NiNode::RegisterStreamables(arStream))
        return false;
    spMultiBound->RegisterStreamables(arStream);
    return true;
}

void BSMultiBoundNode::SaveBinary(NiStream &arStream) {
    NiNode::SaveBinary(arStream);
    arStream.SaveLinkID(spMultiBound);
    NiStreamSaveBinary(arStream, CullingMode);
}

bool BSMultiBoundNode::IsEqual(NiObject *apObject) {
    NiNode::IsEqual(apObject);
    return (spMultiBound == static_cast<BSMultiBoundNode *>(apObject)->spMultiBound) ? true : false;
}

namespace CreateNS_BSMultiBoundNode {

NiObject *Create() {
    return BSMultiBoundNode::CreateObject();
}

}  // namespace CreateNS_BSMultiBoundNode

bool BSMultiBoundNode::VisibleAgainstActiveOccluders(NiPoint3 &akViewPoint, NiCullingProcess &akCuller, BSOcclusionShape *apOccluder) {
    return spMultiBound->QShape()->VisibleAgainstActiveOccluders(akViewPoint, akCuller, apOccluder);
}

BSMultiBoundNode *BSMultiBoundNode::FindMultiboundNode(NiAVObject *apObject) {
    if (apObject) {
        while (!(apObject && apObject->IsExactKindOf(&ms_RTTI) ? apObject : 0)) {
            if (!apObject->GetParent())
                return 0;
            apObject = apObject->GetParent();
        }
    }
    if (apObject && apObject->IsExactKindOf(&ms_RTTI))
        return static_cast<BSMultiBoundNode *>(apObject);
    return 0;
}

bool BSMultiBoundNode::QPointWithin(const NiPoint3 &aPoint) {
    return spMultiBound->GetPointWithin(aPoint);
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundNode::CheckBound(const NiBound &aTargetBound) {
    return spMultiBound->QShape()->CheckBound(aTargetBound);
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundNode::CheckBound(const BSMultiBound &aTargetBound) {
    return spMultiBound->QShape()->CheckBound(aTargetBound);
}
