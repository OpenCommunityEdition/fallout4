#include <directxmath.h>
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/bsshaderutil.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"

SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);

void BSShaderUtil::CullCollectedObjects(BSGeometryListCullingProcess &aListCuller, BSCullingProcess &aCuller) {
    aListCuller.CullCollectedGeometry(&aCuller);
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

DoSetAlphaTestRef::DoSetAlphaTestRef(unsigned int auiRef, bool (*afpGeomTest)(BSGeometry &), bool aBlendedGeomOnly) :
                                     fpGeometryTest(afpGeomTest), uiRef(auiRef), BlendedGeomOnly(aBlendedGeomOnly) {}

DoGetEditorAlphaTestRef::DoGetEditorAlphaTestRef() : sAlphaTestRef(-1) {}

short DoGetEditorAlphaTestRef::QAlphaTestRef() {
    return sAlphaTestRef;
}

DoSetProjectedUVParams::DoSetProjectedUVParams(const NiColorA &arParams) : rParams(arParams) {}

DoSetProjectedUVColor::DoSetProjectedUVColor(const NiColorA &arColor) : rColor(arColor) {}

DoSetProjectedUVData::DoSetProjectedUVData(const NiColorA &arParams, const NiColorA &arColor) : rParams(arParams), rColor(arColor) {}

void BSShaderUtil::GetD3DFromNi(DirectX::XMFLOAT4X4 &kD3D, const NiTransform &kNi) {
    GetD3DFromNi(kD3D, kNi.m_Rotate, kNi.m_Translate, kNi.m_fScale);
}
