#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

NiAVObject::~NiAVObject() {
    if (m_spCollisionObject)
        m_spCollisionObject->SetSceneGraphObject(0);
    m_spCollisionObject = 0;
}

void NiAVObject::AttachParent(NiNode *pkParent) {
    if (m_pkParent)
        m_pkParent->DetachChild(this);
    m_pkParent = pkParent;
}

void NiAVObject::DetachParent() {
    m_pkParent = 0;
}

void NiAVObject::SetMaterialNeedsUpdate(bool) {
}

void NiAVObject::SetDefaultMaterialNeedsUpdateFlag(bool) {
}

void NiAVObject::UpdateTransforms(NiUpdateData &arData) {
    UpdateWorldData(&arData);
}

void NiAVObject::PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData) {
    m_pkParent = pEventualParent;
    UpdateDownwardPass(arData, 0);
    m_pkParent = 0;
}

void NiAVObject::PostAttachUpdate() {
    NiUpdateData kUpdateData;
    UpdateTransformAndBounds(kUpdateData);
    m_pkParent->UpdateUpwardPass(kUpdateData);
}

void NiAVObject::PerformOp(PerformOpFunc &arOperation) {
    arOperation(this);
}

void NiAVObject::UpdateControllers(NiUpdateData &arData) {
    if (arData.GetFlag(1)) {
        for (NiTimeController *pkControl = m_spControllers; pkControl; pkControl = pkControl->GetNext())
            pkControl->Update(arData);
    }
}

bool NiAVObject::HasTransformController() const {
    NiTimeController *pkCtrl = m_spControllers;
    if (pkCtrl) {
        do {
            if (pkCtrl->IsTransformController())
                return true;
            pkCtrl = pkCtrl->GetNext();
        } while (pkCtrl);
    }
    return false;
}

void NiAVObject::OnVisible(NiCullingProcess &) {
}

NiAVObject *NiAVObject::GetObjectByName(const BSFixedString &kName) {
    return operator==(m_kName, kName) ? this : 0;
}

void NiAVObject::ProcessClone(NiCloningProcess &kCloning) {
    NiObjectNET::ProcessClone(kCloning);
    if (m_spCollisionObject)
        m_spCollisionObject->ProcessClone(kCloning);
}

void NiAVObject::LinkObject(NiStream &kStream) {
    NiObjectNET::LinkObject(kStream);
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spCollisionObject = static_cast<NiCollisionObject *>(pObjectFromLinkID);
    if (m_spCollisionObject)
        m_spCollisionObject->Convert(kStream.GetFileVersion(), 0);
}

bool NiAVObject::RegisterStreamables(NiStream &kStream) {
    if (!NiObjectNET::RegisterStreamables(kStream))
        return false;
    if (m_spCollisionObject)
        m_spCollisionObject->RegisterStreamables(kStream);
    return true;
}

void NiAVObject::DetachFromScenegraph() {
    if (m_pkParent)
        m_pkParent->DetachChild(this);
}
