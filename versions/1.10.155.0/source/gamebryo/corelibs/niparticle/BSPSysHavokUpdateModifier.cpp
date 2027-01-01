#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bspsyshavokupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysrotationmodifier.h"

void BSPSysHavokUpdateModifier::SetCollisionObjectHandler(BSPSysHavokUpdateModifier::ICollisionObjectHandler *apHandler) {
    BSPSysHavokUpdateModifier::ICollisionObjectHandler * pICollisionObjectHandler = pCollisionObjectHandler;
    if (pICollisionObjectHandler != apHandler) {
        if (pICollisionObjectHandler)
            delete pICollisionObjectHandler;
        pCollisionObjectHandler = apHandler;
    }
}

void BSPSysHavokUpdateModifier::SetRotationModifier(NiPointer<NiPSysRotationModifier> &aspRotationModifier) {
    spRotationModifier = aspRotationModifier;
}

namespace CreateNS_BSPSysHavokUpdateModifier {

NiObject * Create() {
    return BSPSysHavokUpdateModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysHavokUpdateModifier

void BSPSysHavokUpdateModifier::LoadBinary(NiStream &arStream) {
    NiPSysMeshUpdateModifier::LoadBinary(arStream);
    arStream.ReadLinkID();
}

bool BSPSysHavokUpdateModifier::RegisterStreamables(NiStream &arStream) {
    bool breturn = NiPSysMeshUpdateModifier::RegisterStreamables(arStream);
    if (breturn &&spRotationModifier)
        spRotationModifier->RegisterStreamables(arStream);
    return breturn;
}

void BSPSysHavokUpdateModifier::PostLinkObject(NiStream &arStream) {
    NiPSysMeshUpdateModifier::PostLinkObject(arStream);
    if (spRotationModifier)
        spRotationModifier->SetSystemPointer(m_pkTarget);
}
