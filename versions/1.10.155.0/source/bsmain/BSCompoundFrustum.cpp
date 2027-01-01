#include "bscore/bstarray.h"
#include "bsmain/bscompoundfrustum.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

const int PLANE_COUNT = 6;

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

void BSCompoundFrustum::StartGroupIntersection() {
    if (iFreeOp + 1 >= static_cast<int>(kFunctionOperators.QSize()))
        kFunctionOperators.SetSize(kFunctionOperators.QSize() + 10);
    kFunctionOperators[iFreeOp].op = 4;
    ++iFreeOp;
}

void BSCompoundFrustum::StartGroupUnion() {
    if (iFreeOp + 1 >= static_cast<int>(kFunctionOperators.QSize()))
        kFunctionOperators.SetSize(kFunctionOperators.QSize() + 10);
    bPrethreaded = false;
    kFunctionOperators[iFreeOp].op = 5;
    ++iFreeOp;
}

void BSCompoundFrustum::EndGroup() {
    if (iFreeOp + 1 >= static_cast<int>(kFunctionOperators.QSize()))
        kFunctionOperators.SetSize(kFunctionOperators.QSize() + 10);
    bPrethreaded = false;
    kFunctionOperators[iFreeOp].op = 6;
    ++iFreeOp;
}

int BSCompoundFrustum::QFuncOpCount() {
    int icount = 0;
    for (int i = 0; i < iFreeOp; ++i) {
        if (kFunctionOperators[i].op == BSCF_OP_PORTAL || kFunctionOperators[i].op == BSCF_OP_OCCLUSION) {
            ++icount;
            // Its plane is in the next one.
            ++i;
        }
    }
    return icount;
}

void BSCompoundFrustum::RemoveEmptyGroups() {
    int ioffset = 0;
    int ioldfreeop = iFreeOp;
    for (int i = 0; i < iFreeOp; ++i) {
        while (i < iFreeOp && iFreeOp > 0 &&
               (kFunctionOperators[i + ioffset].op == BSCF_OP_GROUPINTERSECTION || kFunctionOperators[i + ioffset].op == BSCF_OP_GROUPUNION) &&
               kFunctionOperators[i + 1 + ioffset].op == BSCF_OP_GROUPEND) {
            ioffset += 2;
            iFreeOp -= 2;
        }
        if (i + ioffset < ioldfreeop) {
            kFunctionOperators[i].op = kFunctionOperators[i + ioffset].op;
            if (kFunctionOperators[i].op == BSCF_OP_PORTAL || kFunctionOperators[i].op == BSCF_OP_OCCLUSION) {
                kFunctionOperators[i + 1].op = kFunctionOperators[i + ioffset + 1].op;
                ++i;
            }
        }
    }
}

bool BSCompoundFrustum::TestIntersection(const NiBound &arBound, NiFrustumPlanes &apPlanes) {
    bool bres;
    if (apPlanes.IsAnyPlaneActive()) {
        int I;
        for (I = 0; I < PLANE_COUNT; ++I) {
            if (apPlanes.IsPlaneActive(I) && arBound.WhichSide(apPlanes.GetPlane(I)) == NiPlane::NEGATIVE_SIDE)
                break;
        }
        bres = I == PLANE_COUNT;
    } else {
        bres = true;
    }
    return bres;
}

bool BSCompoundFrustum::Process(NiAVObject *apObject) {
    if (apObject->GetWorldBound().m_iRadiusAsInt != 0)
        return Process(apObject->GetWorldBound());
    return false;
}
