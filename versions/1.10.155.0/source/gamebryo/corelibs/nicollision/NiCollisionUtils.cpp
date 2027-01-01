#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nicollisiondata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

namespace NiCollisionUtils {

bool BoundingVolumeFindIntersect(float fTime, NiAVObject *pkObj1, NiAVObject *pkObj2, float &fIntrTime, NiPoint3 &kIntrPoint,
    bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1) {
    NiCollisionObject *a = pkObj1->GetCollisionObject();
    NiCollisionObject *b = pkObj2->GetCollisionObject();
    if (!a || !b)
        return false;
    if (static_cast<NiCollisionData *>(a)->GetModelSpaceABV()) {
        if (static_cast<NiCollisionData *>(b)->GetModelSpaceABV()) {
            NiBoundingVolume *volumeA = static_cast<NiCollisionData *>(a)->GetWorldSpaceABV();
            NiBoundingVolume *volumeB = static_cast<NiCollisionData *>(b)->GetWorldSpaceABV();
            return NiBoundingVolume::FindIntersect(fTime, *volumeA, static_cast<NiCollisionData *>(a)->GetWorldVelocity(), *volumeB,
                static_cast<NiCollisionData *>(b)->GetWorldVelocity(), fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
        }
        NiBoundingVolume *volumeA2 = static_cast<NiCollisionData *>(a)->GetWorldSpaceABV();
        return NiBoundingVolume::FindIntersect(fTime, *volumeA2, static_cast<NiCollisionData *>(a)->GetWorldVelocity(),
            *NiBoundingVolume::ConvertToSphereBV_Fast(pkObj2->GetWorldBound()), static_cast<NiCollisionData *>(b)->GetWorldVelocity(),
            fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
    }
    if (static_cast<NiCollisionData *>(b)->GetModelSpaceABV()) {
        NiBoundingVolume *volumeB2 = static_cast<NiCollisionData *>(b)->GetWorldSpaceABV();
        return NiBoundingVolume::FindIntersect(fTime, *NiBoundingVolume::ConvertToSphereBV_Fast(pkObj1->GetWorldBound()),
            static_cast<NiCollisionData *>(a)->GetWorldVelocity(), *volumeB2, static_cast<NiCollisionData *>(b)->GetWorldVelocity(),
            fIntrTime, kIntrPoint, bCalcNormals, kNormal0, kNormal1);
    }
    return NiBound::FindIntersect(fTime, pkObj1->GetWorldBound(), static_cast<NiCollisionData *>(a)->GetWorldVelocity(),
        pkObj2->GetWorldBound(), static_cast<NiCollisionData *>(b)->GetWorldVelocity(), fIntrTime, kIntrPoint, bCalcNormals, kNormal0,
        kNormal1);
}

}  // namespace NiCollisionUtils
