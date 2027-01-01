#include "shared/tesforms/world/bgsreferenceeffect.h"

BGSReferenceEffect::~BGSReferenceEffect() {}

void BGSReferenceEffect::InitializeData() {
    tData.pArtObject = 0;
    tData.pEffectShader = 0;
    tData.uiFlags = 0;
}

void BGSReferenceEffect::Data::Clear() {
    pArtObject = 0;
    pEffectShader = 0;
    uiFlags = 0;
}
