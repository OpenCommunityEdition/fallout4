#include <limits.h>
#include "bscore/bstglobalevent.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudammocountmodel.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectweap.h"

void HUDAmmoCountModel::UpdateHUDModel() {
    UpdateAmmoCount();
}

void HUDAmmoCountModel::UpdateAmmoCount() {
    const PlayerCharacter &rplayer = *pPlayer;

    unsigned int clipAmmo = 0;
    unsigned int totalAmmo = 0;
    BGSObjectInstanceT<TESObjectWEAP> currentWeapon = rplayer.GetCurrentWeapon();
    const TESAmmo *pammo = rplayer.GetCurrentAmmo();
    const TESAmmo *pbaseAmmo =
        currentWeapon ? currentWeapon->QAmmo(BGSObjectInstanceT<TESObjectWEAP>::GetObjectInstanceData(currentWeapon)) : nullptr;
    if (currentWeapon && !currentWeapon->IsMeleeWeapon() && pbaseAmmo &&
        (pbaseAmmo->GetIsPlayable() || TESAmmo::GetReloadsWithAmmoRef(pammo))) {
        if (pammo) {
            clipAmmo = rplayer.GetCurrentAmmoCount();
            if (TESAmmo::GetReloadsWithAmmoRef(pammo))
                totalAmmo = clipAmmo;
            else
                totalAmmo = rplayer.GetInventoryObjectCount(pammo);
        }

        const bool showMaxAmmoAlways = !currentWeapon->GetIsPlayable(currentWeapon.QInstanceData());
        PlayerAmmoCounts nextAmmoCount;
        nextAmmoCount.ClipAmmo = [=]() -> unsigned int {
            if (showMaxAmmoAlways)
                return UINT_MAX;
            return clipAmmo;
        }();
        nextAmmoCount.ReserveAmmo = [=]() -> unsigned int {
            if (showMaxAmmoAlways)
                return UINT_MAX;
            if (pammo && pammo->QHealth() > 0)
                return totalAmmo;
            return totalAmmo - clipAmmo;
        }();
        NextAmmoCount.SetValueIfDifferent(nextAmmoCount);
    } else {
        ConditionalClearValue(NextAmmoCount, CLEAR_VALUE_IF_HAS_VALUE);
    }

    HUDExplosiveAmmoCounterData data;
    const bool hasExplosive =
        pPlayer->GetCurrentAIProcess()->ForEachEquippedWeapon([&](const EquippedWeapon &arEquippedWeapon) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (arEquippedWeapon.QWeapon()->IsThrownWeapon()) {
                data.Type = arEquippedWeapon.QWeapon()->QWeaponType() == WEAPON_GRENADE ? ExplosiveAmmoType::GRENADE : ExplosiveAmmoType::MINE;
                pPlayer->ForEachEquippedItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                    if (arItem.QObject() == arEquippedWeapon.QWeapon().QObject()) {
                        arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                            data.Count += arStack.QCount();
                            return BSContainer::Continue;
                        });
                    }
                    return BSContainer::Continue;
                });
                eresult = BSContainer::Stop;
            }
            return eresult;
        }) == BSContainer::Stop;
    if ((!hasExplosive && ExplosiveCount > 0) || (hasExplosive && (data.Type != ExplosiveType || data.Count != ExplosiveCount))) {
        BSTGlobalEvent::Notify(data);
        ExplosiveCount = data.Count;
        ExplosiveType = data.Type;
    }
}
