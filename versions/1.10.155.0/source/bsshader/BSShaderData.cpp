#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bsshaderdata.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;

void BSShaderData::Convert(NiAVObject *apTarget, unsigned int auiProperties) {
    AutoMemContext memContext(MC_RENDER_PROPERTY, true, __FILE__, __LINE__);
    if ((static_cast<unsigned char>(auiProperties) & 1) != 0)
        AddShaderProperty(apTarget, false);
    if ((static_cast<unsigned char>(auiProperties) & 4) != 0)
        AddAlphaProperty(apTarget);
}

void BSShaderData::SetupWaterShaderFlags(BSWaterShaderProperty *apShaderProp) {
    if (bReflectionsEnabled)
        apShaderProp->uiWaterFlags |= 0x40;
    else
        apShaderProp->uiWaterFlags &= ~0x40;
    if (bRefractionsEnabled)
        apShaderProp->uiWaterFlags |= 0x80;
    else
        apShaderProp->uiWaterFlags &= ~0x80;
    if (bDepthEnabled)
        apShaderProp->uiWaterFlags |= 4;
    else
        apShaderProp->uiWaterFlags &= ~0x4;
    if (bVertexUVEnabled)
        apShaderProp->uiWaterFlags |= 0x100;
    else
        apShaderProp->uiWaterFlags &= ~0x100;
    if (bVertexAlphaDepthEnabled)
        apShaderProp->uiWaterFlags |= 0x200;
    else
        apShaderProp->uiWaterFlags &= ~0x200;
}

void BSShaderData::SetupDataSkyShader(BSSkyShaderProperty *pSkyShaderProp) {
    pSkyShaderProp->SetSkyObjectType(iSkyTYpe);
}

namespace {

void ComponentConvert(float afValue, char *apDest) {
    *apDest = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(afValue * 255.0f)) >> 4) & 0xF];
    apDest[1] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(afValue * 255.0f)) & 0xF];
}

const char *ToHTMLColor(const NiColor &arColor, char *apDest) {
    *apDest = 35;
    apDest[7] = 0;
    float fR = arColor.r;
    apDest[1] = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(fR * 255.0f)) >> 4) & 0xF];
    apDest[2] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(fR * 255.0f)) & 0xF];
    float fG = arColor.g;
    apDest[3] = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(fG * 255.0f)) >> 4) & 0xF];
    apDest[4] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(fG * 255.0f)) & 0xF];
    float fB = arColor.b;
    apDest[5] = "0123456789abcdef"[(static_cast<unsigned int>(static_cast<__int64>(fB * 255.0f)) >> 4) & 0xF];
    apDest[6] = "0123456789abcdef"[static_cast<unsigned int>(static_cast<__int64>(fB * 255.0f)) & 0xF];
    return apDest;
}

}  // namespace
