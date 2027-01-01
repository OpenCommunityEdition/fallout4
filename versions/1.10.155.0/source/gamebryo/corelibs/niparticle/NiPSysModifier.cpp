#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

NiPSysModifier::NiPSysModifier(const BSFixedString &kName, unsigned int uiOrder) {
    m_uiOrder = uiOrder;
    m_pkTarget = 0;
    m_bActive = true;
    m_kName = kName;
}

NiPSysModifier::NiPSysModifier() {
    m_uiOrder = 3000;
    m_pkTarget = 0;
    m_bActive = true;
}

void NiPSysModifier::Initialize(NiPSysData *__formal, unsigned short __formal_, NiPoint3 *__formal__) {
}

void NiPSysModifier::HandleReset() {
}

void NiPSysModifier::SetSystemPointer(NiParticleSystem *pkTarget) {
    m_pkTarget = pkTarget;
}

void NiPSysModifier::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
    kStream.GetObjectFromLinkID();
}
