#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/teseffectshader.h"

SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate("fEffectShaderFillEdgeMinFadeRate", 0.05f);

EffectShaderData *TESEffectShader::GetData() {
    return &Data;
}

EffectShaderData::EffectShaderData() {}

void EffectShaderData::Initialize() {}
