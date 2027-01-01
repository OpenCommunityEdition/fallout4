#include "gamebryo/corelibs/nianimation/nicolordata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsyscolormodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

namespace CreateNS_NiPSysColorModifier {

NiObject * Create() {
    return NiPSysColorModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysColorModifier

void NiPSysColorModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    kStream.ReadLinkID();
}

bool NiPSysColorModifier::IsEqual(NiObject *pkObject) {
    if (!NiPSysModifier::IsEqual(pkObject))
        return false;
    if (!m_spColorData->IsEqual(static_cast<NiPSysColorModifier *>(pkObject)->m_spColorData))
        return false;
    return true;
}
