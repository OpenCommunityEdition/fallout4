#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

NiFrustumPlanes BSOcclusionShape::kAdjustedViewPlanes;

NiObject *BSOcclusionShape::CreateClone(NiCloningProcess &arCloningProcess) {
    return 0;
}

void BSOcclusionShape::SetAdjustedViewPlanes(const NiFrustumPlanes &aViewPlanes, const NiPoint3 &aViewPos) {
    aViewPlanes.CopyToViewOffset(kAdjustedViewPlanes, aViewPos);
}
