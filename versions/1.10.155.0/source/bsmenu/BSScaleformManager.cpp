#include <math.h>
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformmanager.local.h"
#include "bsmenu/bsscaleformtranslator.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_sysalloc.h"
#include "scaleform/src/kernel/heappt/heappt_sysallocmapper.h"
#ifdef BETAVERSION
#include "scaleform/src/gfx/gfx_drawtext.h"
#endif

namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern State gState; }
namespace { extern SettingT<INISettingCollection> fSafeZoneXWide16x10; }
namespace { extern SettingT<INISettingCollection> fSafeZoneXWide; }
namespace { extern SettingT<INISettingCollection> fSafeZoneX; }
namespace { extern SettingT<INISettingCollection> fSafeZoneYWide16x10; }
namespace { extern SettingT<INISettingCollection> fSafeZoneYWide; }
namespace { extern SettingT<INISettingCollection> fSafeZoneY; }

#ifdef BETAVERSION
namespace Scaleform { void *GetCurrentThreadId(); }
#endif

SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);

namespace {

SettingT<INISettingCollection> fSafeZoneX("fSafeZoneX:Interface", 15.0f);
SettingT<INISettingCollection> fSafeZoneY("fSafeZoneY:Interface", 15.0f);
SettingT<INISettingCollection> fSafeZoneXWide("fSafeZoneXWide:Interface", 64.0f);
SettingT<INISettingCollection> fSafeZoneYWide("fSafeZoneYWide:Interface", 36.0f);
SettingT<INISettingCollection> fSafeZoneXWide16x10("fSafeZoneXWide16x10:Interface", 64.0f);
SettingT<INISettingCollection> fSafeZoneYWide16x10("fSafeZoneYWide16x10:Interface", 36.0f);

unsigned __int64 BSScaleformSysMemMapper::GetPageSize() const {
    return 0x10000;
}

void BSScaleformAllocatorPaged::GetInfo(Scaleform::SysAllocPaged::Info *apInfo) const {
    pAllocator->GetInfo(apInfo);
}

void *BSScaleformAllocatorPaged::Alloc(unsigned __int64 auiSize, unsigned __int64 auiAlign) {
    return pAllocator->Alloc(auiSize, auiAlign);
}

bool BSScaleformAllocatorPaged::ReallocInPlace(void *apOldPtr, unsigned __int64 auiOldSize, unsigned __int64 auiNewSize,
                                               unsigned __int64 auiAlign) {
    return pAllocator->ReallocInPlace(apOldPtr, auiOldSize, auiNewSize, auiAlign);
}

bool BSScaleformAllocatorPaged::Free(void *apPtr, unsigned __int64 auiSize, unsigned __int64 auiAlign) {
    return pAllocator->Free(apPtr, auiSize, auiAlign);
}

unsigned __int64 BSScaleformAllocatorPaged::GetFootprint() const {
    return pAllocator->GetFootprint();
}

unsigned __int64 BSScaleformAllocatorPaged::GetUsedSpace() const {
    return pAllocator->GetUsedSpace();
}

void LoggingDisabler::LogMessageVarg(Scaleform::LogMessageId aLogMessageId, const char *apString, char *apString2) {}

}  // namespace

void BSScaleformManager::ChangeMovieToDynamicViewport(Scaleform::GFx::Movie &arMovie) {
    InitMovieViewport(arMovie, BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(),
        BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio());
}

void BSScaleformManager::SetTranslator(BSScaleformTranslator *apTranslator) {
    pLoader->SetState(Scaleform::GFx::State::State_Translator, apTranslator);
}

#ifdef BETAVERSION
void BSScaleformManager::SetTextManagerToThisThread() {
    if (spTextManager)
        spTextManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
}
#endif

float BSScaleformManager::GetScreenSafeX() const {
    if (static_cast<float>(BSGraphics::gState.uiBackBufferWidth) / static_cast<float>(BSGraphics::gState.uiBackBufferHeight) > 1.3333334f) {
        if (fabsf(1.6f - static_cast<float>(BSGraphics::gState.uiBackBufferWidth) / static_cast<float>(BSGraphics::gState.uiBackBufferHeight)) <= 0.0001f)
            return fSafeZoneXWide16x10.Float();
        return fSafeZoneXWide.Float();
    }
    return fSafeZoneX.Float();
}

float BSScaleformManager::GetScreenSafeY() const {
    if (static_cast<float>(BSGraphics::gState.uiBackBufferWidth) / static_cast<float>(BSGraphics::gState.uiBackBufferHeight) > 1.3333334f) {
        if (fabsf(1.6f - static_cast<float>(BSGraphics::gState.uiBackBufferWidth) / static_cast<float>(BSGraphics::gState.uiBackBufferHeight)) <= 0.0001f)
            return fSafeZoneYWide16x10.Float();
        return fSafeZoneYWide.Float();
    }
    return fSafeZoneY.Float();
}
