#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "game/ai/combat/hitdata.h"

void HitData::SetHitBody(bhkNPCollisionObject *apColObj) {
    ImpactData.spColObj = apColObj;
}
