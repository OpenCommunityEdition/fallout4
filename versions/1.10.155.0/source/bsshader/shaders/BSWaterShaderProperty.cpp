#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSWaterShaderProperty.cpp"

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

void BSWaterShaderProperty::DoClearRenderPasses() {
    kSimpleRenderPassArray.Clear();
    kRainOcclusionMapRenderPassList.Clear();
}
