#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectdebris.h"

BSTempEffectDebris::BSTempEffectDebris() : BSTempEffect(0, 0.0f), pFilename(0), bUseDebrisCounter(false), bForceDelete(false),
                                       b1stPerson(false) {}

NiAVObject *BSTempEffectDebris::Get3D() const {
    return sp3D;
}
