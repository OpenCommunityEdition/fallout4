#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyspecialdata.h"
#include "game/interface/pipboythrottlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const BSFixedString PipboySpecialData::SpecialNameKeySC("Name");
const BSFixedString PipboySpecialData::SpecialValueKeySC("Value");
const BSFixedString PipboySpecialData::SpecialModifierKeySC("Modifier");
const BSFixedString PipboySpecialData::SpecialDescriptionKeySC("Description");

PipboySpecialData::PipboySpecialData(PipboyThrottleManager &arThrottleManager, PipboyArray &arSpecialsArray) :
                                     PipboyDataGroup(arThrottleManager, arSpecialsArray), rSpecialsArray(arSpecialsArray) {}

void PipboySpecialData::DoClearData() {
    rSpecialsArray.Clear();
}

void PipboySpecialData::DoClearSink() {
    if (pPlayer)
        pPlayer->BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::UnregisterSink(this);
}
