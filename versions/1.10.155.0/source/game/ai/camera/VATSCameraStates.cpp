#include "bsmain/bsspring.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/vatscamera.h"
#include "game/ai/camera/vatscamerastates.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);

namespace VATSCamera {

ModFuncLookAtRefr::Data::Data(const NiPointer<TESObjectREFR> &arspTarget, BSSpring::SpringState<NiPoint3> &arPositionSpring,
                              BSSpring::SpringState<float> &arMaxExtentSpring) : spTarget(arspTarget), rPositionSpring(arPositionSpring),
                              rMaxExtentSpring(arMaxExtentSpring), fTimeDelta(0.0f) {}

ModFuncLookAtRefr::Data::~Data() {}

void ModFuncSetPositionObject::Execute(StateOutput &arOutput, const NiPointer<NiAVObject> &arspInput) {
    if (arspInput)
        arOutput.Translation = arspInput->GetWorldTransform().m_Translate;
}

}  // namespace VATSCamera
