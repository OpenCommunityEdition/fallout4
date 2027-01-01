#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bswatershader.h"
#include "bsshader/shaders/bswatershadermaterial.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSWaterShaderProperty.cpp"
const int VERTEX_ATTRIBUTE_COLOR = 5;

NiColorA BSWaterShaderProperty::WaterColorMult = NiColorA::WHITE;
SettingT<INISettingCollection> BSWaterShaderProperty::bForceLowDetailWater("bForceLowDetailWater:Water", false);

NiObject *BSWaterShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 28);
    return new BSWaterShaderProperty;
}

namespace CreateNS_BSWaterShaderProperty {

NiObject *Create() {
    return BSWaterShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSWaterShaderProperty

bool BSWaterShaderProperty::RegisterStreamables(NiStream &kStream) {
    return BSShaderProperty::RegisterStreamables(kStream);
}

void BSWaterShaderProperty::SaveBinary(NiStream &kStream) {
    BSShaderProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, uiWaterFlags);
}

bool BSWaterShaderProperty::IsEqual(NiObject *apObject) {
    return false;
}

void BSWaterShaderProperty::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
}

BSWaterShaderProperty::BSWaterShaderProperty() : uiWaterFlags(0), iStencilMask(0) {}

BSWaterShaderProperty::~BSWaterShaderProperty() {}

int BSWaterShaderProperty::QShader() const {
    return 10;
}

NiObject *BSWaterShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    BSWaterShaderProperty *pWaterShaderProperty = new BSWaterShaderProperty;
    BSShaderProperty::CopyMembers(pWaterShaderProperty, arCloneData);
    pWaterShaderProperty->uiWaterFlags = uiWaterFlags;
    pWaterShaderProperty->iStencilMask = iStencilMask;
    return pWaterShaderProperty;
}

void BSWaterShaderProperty::CopyMembers(BSWaterShaderProperty *pDest, NiCloningProcess &arCloneData) {
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    pDest->uiWaterFlags = uiWaterFlags;
    pDest->iStencilMask = iStencilMask;
}

BSShaderProperty::RenderPassArray *BSWaterShaderProperty::GetRenderPasses_ShadowMapOrMask(BSGeometry *apGeom,
    unsigned int auiRenderMode, BSShaderAccumulator *apAccumulator) {
    if (auiRenderMode != 14 || !bEnabled)
        return 0;
    BSRenderPass *first = kRainOcclusionMapRenderPassList.QHead();
    bool bResult = first && first->uiPassEnum != 0x10800;
    if (bResult)
        kRainOcclusionMapRenderPassList.Clear();
    if (kRainOcclusionMapRenderPassList.IsEmpty())
        kRainOcclusionMapRenderPassList.Add(BSWaterShader::pInstance, this, apGeom, 0x10800, 0, 0, 0, 0, 0);
    return &kRainOcclusionMapRenderPassList;
}

int BSWaterShaderProperty::ForEachTexture(BSShaderProperty::ForEachVisitor &arVisitor) {
    int ires = 1;
    if (pMaterial) {
        ires = arVisitor(static_cast<BSWaterShaderMaterial *>(pMaterial)->spNormalMap01);
        if (ires <= 0)
            return ires;
        ires = arVisitor(static_cast<BSLightingShaderMaterialBase *>(pMaterial)->spDiffuseTexture);
        if (ires <= 0)
            return ires;
        ires = arVisitor(static_cast<BSLightingShaderMaterialBase *>(pMaterial)->spNormalTexture);
    }
    return ires;
}

bool BSWaterShaderProperty::HasVertexColorsUtil(BSGeometry *apGeometry) {
    return apGeometry->GetVertexAttributeOffset(VERTEX_ATTRIBUTE_COLOR) != 0;
}

void BSWaterShaderProperty::DoClearRenderPasses() {
    kSimpleRenderPassArray.Clear();
    kRainOcclusionMapRenderPassList.Clear();
}
