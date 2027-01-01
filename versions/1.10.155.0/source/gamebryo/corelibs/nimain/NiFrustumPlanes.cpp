#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"

void NiFrustumPlanes::Set(const NiCamera &kCam) {
    Set(kCam.GetViewFrustum(), kCam.GetWorldTransform());
}
