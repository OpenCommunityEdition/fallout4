#pragma once

class hkbGeneratorOutput;
class hkbKeyframeBonesModifier;
class hkbPoweredRagdollControlsModifier;
class hkbRigidBodyRagdollControlsModifier;

class hkbRagdollModifierUtils {
public:
    static void poweredRagdollControlsModifierModify(const hkbPoweredRagdollControlsModifier &, hkbGeneratorOutput &);
    static void rigidBodyRagdollControlsModifierModify(const hkbRigidBodyRagdollControlsModifier &, hkbGeneratorOutput &);
    static void keyframeBonesModifierModify(const hkbKeyframeBonesModifier &, hkbGeneratorOutput &);
private:
    static void setRealTrackData(hkbGeneratorOutput &, int, float);
};
