#include "bscore/bstevent.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/pipboydatamanager.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }

void PipboyCompanionService::Update() {
    PipboyDataManager::QInstance().Update();
    if (&QInstance())
        QInstance().ReceiveCompanionCommands();
}

void PipboyCompanionService::OnClientStarted() {
    bFullSyncDone = false;
}

BSEventNotifyControl PipboyCompanionService::ProcessEvent(const LocalMapRendered::Event &arEvent,
                                                          BSTEventSource<LocalMapRendered::Event> *apTEventSource) {
    if (spLocalMapTexture->QRendererTexture())
        IRendererResourceManager::pInstance->DecRefTexture(spLocalMapTexture->QRendererTexture());
    spLocalMapTexture->SetRendererTexture(BSGraphics::gRenderTargetManager.SaveRenderTargetToTexture(20, false, false,
        BSGraphics::USAGE_STAGING));
    return Continue;
}
