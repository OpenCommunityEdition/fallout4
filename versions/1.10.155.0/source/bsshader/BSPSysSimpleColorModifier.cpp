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
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/gamebryoenums.h"

#undef BS_FILE
#define BS_FILE "BSPSysSimpleColorModifier.cpp"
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

NiObject *BSPSysSimpleColorModifier::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 260);
    BSPSysSimpleColorModifier *pkObject = new BSPSysSimpleColorModifier;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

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

void BSPSysSimpleColorModifier::LoadBinary(NiStream &kStream) {
    NiPSysModifier::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, fFadeInPct);
    NiStreamLoadBinary(kStream, fFadeOutPct);
    NiStreamLoadBinary(kStream, fColor1EndPct);
    NiStreamLoadBinary(kStream, fColor2StartPct);
    NiStreamLoadBinary(kStream, fColor2EndPct);
    NiStreamLoadBinary(kStream, fColor3StartPct);
    kColor1.LoadBinary(kStream);
    kColor2.LoadBinary(kStream);
    kColor3.LoadBinary(kStream);
}

void BSPSysSimpleColorModifier::LinkObject(NiStream &kStream) {
    NiPSysModifier::LinkObject(kStream);
}

bool BSPSysSimpleColorModifier::RegisterStreamables(NiStream &kStream) {
    return NiPSysModifier::RegisterStreamables(kStream);
}

void BSPSysSimpleColorModifier::SaveBinary(NiStream &kStream) {
    NiPSysModifier::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, fFadeInPct);
    NiStreamSaveBinary(kStream, fFadeOutPct);
    NiStreamSaveBinary(kStream, fColor1EndPct);
    NiStreamSaveBinary(kStream, fColor2StartPct);
    NiStreamSaveBinary(kStream, fColor2EndPct);
    NiStreamSaveBinary(kStream, fColor3StartPct);
    kColor1.SaveBinary(kStream);
    kColor2.SaveBinary(kStream);
    kColor3.SaveBinary(kStream);
}
