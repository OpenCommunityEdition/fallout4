#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> BSWaterShaderProperty::bForceLowDetailWater("bForceLowDetailWater:Water", false);

NiObject *BSWaterShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, __FILE__, __LINE__);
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

bool BSWaterShaderProperty::IsEqual(NiObject *apObject) {
    return false;
}

void BSWaterShaderProperty::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
}

int BSWaterShaderProperty::QShader() const {
    return 10;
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
