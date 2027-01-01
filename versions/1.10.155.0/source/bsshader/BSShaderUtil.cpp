#include <directxmath.h>
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/bsshaderutil.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"

namespace BSGraphics { extern State gState; }

#ifdef BETAVERSION
int BSsprintf(char *, unsigned __int64, const char *, ...);
#endif

SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);

void BSShaderUtil::RecursiveSetPropertyWireframe(NiAVObject *apObject, bool abWireframe) {
    BSShaderProperty::SetFlagRecurse(apObject, BSShaderProperty::BSSP_FLAG_WIREFRAME, abWireframe, false,
        BSShaderProperty::BSSP_FLAG_COUNT);
}

bool BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3 &akViewPoint, NiCullingProcess &akCuller,
                                                              BSMultiBound *apMultiBound) {
    return GetMultiBoundVisibleAgainstActiveOccluders(akViewPoint, akCuller, apMultiBound->QShape());
}

void BSShaderUtil::CullCollectedObjects(BSGeometryListCullingProcess &aListCuller, BSCullingProcess &aCuller) {
    aListCuller.CullCollectedGeometry(&aCuller);
}

void BSShaderUtil::RenderScene(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter) {
    if (apCamera) {
        BSGraphics::gState.SetCameraData(apCamera, abAddTemporalAAJitter, 0.0f, 1.0f);
        BSShaderManager::spCamera = apCamera;
        BSShaderManager::SetCurrentAccumulator(apAccumulator);
        apAccumulator->StartAccumulating(apCamera);
        apAccumulator->FinishAccumulatingPreResolveDepth();
    }
    apAccumulator->FinishAccumulatingPostResolveDepth();
}

void BSShaderUtil::RenderScenePreResolveDepth(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter) {
    if (apCamera) {
        BSGraphics::gState.SetCameraData(apCamera, abAddTemporalAAJitter, 0.0f, 1.0f);
        BSShaderManager::spCamera = apCamera;
        BSShaderManager::SetCurrentAccumulator(apAccumulator);
        apAccumulator->StartAccumulating(apCamera);
        apAccumulator->FinishAccumulatingPreResolveDepth();
    }
}

void BSShaderUtil::RenderScenePostResolveDepth(NiCamera *apCamera, BSShaderAccumulator *apShaderAccumulator) {
    apShaderAccumulator->FinishAccumulatingPostResolveDepth();
}

namespace {

RetrieveShadowFlagFunctor::RetrieveShadowFlagFunctor() {
    bShadowReceiverFound = false;
    bShadowCasterFound = false;
}

BSVisit::BSVisitControl RetrieveShadowFlagFunctor::operator()(BSGeometry *apGeom) {
    if ((apGeom->QShaderProperty()->QFlags() & 0x4000000) <= 0 && (apGeom->QShaderProperty()->QFlags() & 0x8000000) <= 0)
        bShadowCasterFound |= (apGeom->QShaderProperty()->QFlags() & 0x200) > 0;
    if (bShadowReceiverFound && bShadowCasterFound)
        return BSVisit::Stop;
    return BSVisit::Continue;
}

bool RetrieveShadowFlagFunctor::QCasterFound() const {
    return bShadowCasterFound;
}

}  // namespace

DoEnableWeaponBlood::DoEnableWeaponBlood(unsigned int auiFlag, bool abEnabled) : uiFlag(auiFlag), bEnabled(abEnabled) {}

FindBloodDecalGeometryVisitor::FindBloodDecalGeometryVisitor() : pResult(0) {}

NiAVObject *FindBloodDecalGeometryVisitor::QResult() const {
    return pResult;
}

BSVisit::BSVisitControl FindBloodDecalGeometryVisitor::operator()(NiAVObject *apAVObject) {
    BSGeometry *pGeometry = apAVObject->IsGeometry();
    if (pGeometry && pGeometry->QShaderProperty() && ((pGeometry->QShaderProperty()->QFlags() & 0x4000000) > 0 ||
        (pGeometry->QShaderProperty()->QFlags() & 0x2000000000000) > 0))
        pResult = apAVObject;
    return static_cast<BSVisit::BSVisitControl>(pResult != 0);
}

DoSetAlphaTestRef::DoSetAlphaTestRef(unsigned int auiRef, bool (*afpGeomTest)(BSGeometry &), bool aBlendedGeomOnly) :
                                     fpGeometryTest(afpGeomTest), uiRef(auiRef), BlendedGeomOnly(aBlendedGeomOnly) {}

DoGetEditorAlphaTestRef::DoGetEditorAlphaTestRef() : sAlphaTestRef(-1) {}

BSVisit::BSVisitControl DoGetEditorAlphaTestRef::operator()(BSGeometry *apGeometry) {
    if (apGeometry->QAlphaProperty() && apGeometry->QAlphaProperty()->GetEnableEditorAlphaRef()) {
        sAlphaTestRef = apGeometry->QAlphaProperty()->GetTestRef();
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}

short DoGetEditorAlphaTestRef::QAlphaTestRef() {
    return sAlphaTestRef;
}

DoSetProjectedUVParams::DoSetProjectedUVParams(const NiColorA &arParams) : rParams(arParams) {}

DoSetProjectedUVColor::DoSetProjectedUVColor(const NiColorA &arColor) : rColor(arColor) {}

DoSetProjectedUVData::DoSetProjectedUVData(const NiColorA &arParams, const NiColorA &arColor) : rParams(arParams), rColor(arColor) {}

void BSShaderUtil::GetD3DFromNi(DirectX::XMFLOAT4X4 &kD3D, const NiTransform &kNi) {
    GetD3DFromNi(kD3D, kNi.m_Rotate, kNi.m_Translate, kNi.m_fScale);
}

void BSShaderUtil::GetD3DTransposeFromNi(DirectX::XMFLOAT4X4 &kD3D, const NiTransform &kNi) {
    GetD3DTransposeFromNi(kD3D, kNi.m_Rotate, kNi.m_Translate, kNi.m_fScale);
}

#ifdef BETAVERSION
SettingT<INISettingCollection> bOutputCombinedGeomDataWhenTinting("bOutputCombinedGeomDataWhenTinting:General", false);
#endif

namespace BSGraphics {

#ifdef BETAVERSION
void GetVertexDeclText(unsigned __int64 auiVertDecl, char *apOutDesc, unsigned int auiDescSize) {
    BSsprintf(apOutDesc, auiDescSize, "%016I64X", auiVertDecl);
}
#endif

}  // namespace BSGraphics
