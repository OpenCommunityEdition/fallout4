#include "bsmain/bspsysstripupdatemodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/bsstrippsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

BSPSysStripUpdateModifier::BSPSysStripUpdateModifier() {}

BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier() {}

void BSPSysStripUpdateModifier::Initialize(NiPSysData *apPSysData, unsigned short ausValue, NiPoint3 *apPoint3) {
    static_cast<BSStripPSysData *>(apPSysData)->InitializePoint(ausValue);
}

void BSPSysStripUpdateModifier::CopyMembers(BSPSysStripUpdateModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_BSPSysStripUpdateModifier {

NiObject *Create() {
    return BSPSysStripUpdateModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysStripUpdateModifier

void BSPSysStripUpdateModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysStripUpdateModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}
