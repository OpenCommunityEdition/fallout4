#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

#undef BS_FILE
#define BS_FILE "BSPSysHavokUpdateModifier.cpp"

BSFixedString BSPSysHavokUpdateModifier::HavokUpdateModTagS("BSPSysHavokUpdateModifier");

BSPSysHavokUpdateModifier::BSPSysHavokUpdateModifier() : NiPSysMeshUpdateModifier(HavokUpdateModTagS.QString()),
                                                     pCollisionObjectHandler(0) {}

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

NiObject *BSPSysHavokUpdateModifier::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_PARTICLES, true, BS_FILE, 171);
    return new BSPSysHavokUpdateModifier;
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

bool BSPSysHavokUpdateModifier::IsEqual(NiObject *apObject) {
    bool bequal = NiPSysMeshUpdateModifier::IsEqual(apObject);
    if (bequal)
        bequal &= (!spRotationModifier && !static_cast<BSPSysHavokUpdateModifier *>(apObject)->spRotationModifier)
            || (spRotationModifier && static_cast<BSPSysHavokUpdateModifier *>(apObject)->spRotationModifier
            && spRotationModifier->IsEqual(static_cast<BSPSysHavokUpdateModifier *>(apObject)->spRotationModifier));
    return bequal;
}

void BSPSysHavokUpdateModifier::PostLinkObject(NiStream &arStream) {
    NiPSysMeshUpdateModifier::PostLinkObject(arStream);
    if (spRotationModifier)
        spRotationModifier->SetSystemPointer(m_pkTarget);
}
