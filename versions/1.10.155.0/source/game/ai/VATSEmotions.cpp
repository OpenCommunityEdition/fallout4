#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "game/ai/vatsemotions.local.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace { extern VATSFaceEmotionManager mgr; }
namespace VATSEvents { void RegisterForCommandEvent(BSTEventSink<VATSCommand> &); }
namespace VATSEvents { void RegisterForModeChange(BSTEventSink<ModeChange> &); }
namespace VATSEvents { void UnregisterForCommandEvent(BSTEventSink<VATSCommand> &); }
namespace VATSEvents { void UnregisterForModeChange(BSTEventSink<ModeChange> &); }
extern NiPointer<PlayerCharacter> pPlayer;

namespace {

const BSFixedString sSighting("CombatSighting");
const BSFixedString sShooting("CombatShooting");

BSEventNotifyControl VATSFaceEmotionManager::ProcessEvent(const VATSEvents::ModeChange &arModeChange,
                                                          BSTEventSource<VATSEvents::ModeChange> *apTEventSource) {
    if (arModeChange.eNewMode == VATS::VATS_MODE_NONE) {
        Actor *pActor = VATS::QInstance().QAttacker();
        if (pActor) {
            pActor->IncRefCount();
            pActor->SetFaceToArchetypeExpression();
        }
        if (pActor != pPlayer)
            pPlayer->SetFaceToArchetypeExpression();
        if (pActor)
            pActor->DecRefCount();
    }
    return Continue;
}

}  // namespace

namespace FaceEmotionalIdles {

void InitVATSFaceIdles() {
    VATSEvents::RegisterForCommandEvent(mgr);
    VATSEvents::RegisterForModeChange(mgr);
}

void KillVATSFaceIdles() {
    VATSEvents::UnregisterForCommandEvent(mgr);
    VATSEvents::UnregisterForModeChange(mgr);
}

}  // namespace FaceEmotionalIdles
