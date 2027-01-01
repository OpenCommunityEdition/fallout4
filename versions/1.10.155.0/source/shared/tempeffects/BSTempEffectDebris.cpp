#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectdebris.h"

const NiRTTI BSTempEffectDebris::ms_RTTI("BSTempEffectDebris", &BSTempEffect::ms_RTTI);

BSTempEffectDebris::BSTempEffectDebris() : BSTempEffect(0, 0.0f), pFilename(0), bUseDebrisCounter(false), bForceDelete(false),
                                       b1stPerson(false) {}

NiAVObject *BSTempEffectDebris::Get3D() const {
    return sp3D;
}
