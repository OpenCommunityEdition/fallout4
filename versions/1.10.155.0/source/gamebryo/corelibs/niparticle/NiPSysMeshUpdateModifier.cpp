#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

NiPSysMeshUpdateModifier::NiPSysMeshUpdateModifier() {}

namespace CreateNS_NiPSysMeshUpdateModifier {

NiObject *Create() {
    return NiPSysMeshUpdateModifier::CreateObject();
}

}  // namespace CreateNS_NiPSysMeshUpdateModifier

void NiPSysMeshUpdateModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    m_uiOrder = 6500;
    kStream.ReadMultipleLinkIDs();
}
