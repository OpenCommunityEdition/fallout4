#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bspsyssimplecolormodifier.h"
#include "bsshader/bspsyssimplecolormodifier.local.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"
#include "gamebryo/gamebryoenums.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

BSPSysSimpleColorModifier::BSPSysSimpleColorModifier() : fFadeInPct(0.0f), fFadeOutPct(0.0f), fColor1EndPct(0.0f), fColor2StartPct(0.0f),
                                                     fColor2EndPct(0.0f), fColor3StartPct(0.0f), bSetupSystem(false) {}

namespace {

BSVisit::BSVisitControl CreateUniqueMaterialFunctor::operator()(BSGeometry *apGeometry) {
    if (apGeometry->QShaderProperty())
        apGeometry->QShaderProperty()->SetMaterial(const_cast<BSShaderMaterial *>(apGeometry->QShaderProperty()->QMaterial()), true);
    return BSVisit::Continue;
}

}  // namespace

void BSPSysSimpleColorModifier::CopyMembers(BSPSysSimpleColorModifier *pkDest, NiCloningProcess &kCloning) {
    NiPSysModifier::CopyMembers(pkDest, kCloning);
    pkDest->kColor1 = kColor1;
    pkDest->kColor2 = kColor2;
    pkDest->kColor3 = kColor3;
    pkDest->fFadeInPct = fFadeInPct;
    pkDest->fFadeOutPct = fFadeOutPct;
    pkDest->fColor1EndPct = fColor1EndPct;
    pkDest->fColor2StartPct = fColor2StartPct;
    pkDest->fColor2EndPct = fColor2EndPct;
    pkDest->fColor3StartPct = fColor3StartPct;
}

NiObject *BSPSysSimpleColorModifier::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
    return new BSPSysSimpleColorModifier;
}

namespace CreateNS_BSPSysSimpleColorModifier {

NiObject *Create() {
    return BSPSysSimpleColorModifier::CreateObject();
}

}  // namespace CreateNS_BSPSysSimpleColorModifier

void BSPSysSimpleColorModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysSimpleColorModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}
