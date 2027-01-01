#include "bscore/memorymanager.h"
#include "bsmain/bsparentvelocitymodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

NiObject *BSParentVelocityModifier::CreateClone(NiCloningProcess &arCloneData) {
    BSParentVelocityModifier *pParentVelocityModifier = new BSParentVelocityModifier;
    NiPSysModifier::CopyMembers(pParentVelocityModifier, arCloneData);
    pParentVelocityModifier->fDamping = fDamping;
    return pParentVelocityModifier;
}

void BSParentVelocityModifier::CopyMembers(BSParentVelocityModifier *apDest, NiCloningProcess &arCloneData) {
    NiPSysModifier::CopyMembers(apDest, arCloneData);
    apDest->fDamping = fDamping;
}

NiObject *BSParentVelocityModifier::CreateObject() {
    return new BSParentVelocityModifier;
}

namespace CreateNS_BSParentVelocityModifier {

NiObject *Create() {
    return new BSParentVelocityModifier;
}

}  // namespace CreateNS_BSParentVelocityModifier

void BSParentVelocityModifier::LoadBinary(NiStream &arStream) {
    NiPSysModifier::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, fDamping);
}

void BSParentVelocityModifier::LinkObject(NiStream &arStream) {
    NiPSysModifier::LinkObject(arStream);
}

bool BSParentVelocityModifier::RegisterStreamables(NiStream &arStream) {
    return NiPSysModifier::RegisterStreamables(arStream);
}

void BSParentVelocityModifier::SaveBinary(NiStream &arStream) {
    NiPSysModifier::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fDamping);
}

bool BSParentVelocityModifier::IsEqual(NiObject *apObject) {
    bool bres = NiPSysModifier::IsEqual(apObject);
    if (bres)
        bres = static_cast<BSParentVelocityModifier *>(apObject)->fDamping == fDamping;
    return bres;
}
