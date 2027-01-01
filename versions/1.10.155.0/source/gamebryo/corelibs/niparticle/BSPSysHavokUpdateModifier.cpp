#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

BSPSysHavokUpdateModifier::BSPSysHavokUpdateModifier() : NiPSysMeshUpdateModifier(HavokUpdateModTagS.QString()),
                                                     pCollisionObjectHandler(0) {
    spRotationModifier = 0;
}

void BSPSysHavokUpdateModifier::SetCollisionObjectHandler(BSPSysHavokUpdateModifier::ICollisionObjectHandler *apHandler) {
    BSPSysHavokUpdateModifier::ICollisionObjectHandler *pICollisionObjectHandler = pCollisionObjectHandler;
    if (pICollisionObjectHandler != apHandler) {
        if (pICollisionObjectHandler)
            delete pICollisionObjectHandler;
        pCollisionObjectHandler = apHandler;
    }
}

void BSPSysHavokUpdateModifier::SetRotationModifier(NiPointer<NiPSysRotationModifier> &aspRotationModifier) {
    spRotationModifier = aspRotationModifier;
}

void BSPSysHavokUpdateModifier::CopyMembers(BSPSysHavokUpdateModifier *apDest, NiCloningProcess &arCloning) {
    NiPSysMeshUpdateModifier::CopyMembers(apDest, arCloning);
    if (spRotationModifier) {
        NiObject *pCreateClone = spRotationModifier->CreateClone(arCloning);
        apDest->spRotationModifier = static_cast<NiPSysRotationModifier *>(pCreateClone);
    }
}

void BSPSysHavokUpdateModifier::ProcessClone(NiCloningProcess &arCloning) {
    NiPSysMeshUpdateModifier::ProcessClone(arCloning);
    if (spRotationModifier)
        spRotationModifier->ProcessClone(arCloning);
}

namespace CreateNS_BSPSysHavokUpdateModifier {

NiObject *Create() {
    return BSPSysHavokUpdateModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysHavokUpdateModifier

void BSPSysHavokUpdateModifier::LoadBinary(NiStream &arStream) {
    NiPSysMeshUpdateModifier::LoadBinary(arStream);
    arStream.ReadLinkID();
}

void BSPSysHavokUpdateModifier::LinkObject(NiStream &arStream) {
    NiPSysMeshUpdateModifier::LinkObject(arStream);
    NiObject *pObjectFromLinkID = arStream.GetObjectFromLinkID();
    spRotationModifier = static_cast<NiPSysRotationModifier *>(pObjectFromLinkID);
}

bool BSPSysHavokUpdateModifier::RegisterStreamables(NiStream &arStream) {
    bool breturn = NiPSysMeshUpdateModifier::RegisterStreamables(arStream);
    if (breturn && spRotationModifier)
        spRotationModifier->RegisterStreamables(arStream);
    return breturn;
}

void BSPSysHavokUpdateModifier::SaveBinary(NiStream &arStream) {
    NiPSysMeshUpdateModifier::SaveBinary(arStream);
    arStream.SaveLinkID(spRotationModifier);
}

void BSPSysHavokUpdateModifier::PostLinkObject(NiStream &arStream) {
    NiPSysMeshUpdateModifier::PostLinkObject(arStream);
    if (spRotationModifier)
        spRotationModifier->SetSystemPointer(m_pkTarget);
}
