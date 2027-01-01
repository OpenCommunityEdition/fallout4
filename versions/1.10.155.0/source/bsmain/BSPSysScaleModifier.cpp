#include "bscore/memorymanager.h"
#include "bsmain/bspsysscalemodifier.h"
#include "bsmain/bstablecurve.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

BSPSysScaleModifier::BSPSysScaleModifier() {
    spTableCurve = 0;
}

BSPSysScaleModifier::~BSPSysScaleModifier() {
    spTableCurve = 0;
}

void BSPSysScaleModifier::CopyMembers(BSPSysScaleModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->spTableCurve = spTableCurve;
}

namespace CreateNS_BSPSysScaleModifier {

NiObject *Create() {
    return BSPSysScaleModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysScaleModifier

void BSPSysScaleModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    spTableCurve = new BSTableCurve;
    spTableCurve->LoadBinary(kStream);
}

void BSPSysScaleModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysScaleModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void BSPSysScaleModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    spTableCurve->SaveBinary(kStream);
}
