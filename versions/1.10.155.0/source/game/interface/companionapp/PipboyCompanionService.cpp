#include <intrin.h>
#include "bscompanion/bsbytebuffer.h"
#include "bscompanion/bscompanionservice.h"
#include "bscore/bstevent.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/companionapp/pipboycompanionservice.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/pipboydatamanager.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

namespace LocalMapPostRendered { void RegisterSink(BSTEventSink<LocalMapPostRendered::Event> *apSink); }
namespace LocalMapRendered { void RegisterSink(BSTEventSink<LocalMapRendered::Event> *apSink); }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace LocalMapRendered { void UnregisterSink(BSTEventSink<Event> *); }
namespace LocalMapPostRendered { void UnregisterSink(BSTEventSink<Event> *); }

const BSFixedStringCS PipboyCompanionService::CommandIdKeySC("id");
const BSFixedStringCS PipboyCompanionService::CommandTypeKeySC("type");
const BSFixedStringCS PipboyCompanionService::CommandArgumentsKeySC("args");
const BSFixedStringCS PipboyCompanionService::SettingsVersionKeySC("version");
const BSFixedStringCS PipboyCompanionService::SettingsLangKeySC("lang");

void PipboyCompanionService::Update() {
    PipboyDataManager::QInstance().Update();
    if (&QInstance())
        QInstance().ReceiveCompanionCommands();
}

PipboyCompanionService::PipboyCompanionService() : bFullSyncDone(false), UpdateSentThisFrame(0), pCachedMapData(0),
    pCachedMapMemorySize(0), SerializationBuffer(0x100000, 1.5f, BSFixedString("CompanionSerializationBuffer")) {
    LocalMapRendered::RegisterSink(this);
    LocalMapPostRendered::RegisterSink(this);
    spLocalMapTexture = NiTexture::CreateEmpty(BSFixedString("CompanionMap"), false, false);
    InitializeSettings();
}

PipboyCompanionService::~PipboyCompanionService() {
    LocalMapRendered::UnregisterSink(this);
    LocalMapPostRendered::UnregisterSink(this);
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
