#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspickupputdownsounds.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobject.h"

extern BGSDefaultObject AmmoJunkJet_DO;
extern BGSDefaultObject AmmoSyringer_DO;
namespace GamePlayFormulas { float GetActorAmmoDesirability(unsigned short); }

SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);

AMMO_SAVE_DATA::AMMO_SAVE_DATA(const AMMO_DATA &arData) : uiProjectile(arData.pProjectile ? arData.pProjectile->GetFormID() : 0),
                               cFlags(arData.cFlags), fDamage(arData.fDamage), uiHealth(arData.uiHealth) {}

TESAmmo::~TESAmmo() {
}

void TESAmmo::ClearData() {
    ShellCasing.ClearDataComponent();
}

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

BGSKeyword *TESAmmo::GetDefaultKeyword() const {
    return static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_TYPEKEY_AMMO));
}

unsigned int TESAmmo::GetFilledSlotsImpl() const {
    return 40;
}

float TESAmmo::GetDesirability(TBO_InstanceData *apTBO_InstanceData, const TESForm *apForm) const {
    return GamePlayFormulas::GetActorAmmoDesirability(static_cast<unsigned short>(static_cast<__int64>(data.fDamage)));
}
