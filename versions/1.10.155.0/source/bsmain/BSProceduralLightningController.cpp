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

const char *BSProceduralLightningController::GetInterpolatorID(unsigned short ausIndex) {
    if (ausIndex < 9)
        return InterpolatorTypesA[ausIndex];
    return 0;
}
