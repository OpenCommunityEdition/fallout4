#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bsprocedurallightningcontroller.h"
#include "bsmain/bsprocedurallightningcontroller.local.h"
#include "gamebryo/corelibs/nianimation/niinterpcontroller.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSProceduralLightningController.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

unsigned int BSProceduralLightningTasklet::IncRef() {
    return BSAtomicIncrement(uiRefCount);
}

void BSProceduralLightningTasklet::DecRef() {
    if (InterlockedDecrement(&uiRefCount) == 0) {
        delete this;
    }
}

void BSProceduralLightningTasklet::GetShape(NiPointer<BSDynamicTriShape> &aspShape) const {
    aspShape = spShape;
}

const BSProceduralGeometry::Lightning::Instance &BSProceduralLightningTasklet::QInstance() const {
    return LightningInstance;
}

bool BSProceduralLightningTasklet::QComplete() const {
    return bComplete;
}

void BSProceduralLightningController::Flush() {
    Jobber::QInstance().Flush();
}

const char *BSProceduralLightningController::GetCtlrID() {
    return "ProcLightningController";
}

unsigned short BSProceduralLightningController::GetInterpolatorCount() const {
    return 9;
}

NiInterpolator *BSProceduralLightningController::GetInterpolator(unsigned short usIndex) const {
    return InterpolatorA[usIndex];
}

void BSProceduralLightningController::SetInterpolator(NiInterpolator *apInterpolator, unsigned short usIndex) {
    InterpolatorA[usIndex] = apInterpolator;
}

NiInterpolator *BSProceduralLightningController::CreatePoseInterpolator(unsigned short ausValue) {
    return 0;
}

void BSProceduralLightningController::SynchronizePoseInterpolator(NiInterpolator *apInterpolator, unsigned short ausValue) {}

void BSProceduralLightningController::GuaranteeTimeRange(float afValue, float afValue2) {}

void BSProceduralLightningController::UpdateGenerationParams(float afScaledTime) {
    float finterpolatorVal = 0.0f;
    if (InterpolatorA[2] && InterpolatorA[2]->Update(afScaledTime, 0, finterpolatorVal))
        GenParams.usSubdivisions = static_cast<__int64>(finterpolatorVal);
    if (InterpolatorA[3] && InterpolatorA[3]->Update(afScaledTime, 0, finterpolatorVal))
        GenParams.usNumBranches = static_cast<__int64>(finterpolatorVal);
    if (InterpolatorA[4] && InterpolatorA[4]->Update(afScaledTime, 0, finterpolatorVal))
        GenParams.usNumBranchesVar = static_cast<__int64>(finterpolatorVal);
}

void BSProceduralLightningController::UpdateProcessParams(float afScaledTime) {
    float finterpolatorVal = 0.0f;
    if (InterpolatorA[5] && InterpolatorA[5]->Update(afScaledTime, 0, finterpolatorVal))
        ProcParams.fLength = finterpolatorVal;
    if (InterpolatorA[6] && InterpolatorA[6]->Update(afScaledTime, 0, finterpolatorVal))
        ProcParams.fLengthVar = finterpolatorVal;
    if (InterpolatorA[7] && InterpolatorA[7]->Update(afScaledTime, 0, finterpolatorVal))
        ProcParams.fWidth = finterpolatorVal;
    if (InterpolatorA[8] && InterpolatorA[8]->Update(afScaledTime, 0, finterpolatorVal))
        ProcParams.fArcOffset = finterpolatorVal;
}

bool BSProceduralLightningController::TargetIsRequiredType() const {
    return m_pkTarget && m_pkTarget->IsNode();
}

void BSProceduralLightningController::SetShaderProperty(const NiPointer<NiShadeProperty> &aspProperty) {
    spShaderProperty = aspProperty;
}

void BSProceduralLightningController::SendGeomEvent() {
    BSProceduralGeomEvent kProceduralGeomEvent;
    kProceduralGeomEvent.pChangedGeom = spShape;
    Notify(kProceduralGeomEvent);
}

NiObject *BSProceduralLightningController::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 498);
    BSProceduralLightningController *pProceduralLightningController = new BSProceduralLightningController;
    CopyMembers(pProceduralLightningController, kCloning);
    return pProceduralLightningController;
}

void BSProceduralLightningController::CopyMembers(BSProceduralLightningController *apDest, NiCloningProcess &arCloning) {
    NiTimeController::CopyMembers(apDest, arCloning);
    unsigned short usValue = 0;
    do {
        if (InterpolatorA[usValue])
            apDest->SetInterpolator(static_cast<NiInterpolator *>(InterpolatorA[usValue]->CreateSharedClone(arCloning)), usValue);
        ++usValue;
    } while (static_cast<unsigned short>(usValue) < 9);
    apDest->GenParams = GenParams;
    apDest->ProcParams = ProcParams;
}

NiObject *BSProceduralLightningController::CreateObject() {
    AutoMemContext memContext(MC_GB_ANIMATION, true, BS_FILE, 544);
    return new BSProceduralLightningController;
}

namespace CreateNS_BSProceduralLightningController {

NiObject *Create() {
    return BSProceduralLightningController::CreateObject();
}

}  // namespace CreateNS_BSProceduralLightningController

void BSProceduralLightningController::SaveBinary(NiStream &arStream) {
    NiTimeController::SaveBinary(arStream);
    for (unsigned int i = 0; i < 9; ++i)
        arStream.SaveLinkID(InterpolatorA[i]);
    GenParams.SaveBinary(arStream);
    ProcParams.SaveBinary(arStream);
    arStream.SaveLinkID(spShaderProperty);
}

void BSProceduralLightningController::LoadBinary(NiStream &arStream) {
    NiTimeController::LoadBinary(arStream);
    for (unsigned int i = 0; i < 9; ++i)
        arStream.ReadLinkID();
    GenParams.LoadBinary(arStream);
    ProcParams.LoadBinary(arStream);
    arStream.ReadLinkID();
}

void BSProceduralLightningController::LinkObject(NiStream &arStream) {
    NiTimeController::LinkObject(arStream);
    unsigned short usValue = 0;
    do {
        SetInterpolator(static_cast<NiInterpolator *>(arStream.GetObjectFromLinkID()), usValue);
        ++usValue;
    } while (static_cast<unsigned short>(usValue) < 9);
    NiObject *pObjectFromLinkID = arStream.GetObjectFromLinkID();
    spShaderProperty = static_cast<NiShadeProperty *>(pObjectFromLinkID);
}

void BSProceduralLightningController::PostLinkObject(NiStream &arStream) {
    NiObject::PostLinkObject(arStream);
}

bool BSProceduralLightningController::RegisterStreamables(NiStream &arStream) {
    bool breturn = NiTimeController::RegisterStreamables(arStream);
    if (breturn) {
        for (unsigned int i = 0; i < 9; ++i) {
            if (InterpolatorA[i])
                InterpolatorA[i]->RegisterStreamables(arStream);
        }
        if (spShaderProperty)
            spShaderProperty->RegisterStreamables(arStream);
    }
    return breturn;
}

const char *BSProceduralLightningController::GetInterpolatorID(unsigned short ausIndex) {
    if (ausIndex < 9)
        return InterpolatorTypesA[ausIndex];
    return 0;
}

unsigned short BSProceduralLightningController::GetInterpolatorIndex(const char *apID) const {
    unsigned short usindex = INVALID_INDEX;
    for (unsigned short i = 0; i < 9; ++i) {
        if (!BSstrcmp(InterpolatorTypesA[i], apID))
            usindex = i;
    }
    return usindex;
}
