#include <math.h>
#include "bshavokmigration/bhknicollisionobject.h"
#include "bshavokmigration/bhknicollisionobject.local.h"
#include "bshavokmigration/bhkworldobject.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

bool bhkNiCollisionObject::RegisterStreamables(NiStream &arStream) {
    bhkWorldObject *pWorldObject = spWorldObject;
    if (pWorldObject)
        pWorldObject->RegisterStreamables(arStream);
    return NiCollisionObject::RegisterStreamables(arStream);
}

namespace {

bool CloseTo(float arM1, float arM2, float afEpsilon) {
    return afEpsilon >= fabsf(arM1 - arM2);
}

ResetSimFunctor::ResetSimFunctor(bool abContinue) {
    bContinue = abContinue;
}

}  // namespace

void bhkNiCollisionObject::EnableCollision(NiAVObject *apObject, bool abEnable) {
    if (apObject->GetCollisionObject()) {
        bhkNiCollisionObject *pBhkNiCollisionObject = apObject->GetCollisionObject()->IsBhkNiCollisionObject();
        bool bResult = pBhkNiCollisionObject && pBhkNiCollisionObject->spWorldObject;
        if (bResult)
            pBhkNiCollisionObject->spWorldObject->EnableCollision(abEnable);
    }
}
