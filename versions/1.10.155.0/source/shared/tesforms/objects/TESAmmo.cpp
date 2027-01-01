#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobject.h"

SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);

AMMO_SAVE_DATA::AMMO_SAVE_DATA(const AMMO_DATA &arData) : uiProjectile(arData.pProjectile ? arData.pProjectile->GetFormID() : 0), cFlags(arData.cFlags), fDamage(arData.fDamage), uiHealth(arData.uiHealth) {}
