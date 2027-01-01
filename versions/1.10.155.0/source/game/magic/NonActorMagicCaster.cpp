#include "bscore/bsspinlock.h"
#include "bsmain/bsutilities.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/magic/magiccaster.h"
#include "game/magic/nonactormagiccaster.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace FixedStrings { extern BSFixedString strProjectileNode; }

namespace {

bool SpellRequiresUpdate(const MagicItem &arSpell) {
    return arSpell.GetDelivery() == MagicSystem::AIMED && arSpell.GetCastingType() == MagicSystem::CONCENTRATION;
}

BSSpinLock ListDataLock;

}  // namespace

NonActorMagicCaster::Manager::Manager() {
}

NonActorMagicCaster::~NonActorMagicCaster() {
    NonActorMagicCaster::Manager::QInstance().Remove(pCasterObject);
}

TESObjectREFR *NonActorMagicCaster::GetCasterStatsObject() const {
    return pCasterObject;
}

void NonActorMagicCaster::FinishCastImpl() {
    NonActorMagicCaster::Manager::QInstance().Remove(GetCasterStatsObject());
}

void NonActorMagicCaster::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MagicCaster::LoadGame(apLoadGameBuffer);
    unsigned int uiValue = 0;
    apLoadGameBuffer->LoadFormID(uiValue);
    pCasterObject = dynamic_cast<TESObjectREFR *>(TESForm::GetFormByNumericID(uiValue));
    apLoadGameBuffer->LoadFormID(hBlameActor);
    MagicItem *pCurrentSpell2 = QCurrentSpell();
    if (pCurrentSpell2 && pCurrentSpell2->GetDelivery() == MagicSystem::AIMED &&
        pCurrentSpell2->GetCastingType() == MagicSystem::CONCENTRATION && GetCasterStatsObject())
        NonActorMagicCaster::Manager::QInstance().Add(GetCasterStatsObject());
}

NiNode *NonActorMagicCaster::GetMagicNode() {
    if (pCasterObject && pCasterObject->Get3D()) {
        NiAVObject *pObjectByName = BSUtilities::GetObjectByName(pCasterObject->Get3D(), FixedStrings::strProjectileNode, true, true);
        if (pObjectByName)
            return pObjectByName->IsNode();
        return 0;
    }
    return 0;
}

TESObjectREFR *NonActorMagicCaster::GetCasterObjectReference(Actor **apActor) const {
    return GetCasterStatsObject();
}
