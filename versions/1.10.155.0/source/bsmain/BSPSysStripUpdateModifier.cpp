#include "bsmain/bspsysstripupdatemodifier.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier() {}

void BSPSysStripUpdateModifier::CopyMembers(BSPSysStripUpdateModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
}
