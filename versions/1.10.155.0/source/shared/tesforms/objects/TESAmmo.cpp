#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobject.h"

extern BGSDefaultObject AmmoJunkJet_DO;
extern BGSDefaultObject AmmoSyringer_DO;
namespace GamePlayFormulas { float GetActorAmmoDesirability(unsigned short); }

SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);

AMMO_SAVE_DATA::AMMO_SAVE_DATA(const AMMO_DATA &arData) : uiProjectile(arData.pProjectile ? arData.pProjectile->GetFormID() : 0),
                               cFlags(arData.cFlags), fDamage(arData.fDamage), uiHealth(arData.uiHealth) {}

bool TESAmmo::GetReloadsWithAmmoRef(const TESAmmo *apAmmo) {
    return apAmmo && (apAmmo == AmmoJunkJet_DO.QForm() || apAmmo == AmmoSyringer_DO.QForm());
}

void TESAmmo::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESValueForm::SaveGame(apSaveGameBuffer);
}

void TESAmmo::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESValueForm::LoadGame(apLoadGameBuffer);
}

unsigned int TESAmmo::GetFilledSlotsImpl() const {
    return 40;
}

float TESAmmo::GetDesirability(TBO_InstanceData *apTBO_InstanceData, const TESForm *apForm) const {
    return GamePlayFormulas::GetActorAmmoDesirability(static_cast<unsigned short>(static_cast<__int64>(data.fDamage)));
}
