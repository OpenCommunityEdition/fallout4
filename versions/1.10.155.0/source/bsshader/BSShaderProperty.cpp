#include "bscore/bsassert.h"
#include "bsshader/bslight.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "BSShaderProperty.cpp"

void BSShaderProperty::LoadBinary(NiStream &kStream) {
    LoadBinary(kStream, pMaterial);
}

void BSShaderProperty::LinkObject(NiStream &kStream) {
    NiShadeProperty::LinkObject(kStream);
}

bool BSShaderProperty::RegisterStreamables(NiStream &kStream) {
    return NiShadeProperty::RegisterStreamables(kStream);
}

bool BSShaderProperty::IsEqual(NiObject *apObject) {
    return false;
}

void BSShaderProperty::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
}

BSShaderProperty::RenderPassArray *BSShaderProperty::GetRenderPasses_ShadowMapOrMask(BSGeometry *apGeometry, unsigned int auiValue,
                                                                                     BSShaderAccumulator *apShaderAccumulator) {
    return 0;
}

BSShaderProperty::RenderPassArray *BSShaderProperty::GetRenderPasses_LocalMap(BSGeometry *apGeometry, unsigned int auiValue,
                                                                              BSShaderAccumulator *apShaderAccumulator) {
    return 0;
}

void BSShaderProperty::DoClearRenderPasses() {}

NiObject *BSShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    BSASSERT(464, false, "BSShaderProperty::CreateClone(): Trying to clone an abstract class.");
    return 0;
}

void BSShaderProperty::SetMotionBlurred(bool abIsMotionBlurred) {
    BSASSERT(629, false, "Motion blur feature not supported");
}

void BSShaderProperty::RenderPassArray::AddHead(BSRenderPass *apPass) {
    apPass->SetNext(pPassList);
    pPassList = apPass;
}

BSRenderPass *BSShaderProperty::RenderPassArray::MoveHeadToOtherArray(BSShaderProperty::RenderPassArray *apOtherArray) {
    BSRenderPass *pPassList2 = pPassList;
    pPassList = pPassList2->GetNext();
    pPassList2->SetNext(apOtherArray->pPassList);
    apOtherArray->pPassList = pPassList2;
    return pPassList2;
}

bool BSShaderProperty::SetupGeometry(BSGeometry *apGeometry) {
    return true;
}

bool BSShaderProperty::CanMerge(const BSShaderProperty *apProp) const {
    BSASSERT(844, pMaterial != 0, "Material nullptr");
    BSASSERT(845, apProp && apProp->pMaterial, "Material nullptr");
    return ulFlags == apProp->ulFlags && m_kName == apProp->m_kName && pMaterial->IsCopy(apProp->pMaterial);
}

void BSShaderProperty::SetPreRegisteredMaterial(BSShaderMaterial *apMaterial) {
    BSShaderMaterial *pMaterial2 = pMaterial;
    apMaterial->IncRef();
    if (pMaterial2)
        BSMaterialManager::QInstance().UnregisterMaterial(pMaterial2);
    pMaterial = apMaterial;
}

unsigned int BSShaderProperty::RenderPassArray::CountSize() const {
    unsigned int uiValue = 0;
    BSRenderPass *pPassList2 = pPassList;
    for (; pPassList2; ++uiValue)
        pPassList2 = pPassList2->GetNext();
    return uiValue;
}

bool BSShaderProperty::QCanBeAffectedByLight(BSLight *apLight) const {
    return apLight->QAffectLand() || ((ulFlags & 0x4000) <= 0 && (ulFlags & 0x400000000000) <= 0);
}

const BSFixedString &BSShaderProperty::GetRootName() const {
    static BSFixedString sNullRootName;
    return sNullRootName;
}
