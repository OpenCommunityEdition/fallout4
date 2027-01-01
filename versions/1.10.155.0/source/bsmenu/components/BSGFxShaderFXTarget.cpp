#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsshader/uishaderfxinfo.h"

void BSGFxShaderFXTarget::AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> &arColorFXInfosA,
                                              BSTArray<UIShaderFXInfo,
                                              BSTAlignedHeapArrayAllocator<16>::Allocator> &arBackgroundFXInfosA) const {
    GetColorQuads(arColorFXInfosA);
    GetBackgroundQuads(arBackgroundFXInfosA);
}

bool BSGFxShaderFXTarget::ShouldUseChildQuads() const {
    return ShaderFXObjectsA.QSize() != 0;
}

void BSGFxShaderFXTarget::SetUseAlphaForDropshadow(bool aUseAlpha) {
    if (aUseAlpha)
        ShaderFX.EnabledStates |= UIShaderColors::F_UseAlphaForDropshadow;
    else
        ShaderFX.EnabledStates &= ~UIShaderColors::F_UseAlphaForDropshadow;
}
