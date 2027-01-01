#include "bscore/memorymanager.h"
#include "bsmain/bsparentvelocitymodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

BSParentVelocityModifier::BSParentVelocityModifier() {
    m_uiOrder = 3000;
    pntLast = NiPoint3::ZERO;
    velLast = NiPoint3::ZERO;
    fTimeLast = 0.0f;
    fDamping = 0.0f;
    fLastTimeDelta = 0.0f;
}

void BSParentVelocityModifier::HandleReset() {
    pntLast = NiPoint3::ZERO;
}

void BSParentVelocityModifier::CopyMembers(BSParentVelocityModifier *apDest, NiCloningProcess &arCloneData) {
    NiPSysModifier::CopyMembers(apDest, arCloneData);
    apDest->fDamping = fDamping;
}

namespace CreateNS_BSParentVelocityModifier {

NiObject *Create() {
    return new BSParentVelocityModifier;
}

}  // namespace CreateNS_BSParentVelocityModifier

void BSParentVelocityModifier::LinkObject(NiStream &arStream) {
    NiPSysModifier::LinkObject(arStream);
}

bool BSParentVelocityModifier::RegisterStreamables(NiStream &arStream) {
    return NiPSysModifier::RegisterStreamables(arStream);
}
