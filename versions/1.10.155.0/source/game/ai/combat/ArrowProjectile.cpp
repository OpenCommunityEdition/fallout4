#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/arrowprojectile.h"
#include "game/ai/combat/missileprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/misc/bgscreatedobjectmanager.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/ai/actorcause.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/combatformulas.h"
#include "shared/magic/alchemyitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fArrowWeakGravity;
extern BGSSaveLoadGame *pSaveLoadGame;

ArrowProjectile::ArrowProjectile() : pPoison(0) {
    SetFormType(PARW_ID);
}

ArrowProjectile::~ArrowProjectile() {
    if (pPoison && pPoison->IsCreated() && (!pSaveLoadGame || !pSaveLoadGame->GetSaveGameLoading()))
        BGSCreatedObjectManager::QInstance().DecrementRef(pPoison);
}

bool ArrowProjectile::ShouldReorient() const {
    return true;
}

float ArrowProjectile::GetGravity() const {
    float fgravityRange = Projectile::GetGravity();
    float fgravity = fArrowWeakGravity.uValue.f;
    return fgravity - (fgravity - fgravityRange) * QPower();
}

float ArrowProjectile::GetPowerSpeedMult() const {
    return CombatFormulas::GetArrowPowerSpeedMult(Projectile::GetPowerSpeedMult());
}

float ArrowProjectile::GetWeaponSpeedMult() const {
    TESForm *w = QWeaponSource().QObject();
    if (QWeaponSource().IsValid())
        return CombatFormulas::GetArrowWeaponSpeedMult(QWeaponSource().QObject()->GetSpeed(static_cast<const TESObjectWEAP::InstanceData *>(QWeaponSource().QInstanceData())));
    return 1.0f;
}

bool ArrowProjectile::GetStopMainSoundAfterImpact() const {
    return true;
}

void ArrowProjectile::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    MissileProjectile::SaveGame(apSaveGameBuffer);
    AlchemyItem *ppoisonToSave = pPoison;
    if (ppoisonToSave) {
        if (ppoisonToSave->IsCreated())
            ppoisonToSave = 0;
    }
    apSaveGameBuffer->SaveFormID(ppoisonToSave, 0);
}

void ArrowProjectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MissileProjectile::LoadGame(apLoadGameBuffer);
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    AlchemyItem *resolved = dynamic_cast<AlchemyItem *>(GetFormByNumericID(iformID));
    pPoison = resolved;
    if (resolved && resolved->IsCreated())
        pPoison = 0;
}
