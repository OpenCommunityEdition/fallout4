#include <intrin.h>
#include <string.h>
#include "bsmain/bsspring.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/vatscamerastates.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);

void VATSCamera::ModFuncStateCopy::Execute(StateOutput &arOutput, const StateOutput &arInput) {
    arOutput = arInput;
}

namespace VATSCamera {

ModFuncLookAtRefr::Data::Data(const NiPointer<TESObjectREFR> &arspTarget, BSSpring::SpringState<NiPoint3> &arPositionSpring,
                              BSSpring::SpringState<float> &arMaxExtentSpring) : spTarget(arspTarget), rPositionSpring(arPositionSpring),
                              rMaxExtentSpring(arMaxExtentSpring), fTimeDelta(0.0f) {}

ModFuncLookAtRefr::Data::~Data() {}

}  // namespace VATSCamera

void VATSCamera::ModFuncLookAtEuler::Execute(VATSCamera::StateOutput &arOutput, const NiPoint3 &arInput) {
    arOutput.Rotation.FromEulerAnglesZXY(arInput.z, arInput.x, arInput.y);
    if (pPlayer->IsOnMovingObject(false)) {
        PlayerCamera::QInstance().Get1stPersonCameraPosition(arOutput.Translation);
        PlayerCharacter *actor = pPlayer;
        arOutput.Translation += actor->GetLocationOnReference();
    }
}

void VATSCamera::ModFuncInputLookAt::Execute(VATSCamera::StateOutput &arOutput, const NiPoint2 &arInput) {
    NiPoint3 currentEuler;
    arOutput.Rotation.ToEulerAnglesZYX(currentEuler.z, currentEuler.y, currentEuler.x);
    currentEuler.x -= arInput.y;
    currentEuler.z += arInput.x;
    arOutput.Rotation.FromEulerAnglesZXY(currentEuler.z, currentEuler.x, currentEuler.y);
}

namespace VATSCamera {

void ModFuncSetPositionObject::Execute(StateOutput &arOutput, const NiPointer<NiAVObject> &arspInput) {
    if (arspInput)
        arOutput.Translation = arspInput->GetWorldTransform().m_Translate;
}

}  // namespace VATSCamera

void VATSCamera::ModFuncFOVSpring::Execute(VATSCamera::StateOutput &arOutput, VATSCamera::ModFuncSpringData<float> &arInput) {
    arInput.SpringState.Simulate(arInput.fTimeDelta, arOutput.fFOV);
    memcpy(&arOutput.fFOV, &arInput, 4);
}

void VATSCamera::BaseState::PreUpdate(const VATSCamera::StateOutput &, float) {
}

void VATSCamera::BaseState::PostUpdate() {
}

void VATSCamera::BaseState::Deactivate() {
}

void VATSCamera::StationaryCameraState::Activate(const StateOutput &arStateData) {
    StateData = arStateData;
}

VATSCamera::LookAtCameraState::Data::~Data() {
}

void VATSCamera::ActorLookCameraState::PreUpdate(const VATSCamera::StateOutput &, float) {
    ActorEuler.z = spActor->GetHeading();
    ActorEuler.x = spActor->GetLooking();
}
