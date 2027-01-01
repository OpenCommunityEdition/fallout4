#include <math.h>
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/setting.h"
#include "shared/ai/actorcause.h"
#include "shared/havok/focollisionlistener.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fPhysicsDamageSpeedMin;

FOCollisionListener::ObjectDamageImpactData::ObjectDamageImpactData() : fDamage(0.0f) {}

FOCollisionListener::ObjectDamageImpactData::~ObjectDamageImpactData() {}

void FOCollisionListener::StoreObjectDamage(float afProjectedVelocity, bhkNPCollisionObject *apBodyA, bhkNPCollisionObject *apBodyB,
                                            TESObjectREFR *apRefA, TESObjectREFR *apRefB) {
    if (fabsf(afProjectedVelocity) >= fPhysicsDamageSpeedMin.Float()) {
        StoreObjectDamageHelper(fabsf(afProjectedVelocity), apBodyA, apBodyB, apRefA, apRefB);
        StoreObjectDamageHelper(fabsf(afProjectedVelocity), apBodyB, apBodyA, apRefB, apRefA);
    }
}
