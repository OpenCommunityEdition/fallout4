#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectupsampledynamicresolution.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

extern MEM_CONTEXT etMemContextS;

ImageSpaceEffectUpsampleDynamicResolution::ImageSpaceEffectUpsampleDynamicResolution() {
    bUseDynamicResolution = false;
    bIsActive = true;
}

void ImageSpaceEffectUpsampleDynamicResolution::Render(BSTriShape *apGeometry, ImageSpaceEffectParam *apParam) {
    AutoMemContext memContext(MC_RENDER_IMAGESPACE, true, __FILE__, __LINE__);
    BorrowTextures(apParam);
    ApplyEffectTextures(0);
    UpdateParams(apParam);
    ImageSpaceEffectParam *pBase = *pEffectParamList.QBase();
    SetRenderStates(pBase);
    (*pEffectList.QBase())->Render(apGeometry, pBase);
    RestoreRenderStates(pBase);
    ReturnTextures();
}

bool ImageSpaceEffectUpsampleDynamicResolution::IsActive() const {
    return false;
}
