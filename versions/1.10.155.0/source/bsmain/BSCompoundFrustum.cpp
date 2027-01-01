#include "bsmain/bscompoundfrustum.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

void BSCompoundFrustum::SetCamera(const NiCamera *apCamera) {
    if (apCamera) {
        kViewFrustum.Set(apCamera->GetViewFrustum(), apCamera->GetWorldTransform());
        kViewPosition = apCamera->GetWorldTransform().m_Translate;
    }
    pCamera = apCamera;
    iFreePlane = 0;
    iFreeOp = 0;
    bSkipViewFrustum = false;
    bPrethreaded = false;
    iFirstOp = 0;
}

bool BSCompoundFrustum::Process(NiAVObject *apObject) {
    if (apObject->GetWorldBound().m_iRadiusAsInt != 0)
        return Process(apObject->GetWorldBound());
    return false;
}
