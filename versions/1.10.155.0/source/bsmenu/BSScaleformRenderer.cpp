#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "bsmenu/ui.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/src/render/render_buffergeneric.h"

extern SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed;

SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);

Scaleform::Render::TextureManager *BSScaleformRenderer::GetTextureManager() const {
    return spRenderConfig->GetTextureManager();
}

SFRenderBufferManager::SFRenderBufferManager() :
                                             Scaleform::Render::RBGenericImpl::RenderBufferManager(Scaleform::Render::RBGenericImpl::DSSM_None, 0, 0) {}

SFRenderBufferManager::~SFRenderBufferManager() {}

bool SFRenderBufferManager::UseLargeCacheReusePolicy() const {
    return bScaleformLargeCacheModeAllowed.Bool() && &UI::QInstance() && UI::QInstance().QUseLargeCacheRenderMode();
}
