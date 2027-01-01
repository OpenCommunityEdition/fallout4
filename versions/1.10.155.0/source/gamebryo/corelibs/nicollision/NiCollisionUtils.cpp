#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace NiCollisionUtils {

bool FindBoundIntersect(NiAVObject *pkObj, const NiPoint3 &kOrigin, const NiPoint3 &kDir) {
    const NiBound &bound = pkObj->GetWorldBound();
    NiPoint3 kDiff = kOrigin - *reinterpret_cast<const NiPoint3A *>(&bound);
    float c = kDiff.SqrLength() - bound.GetRadius() * bound.GetRadius();
    if (c <= 0.0f)
        return true;
    float b = kDir.Dot(kDiff);
    if (b >= 0.0f)
        return false;
    return b * b >= kDir.SqrLength() * c;
}

}  // namespace NiCollisionUtils
