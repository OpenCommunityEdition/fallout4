#include "bsmain/xinisetting.h"
#include "game/ai/camera/autovanitystate.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

namespace SendHUDMessage { void AutoVanityMode(bool); }

SettingT<INISettingCollection> fDefaultAutoVanityZoom_G("fDefaultAutoVanityZoom:Camera", 300.0f);
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
SettingT<INISettingCollection> fAutoVanityIncrement_G("fAutoVanityIncrement:Camera", 0.3f);

AutoVanityState::~AutoVanityState() {}

void AutoVanityState::End() {
    SendHUDMessage::AutoVanityMode(false);
}

void AutoVanityState::GetRotation(NiQuaternion &arRotation) const {
    arRotation.FromEulerAnglesXYZ(0.0f, 0.0f, fAutoVanityRot);
}

void AutoVanityState::GetTranslation(NiPoint3 &arTranslation) const {
    NiQuaternion kQuaternion;
    GetRotation(kQuaternion);
    NiMatrix3 kMatrix3;
    kQuaternion.ToRotation(kMatrix3);
    GetTranslation(arTranslation, kMatrix3);
}
