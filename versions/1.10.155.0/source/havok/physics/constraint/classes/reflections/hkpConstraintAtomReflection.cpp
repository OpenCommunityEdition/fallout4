#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

extern hkClass hkpConstraintAtomClass;
extern hkClass hkpSetupStabilizationAtomClass;
extern hkClass hkp3dAngConstraintAtomClass;
extern hkClass hkpDeformableLinConstraintAtomClass;
extern hkClass hkpDeformableAngConstraintAtomClass;
extern hkClass hkpBallSocketConstraintAtomClass;
extern hkClass hkpStiffSpringConstraintAtomClass;
extern hkClass hkpSetLocalTransformsConstraintAtomClass;
extern hkClass hkpSetLocalTranslationsConstraintAtomClass;
extern hkClass hkpSetLocalRotationsConstraintAtomClass;
extern hkClass hkpOverwritePivotConstraintAtomClass;
extern hkClass hkpLinConstraintAtomClass;
extern hkClass hkpLinSoftConstraintAtomClass;
extern hkClass hkpLinLimitConstraintAtomClass;
extern hkClass hkp2dAngConstraintAtomClass;
extern hkClass hkpAngConstraintAtomClass;
extern hkClass hkpAngLimitConstraintAtomClass;
extern hkClass hkpTwistLimitConstraintAtomClass;
extern hkClass hkpConeLimitConstraintAtomClass;
extern hkClass hkpAngFrictionConstraintAtomClass;
extern hkClass hkpAngMotorConstraintAtomClass;
extern hkClass hkpRagdollMotorConstraintAtomClass;
extern hkClass hkpLinFrictionConstraintAtomClass;
extern hkClass hkpWheelFrictionConstraintAtomAxleClass;
extern hkClass hkpWheelFrictionConstraintAtomClass;
extern hkClass hkpLinMotorConstraintAtomClass;
extern hkClass hkpPulleyConstraintAtomClass;
extern hkClass hkpRackAndPinionConstraintAtomClass;
extern hkClass hkpCogWheelConstraintAtomClass;

const hkClass &hkp2dAngConstraintAtom::staticClass() {
    return hkp2dAngConstraintAtomClass;
}

const hkClass &hkp3dAngConstraintAtom::staticClass() {
    return hkp3dAngConstraintAtomClass;
}

const hkClass &hkpAngConstraintAtom::staticClass() {
    return hkpAngConstraintAtomClass;
}

const hkClass &hkpAngFrictionConstraintAtom::staticClass() {
    return hkpAngFrictionConstraintAtomClass;
}

const hkClass &hkpAngLimitConstraintAtom::staticClass() {
    return hkpAngLimitConstraintAtomClass;
}

const hkClass &hkpAngMotorConstraintAtom::staticClass() {
    return hkpAngMotorConstraintAtomClass;
}

const hkClass &hkpBallSocketConstraintAtom::staticClass() {
    return hkpBallSocketConstraintAtomClass;
}

const hkClass &hkpCogWheelConstraintAtom::staticClass() {
    return hkpCogWheelConstraintAtomClass;
}

const hkClass &hkpConeLimitConstraintAtom::staticClass() {
    return hkpConeLimitConstraintAtomClass;
}

const hkClass &hkpConstraintAtom::staticClass() {
    return hkpConstraintAtomClass;
}

const hkClass &hkpDeformableAngConstraintAtom::staticClass() {
    return hkpDeformableAngConstraintAtomClass;
}

const hkClass &hkpDeformableLinConstraintAtom::staticClass() {
    return hkpDeformableLinConstraintAtomClass;
}

const hkClass &hkpLinConstraintAtom::staticClass() {
    return hkpLinConstraintAtomClass;
}

const hkClass &hkpLinFrictionConstraintAtom::staticClass() {
    return hkpLinFrictionConstraintAtomClass;
}

const hkClass &hkpLinLimitConstraintAtom::staticClass() {
    return hkpLinLimitConstraintAtomClass;
}

const hkClass &hkpLinMotorConstraintAtom::staticClass() {
    return hkpLinMotorConstraintAtomClass;
}

const hkClass &hkpLinSoftConstraintAtom::staticClass() {
    return hkpLinSoftConstraintAtomClass;
}

const hkClass &hkpOverwritePivotConstraintAtom::staticClass() {
    return hkpOverwritePivotConstraintAtomClass;
}

const hkClass &hkpPulleyConstraintAtom::staticClass() {
    return hkpPulleyConstraintAtomClass;
}

const hkClass &hkpRackAndPinionConstraintAtom::staticClass() {
    return hkpRackAndPinionConstraintAtomClass;
}

const hkClass &hkpRagdollMotorConstraintAtom::staticClass() {
    return hkpRagdollMotorConstraintAtomClass;
}

const hkClass &hkpSetLocalRotationsConstraintAtom::staticClass() {
    return hkpSetLocalRotationsConstraintAtomClass;
}

const hkClass &hkpSetLocalTransformsConstraintAtom::staticClass() {
    return hkpSetLocalTransformsConstraintAtomClass;
}

const hkClass &hkpSetLocalTranslationsConstraintAtom::staticClass() {
    return hkpSetLocalTranslationsConstraintAtomClass;
}

const hkClass &hkpSetupStabilizationAtom::staticClass() {
    return hkpSetupStabilizationAtomClass;
}

const hkClass &hkpStiffSpringConstraintAtom::staticClass() {
    return hkpStiffSpringConstraintAtomClass;
}

const hkClass &hkpTwistLimitConstraintAtom::staticClass() {
    return hkpTwistLimitConstraintAtomClass;
}

const hkClass &hkpWheelFrictionConstraintAtom::Axle::staticClass() {
    return hkpWheelFrictionConstraintAtomAxleClass;
}

const hkClass &hkpWheelFrictionConstraintAtom::staticClass() {
    return hkpWheelFrictionConstraintAtomClass;
}
