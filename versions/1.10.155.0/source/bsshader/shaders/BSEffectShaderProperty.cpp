#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bseffectshadermaterial.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bseffectshaderproperty.local.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "Shaders\\BSEffectShaderProperty.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

NiObject *BSEffectShaderProperty::CreateObject() {
    AutoMemContext memContext(MC_GB_SYSTEM, true, BS_FILE, 38);
    return new BSEffectShaderProperty;
}

namespace CreateNS_BSEffectShaderProperty {

NiObject *Create() {
    return BSEffectShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSEffectShaderProperty

bool BSEffectShaderProperty::RegisterStreamables(NiStream &kStream) {
    return BSShaderProperty::RegisterStreamables(kStream);
}

bool BSEffectShaderProperty::IsEqual(NiObject *pkObject) {
    return BSShaderProperty::IsEqual(pkObject);
}

void BSEffectShaderProperty::PostLinkObject(NiStream &kStream) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 193);
    BSShaderProperty::PostLinkObject(kStream);
}

BSEffectShaderProperty::BSEffectShaderProperty() : pEnvCubeEmitter(0), pExternalEmitColor(0) {
    SetMaterial(BSEffectShaderMaterial::pEffectDefault, false);
    SetFlag(31, true);
    SetFlag(32, true);
}

BSEffectShaderProperty::~BSEffectShaderProperty() {}

int BSEffectShaderProperty::QShader() const {
    return 0;
}

NiObject *BSEffectShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, __FILE__, __LINE__);
    BSEffectShaderProperty *pEffectShaderProperty = new BSEffectShaderProperty;
    etMemContextS = MC_RENDER_PROPERTY;
    BSShaderProperty::CopyMembers(pEffectShaderProperty, arCloneData);
    return pEffectShaderProperty;
}

void BSEffectShaderProperty::CopyMembers(BSEffectShaderProperty *pDest, NiCloningProcess &arCloneData) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, BS_FILE, 336);
    BSShaderProperty::CopyMembers(pDest, arCloneData);
}

void BSEffectShaderProperty::LoadTextures(bool abCheckHD) {
    if (pMaterial)
        static_cast<BSEffectShaderMaterial *>(pMaterial)->LoadTextures(abCheckHD);
}

DoSetColor::DoSetColor(const NiColorA &aColor) : kColor(aColor) {}

DoSetColorAlpha::DoSetColorAlpha(float afColorAlpha) : fColorAlpha(afColorAlpha) {}
