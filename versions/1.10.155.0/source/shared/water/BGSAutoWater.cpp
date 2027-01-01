#include <float.h>
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/water/bgsautowater.h"
#include "shared/water/bgsautowater.local.h"

extern const float fVertSpanC;
extern const float CELL_WIDTH_FLOAT;

namespace {

const float fVertSpanC = CELL_WIDTH_FLOAT * 0.03125f;
const float fInclusiveSpanC = fVertSpanC * 1.5f;

SubBound::SubBound() : fXMin(FLT_MAX), fYMin(FLT_MAX), fXMax(1.1754944e-38f), fYMax(FLT_MAX) {}

bool SubBound::Contains(const NiPoint3 &arWaterPoint) const {
    return arWaterPoint.x <= fXMax && arWaterPoint.x >= fXMin && arWaterPoint.y <= fYMax && arWaterPoint.y >= fYMin;
}

}  // namespace

NiAVObject *BGSAutoWater::CloneWaterRipples() {
    if (spDefaultCellWaterRipplesObject)
        return static_cast<NiAVObject *>(spDefaultCellWaterRipplesObject->Clone());
    return 0;
}
