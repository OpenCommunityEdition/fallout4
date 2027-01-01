#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bseffectshaderproperty.local.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niobject.h"

namespace CreateNS_BSEffectShaderProperty {

NiObject *Create() {
    return BSEffectShaderProperty::CreateObject();
}

}  // namespace CreateNS_BSEffectShaderProperty

BSEffectShaderProperty::~BSEffectShaderProperty() {}

DoSetColor::DoSetColor(const NiColorA &aColor) : kColor(aColor) {}

DoSetColorAlpha::DoSetColorAlpha(float afColorAlpha) : fColorAlpha(afColorAlpha) {}
