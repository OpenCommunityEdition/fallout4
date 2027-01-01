#include "bsmain/bsocclusionbox.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"

bool BSOcclusionBox::WithinFrustumFullTest(const NiCamera &aCamera, const NiFrustumPlanes &aPlanes) {
    return WithinFrustum(aCamera, aPlanes);
}
