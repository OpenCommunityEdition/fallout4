#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspsysscalemodifier.h"
#include "bsmain/bstablecurve.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

#undef BS_FILE
#define BS_FILE "BSPSysScaleModifier.cpp"

BSPSysScaleModifier::BSPSysScaleModifier(const char *pcName, BSTableCurve *apTableCurve) : NiPSysModifier(BSFixedString(pcName), 3000),
    spTableCurve(apTableCurve) {
}

BSPSysScaleModifier::BSPSysScaleModifier() {}

BSPSysScaleModifier::~BSPSysScaleModifier() {
    spTableCurve = 0;
}

NiObject *BSPSysScaleModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 76);
    BSPSysScaleModifier *pkObject = new BSPSysScaleModifier;
    NiPSysModifier::CopyMembers(pkObject, kCloning);
    pkObject->spTableCurve = spTableCurve;
    return pkObject;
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
