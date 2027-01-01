#include <windows.h>
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsocclusionbox.h"
#include "bsmain/bsocclusionplane.h"
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

extern __declspec(thread) MEM_CONTEXT etMemContextS;
const int PLANE_COUNT = 6;

void BSCompoundFrustum::Reset() {
    iFreePlane = 0;
    iFreeOp = 0;
    kViewPosition = NiPoint3::ZERO;
    kPlanes.Clear();
    kFunctionOperators.Clear();
    bSkipViewFrustum = false;
    bPrethreaded = false;
    iFirstOp = 0;
    pCamera = 0;
}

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

void BSCompoundFrustum::AddOcclusionShapeIfVisible(BSOcclusionShape *apShape, BSCompoundFrustum *apCompoundFrustum) {
    if (apShape->GetIsPlane()) {
        bool bvis = apShape->QCullResult() == BSMultiBoundShape::BS_CULL_VISIBLE && (!apCompoundFrustum
            || apCompoundFrustum->ProcessPlane(static_cast<BSOcclusionPlane *>(apShape)));
        if (bvis)
            AddOcclusionPlane(static_cast<BSOcclusionPlane *>(apShape));
        return;
    }
    bool accepted = false;
    static_cast<BSOcclusionBox *>(apShape)->UpdateVertices();
    if (!apCompoundFrustum || apCompoundFrustum->ProcessMultiBound(static_cast<BSOcclusionBox *>(apShape)->QMBShape()))
        accepted = AddOcclusionBox(static_cast<BSOcclusionBox *>(apShape));
    apShape->SetCullResult(static_cast<BSMultiBoundShape::BSMBCullResult>(accepted ? 1 : 2));
}

void BSCompoundFrustum::AddOcclusionShapeIfBaseVisible(BSOcclusionShape *apShape, const NiFrustumPlanes &aViewPlanes,
    bool &abAddIntersection) {
    if (apShape->GetIsPlane()) {
        if (apShape->QCullResult() == BSMultiBoundShape::BS_CULL_VISIBLE || (!apShape->QCullResult()
            && static_cast<BSOcclusionPlane *>(apShape)->WithinFrustumDistFirst(aViewPlanes, pCamera->GetWorldLocation()))) {
            if (abAddIntersection) {
                StartGroupIntersection();
                abAddIntersection = false;
            }
            AddOcclusionPlane(static_cast<BSOcclusionPlane *>(apShape));
        }
    } else {
        bool bvis = false;
        if (apShape->QCullResult() == BSMultiBoundShape::BS_CULL_VISIBLE || (!apShape->QCullResult()
            && static_cast<BSOcclusionBox *>(apShape)->WithinFrustum(*pCamera, aViewPlanes))) {
            if (abAddIntersection)
                StartGroupIntersection();
            int itempop = iFreeOp;
            bvis = AddOcclusionBox(static_cast<BSOcclusionBox *>(apShape));
            if (abAddIntersection) {
                if (itempop == iFreeOp)
                    --iFreeOp;
                else
                    abAddIntersection = false;
            }
        }
        apShape->SetCullResult(static_cast<BSMultiBoundShape::BSMBCullResult>(bvis ? 1 : 2));
    }
}

bool BSCompoundFrustum::AddOcclusionBox(BSOcclusionBox *apBox) {
    AutoMemContext memContext(MC_RENDER_SYSTEM, true, __FILE__, __LINE__);
    if (iFreePlane + 2 >= static_cast<int>(kPlanes.QSize()))
        kPlanes.SetSize(kPlanes.QSize() + 4);
    bool bFrustumPlanes = apBox->GetFrustumPlanes(*pCamera, kPlanes[iFreePlane], kPlanes[iFreePlane + 1]);
    if (bFrustumPlanes) {
        if (iFreeOp + 6 >= static_cast<int>(kFunctionOperators.QSize()))
            kFunctionOperators.SetSize(kFunctionOperators.QSize() + 10);
        kFunctionOperators[iFreeOp].op = 5;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].op = 8;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].op = iFreePlane;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].op = 8;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].op = iFreePlane + 1;
        ++iFreeOp;
        kFunctionOperators[iFreeOp].op = 6;
        ++iFreeOp;
        iFreePlane += 2;
    }
    return bFrustumPlanes;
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

bool BSCompoundFrustum::ProcessOcclusionShape(BSOcclusionShape *apShape) {
    if (apShape->GetIsPlane())
        return ProcessPlane(static_cast<BSOcclusionPlane *>(apShape));
    static_cast<BSOcclusionBox *>(apShape)->UpdateVertices();
    return ProcessMultiBound(static_cast<BSOcclusionBox *>(apShape)->QMBShape());
}

bool BSCompoundFrustum::ProcessPlane(BSOcclusionPlane *apPlane) {
    NiFrustumPlanes *pplanes = 0;
    bool bvis = true;
    if (iFreeOp > 0) {
        int iop = iFirstOp;
        while (kFunctionOperators[iop].op != 2 && kFunctionOperators[iop].op != 3) {
            bool bpass = false;
            switch (kFunctionOperators[iop].op) {
            case 7:
                pplanes = &kPlanes[kFunctionOperators[iop + 1].op];
                bpass = apPlane->WithinFrustum(*pplanes, false, NiPoint3::ZERO);
                break;
            case 8:
                pplanes = &kPlanes[kFunctionOperators[iop + 1].op];
                bpass = !apPlane->CompletelyWithinFrustum(*pplanes);
                break;
            }
            iop = bpass ? kFunctionOperators[iop].jp : kFunctionOperators[iop].jf;
        }
        bvis = kFunctionOperators[iop].op == 2;
    }
    return bvis;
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

void BSCompoundFrustum::VerifyGroups() {
    int igroupstack;
    int i;
    unsigned int index;
    i = 0;
    index = 0;
    if (iFreeOp > 0) {
        do {
            igroupstack = kFunctionOperators[index].op;
            if (static_cast<unsigned int>(igroupstack - 4) > 1) {
                if (igroupstack == 6) {
                    --i;
                } else if (static_cast<unsigned int>(igroupstack - 7) <= 1)
                    ++index;
            } else {
                ++i;
            }
            if (i < 0)
                DebugBreak();
            ++index;
        } while (static_cast<int>(index) < iFreeOp);
        if (i)
            DebugBreak();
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

BSCompoundFrustum BSCompoundFrustum::CompoundFrustumCache[32];
