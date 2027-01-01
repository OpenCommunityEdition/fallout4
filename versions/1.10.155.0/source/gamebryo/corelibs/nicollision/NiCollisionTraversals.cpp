#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nicollision/nicollisiontraversals.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

namespace NiCollisionUtils { bool TriToBndVolTestIntersect(float fTime, NiAVObject * pkTBG, NiAVObject * pkOther, bool & bCollision); }

NiCollisionTraversals::IFindIntersections::~IFindIntersections() {
}

namespace NiCollisionTraversals {

void CreateCollisionData(NiAVObject *__formal, NiCollisionData::CollisionMode __formal_) {
}

int Test_TRIvsABV(float fDeltaTime, NiAVObject *pkObj1, NiAVObject *pkObj2, bool &bCollision) {
    return NiCollisionUtils::TriToBndVolTestIntersect(fDeltaTime, pkObj1, pkObj2, bCollision);
}

}  // namespace NiCollisionTraversals
