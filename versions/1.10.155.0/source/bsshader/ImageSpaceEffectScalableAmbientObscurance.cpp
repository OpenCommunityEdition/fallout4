#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespaceeffectparam.h"
#include "bsshader/imagespaceeffectscalableambientobscurance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"

extern SettingT<INIPrefSettingCollection> bSAOEnable;

SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);

ImageSpaceEffectScalableAmbientObscurance::ImageSpaceEffectScalableAmbientObscurance() {
    bIsActive = false;
    EditorMode = false;
    m_CurrentFrame = 0;
}

bool ImageSpaceEffectScalableAmbientObscurance::IsActive() const {
    return bSAOEnable.Bool() && bIsActive;
}

void ImageSpaceEffectScalableAmbientObscurance::Render(BSTriShape *apGeometry, ImageSpaceEffectParam *apParam) {
    AutoMemContext tempMemContext(MC_RENDER_IMAGESPACE, false, __FILE__, __LINE__);
    ++m_CurrentFrame;
    if (m_CurrentFrame >= 2)
        m_CurrentFrame = 0;
    BorrowTextures(apParam);
    AcquireRenderTargets();
    for (unsigned int i = 0; i < pEffectList.GetSize(); ++i) {
        if ((i == 6 || i == 8) && !m_CurrentFrame)
            continue;
        if ((i == 5 || i == 7) && m_CurrentFrame == 1)
            continue;
        ApplyEffectTextures(i);
        UpdateParams(apParam);
        ImageSpaceEffectParam *pparam = pEffectParamList.GetAt(i);
        SetRenderStates(pparam);
        pEffectList.GetAt(i)->Render(apGeometry, pparam);
        RestoreRenderStates(pparam);
    }
    ReleaseRenderTargets();
    ReturnTextures();
}
