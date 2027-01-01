#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/setting.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/havok/teshavokutilities.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fPhysicsDamage1Damage;
extern SettingT<GameSettingCollection> fPhysicsDamage1Mass;
extern SettingT<GameSettingCollection> fPhysicsDamage2Damage;
extern SettingT<GameSettingCollection> fPhysicsDamage2Mass;
extern SettingT<GameSettingCollection> fPhysicsDamage3Damage;
extern SettingT<GameSettingCollection> fPhysicsDamage3Mass;
extern SettingT<GameSettingCollection> fPhysicsDamageSpeedBase;
extern SettingT<GameSettingCollection> fPhysicsDamageSpeedMin;
extern SettingT<GameSettingCollection> fPhysicsDamageSpeedMult;

namespace TESHavokUtilities {

float GetMaterialBuoyancy(unsigned int aeMaterial) {
    BGSMaterialType *pMaterialFromID = BGSMaterialType::GetMaterialFromID(aeMaterial);
    if (pMaterialFromID)
        return pMaterialFromID->QBuoyancy();
    return 0.0f;
}

TESObjectREFR *FindBodyIdRef(const hknpBSWorld &arWorld, hknpBodyId aBodyId) {
    bhkNPCollisionObject *pGetbhk = bhkNPCollisionObject::Getbhk(&arWorld, aBodyId);
    if (pGetbhk)
        return TESObjectREFR::FindReferenceFor3D(pGetbhk->GetSceneGraphObject());
    return 0;
}

float GetDamageForImpact(float afMass, float afSpeed) {
    float fdamage;
    if (afMass < fPhysicsDamage1Mass.uValue.f) {
        fdamage = 0.0f;
    } else if (afMass < fPhysicsDamage2Mass.uValue.f) {
        fdamage = fPhysicsDamage1Damage.uValue.f;
    } else if (afMass < fPhysicsDamage3Mass.uValue.f)
        fdamage = fPhysicsDamage2Damage.uValue.f;
    else
        fdamage = fPhysicsDamage3Damage.uValue.f;
    float fspeedMult = 0.0f;
    if (afSpeed > fPhysicsDamageSpeedMin.uValue.f)
        fspeedMult = fPhysicsDamageSpeedMult.uValue.f * afSpeed + fPhysicsDamageSpeedBase.uValue.f;
    return fspeedMult * fdamage;
}

}  // namespace TESHavokUtilities

MotionTypeCounts::MotionTypeCounts() : uiDynamic(0), uiKeyframed(0), uiFixed(0) {}
