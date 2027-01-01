#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsshader/uishaderfxinfo.h"
#include "gamebryo/corelibs/nimain/nirect.h"

void BSGFxShaderFXTarget::AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> &arColorFXInfosA,
                                              BSTArray<UIShaderFXInfo,
                                              BSTAlignedHeapArrayAllocator<16>::Allocator> &arBackgroundFXInfosA) const {
    GetColorQuads(arColorFXInfosA);
    GetBackgroundQuads(arBackgroundFXInfosA);
}

bool BSGFxShaderFXTarget::ShouldUseChildQuads() const {
    return ShaderFXObjectsA.QSize() != 0;
}

namespace ShaderFXUtils {

NiRect<float> TransformQuad(const NiRect<float> &arQuad, float afLeft, float afTop, float afScaleX, float afScaleY) {
    return NiRect<float>((afLeft + arQuad.m_left) * afScaleX, (afLeft + arQuad.m_right) * afScaleX, (afTop + arQuad.m_top) * afScaleY,
        (afTop + arQuad.m_bottom) * afScaleY);
}

}  // namespace ShaderFXUtils

void BSGFxShaderFXTarget::SetUseAlphaForDropshadow(bool aUseAlpha) {
    if (aUseAlpha)
        ShaderFX.EnabledStates |= UIShaderColors::F_UseAlphaForDropshadow;
    else
        ShaderFX.EnabledStates &= ~UIShaderColors::F_UseAlphaForDropshadow;
}
