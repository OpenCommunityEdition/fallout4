#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"

namespace CreateNS_NiPSysData {

NiObject * Create() {
    return NiPSysData::CreateObject();
}

}  // namespace CreateNS_NiPSysData

void NiPSysData::LinkObject(NiStream &kStream) {
    NiParticlesData::LinkObject(kStream);
}

bool NiPSysData::RegisterStreamables(NiStream &kStream) {
    return NiParticlesData::RegisterStreamables(kStream);
}
