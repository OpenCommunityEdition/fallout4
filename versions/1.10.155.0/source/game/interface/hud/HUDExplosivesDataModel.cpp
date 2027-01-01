#include <float.h>
#include <math.h>
#include "bscore/bscoremath.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/combat/grenadeprojectile.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudexplosivesdatamodel.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/menus/hudtypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSDefaultObject ExplodableCar_DO;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange;
extern SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage;
extern SettingT<GameSettingCollection> fExplosiveIndicatorMinTime;
extern SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer;

SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);

HUDExplosivesDataModel::HUDExplosivesDataModel() : ValidHUDModes(nsHUDModes::QExplosiveIndicatorsModesA()) {
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
}

HUDExplosivesDataModel::~HUDExplosivesDataModel() {
    BSTGlobalEvent::UnregisterSink<HUDModeEvent>(this);
}

BSEventNotifyControl HUDExplosivesDataModel::ProcessEvent(const HUDModeEvent &arHUDModeEvent,
                                                          BSTEventSource<HUDModeEvent> *apTEventSource) {
    ValidHUDModes.OnHUDModesChanged(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}

void HUDExplosivesDataModel::UpdateHUDModel() {
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

    if (ValidHUDModes.QCanBeVisible()) {
        HUDExplosiveIndicatorDataArray data;
        const float playerTheta = pPlayer->GetAngleOnReference().z;
        const NiPoint3A playerLocation = pPlayer->GetLocationOnReference();
        const float explosiveIndicatorRadiusBuffer = fExplosiveIndicatorRadiusBuffer.Float();
        const float explosiveIndicatorMinDamage = fExplosiveIndicatorMinDamage.Float();

        Projectile::Manager::QInstance().ForEachProjectile([&](const ProjectilePtr &aspProjectile) -> BSContainer::ForEachResult {
            if (aspProjectile && aspProjectile->IsGrenadeProjectile() && !aspProjectile->IsFlagSet(0x200) &&
                !aspProjectile->IsFlagSet(0x2000000)) {
                const GrenadeProjectile *pgrenade = static_cast<const GrenadeProjectile *>(aspProjectile.getPtr());
                const float timer = !pgrenade->GetProjectileBase()->GetExplosion() ? 0.0f : pgrenade->GetExplosionTimer();
                if (timer > 0.0f && timer < FLT_MAX) {
                    const NiPoint3A delta = pgrenade->GetLocationOnReference() - playerLocation;
                    const float distSquared = delta.NiPoint3::SqrLength();
                    const float range = pgrenade->GetProjectileBase()->GetExplosion()->GetOuterRadius() + explosiveIndicatorRadiusBuffer;
                    const float rangeSquared = range * range;
                    if (distSquared <= rangeSquared) {
                        const float theta = distSquared != 0.0f ? -atan2f(delta.y, delta.x) - playerTheta : 0.0f;
                        data.ActiveExplosivesA.Add(pgrenade->IsMine() ? ExplosiveIndicatorType::MINE : ExplosiveIndicatorType::GRENADE,
                                                   distSquared, theta);
                    }
                }
            }
            return BSContainer::Continue;
        }, true, false, false);

        LoadedReferenceMap *pdestructibleObjectsMap = pLoadedReferenceCollection->GetDestructibleObjectsMap();
        const float evalRangeSquared = fExplosiveIndicatorEvalRange.Float() * fExplosiveIndicatorEvalRange.Float();
        pdestructibleObjectsMap->ForEachRef([&](TESObjectREFR &arObject) -> BSContainer::ForEachResult {
            TESBoundObject *pobj = arObject.GetObjectReference();
            BGSKeywordForm *pkeywordForm = pobj ? BGSKeywordForm::GetFormAsKeywordForm(pobj) : nullptr;
            if (pkeywordForm && pkeywordForm->HasKeyword(static_cast<BGSKeyword *>(ExplodableCar_DO.QForm()), nullptr)) {
                const NiPoint3A delta = arObject.GetLocationOnReference() - playerLocation;
                const float distSquared = delta.SqrLength();
                if (distSquared < evalRangeSquared) {
                    BGSDestructibleObjectForm *pdof = BGSDestructibleObjectForm::GetDestructionForm(arObject.GetObjectReference());
                    const float healthPerc = arObject.QExtra().GetObjectHealth() / pdof->GetMaxHealth(&arObject) * 100.0f;
                    bool objectIsBeingDestroyed = false;
                    const float time = pdof->CalculateDangerousExplosionTerminalTime(
                        static_cast<int>(healthPerc), BSMAX(0.0f, sqrt(distSquared) - explosiveIndicatorRadiusBuffer),
                        explosiveIndicatorMinDamage, nullptr, &objectIsBeingDestroyed);
                    if (objectIsBeingDestroyed && time >= 0.0f && time < fExplosiveIndicatorMinTime.Float()) {
                        const float theta = distSquared != 0.0f ? -atan2f(delta.y, delta.x) - playerTheta : 0.0f;
                        data.ActiveExplosivesA.Add(ExplosiveIndicatorType::DESTRUCTIBLEOBJECT, distSquared, theta);
                    }
                }
            }
            return BSContainer::Continue;
        });

        QuickSort(data.ActiveExplosivesA, [](const HUDExplosiveIndicatorData &arFirst, const HUDExplosiveIndicatorData &arSecond) -> int {
            if (arFirst.DistanceSquared < arSecond.DistanceSquared)
                return -1;
            return arFirst.DistanceSquared == arSecond.DistanceSquared ? 0 : 1;
        });

        CurrentExplosiveIndicators.SetValueIfDifferent(data);
    } else {
        CurrentExplosiveIndicators.ClearValueIfHasValue();
    }
}
