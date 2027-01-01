#include "f4_common.h"


// @f4 0x141df3800
// finishLoadedObjecthkp2dAngConstraintAtom   hkpconstraintatomreflection.cpp:76
namespace f4m_141df3810 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkp2dAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3810

// @f4 0x141df3810
// cleanupLoadedObjecthkp2dAngConstraintAtom   hkpconstraintatomreflection.cpp:82
namespace f4m_141df3820 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkp2dAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3820

// @f4 0x141df3820
// finishLoadedObjecthkp3dAngConstraintAtom   hkpconstraintatomreflection.cpp:129
namespace f4m_141df3830 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkp3dAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3830

// @f4 0x141df3830
// cleanupLoadedObjecthkp3dAngConstraintAtom   hkpconstraintatomreflection.cpp:135
namespace f4m_141df3840 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkp3dAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3840

// @f4 0x141df3840
// finishLoadedObjecthkpAngConstraintAtom   hkpconstraintatomreflection.cpp:184
namespace f4m_141df3850 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3850

// @f4 0x141df3850
// cleanupLoadedObjecthkpAngConstraintAtom   hkpconstraintatomreflection.cpp:190
namespace f4m_141df3860 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3860

// @f4 0x141df3860
// finishLoadedObjecthkpAngFrictionConstraintAtom   hkpconstraintatomreflection.cpp:241
namespace f4m_141df3870 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpAngFrictionConstraintAtom_f()
{
}
}   // namespace f4m_141df3870

// @f4 0x141df3870
// cleanupLoadedObjecthkpAngFrictionConstraintAtom   hkpconstraintatomreflection.cpp:247
namespace f4m_141df3880 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngFrictionConstraintAtom_f()
{
}
}   // namespace f4m_141df3880

// @f4 0x141df3880
// finishLoadedObjecthkpAngLimitConstraintAtom   hkpconstraintatomreflection.cpp:319
namespace f4m_141df3890 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpAngLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df3890

// @f4 0x141df3890
// cleanupLoadedObjecthkpAngLimitConstraintAtom   hkpconstraintatomreflection.cpp:325
namespace f4m_141df38a0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df38a0

// @f4 0x141df38a0
// finishLoadedObjecthkpAngMotorConstraintAtom   hkpconstraintatomreflection.cpp:379
namespace f4m_141df38b0 {
// Marks the three 16-bit indexes of the constraint atom (+0x4, +0x6, +0x8) as unset (-1), when there is an atom.
void finishLoadedObjecthkpAngMotorConstraintAtom_f(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
        *reinterpret_cast<int16_t*>(atom + 8) = unset;
    }
}
}   // namespace f4m_141df38b0

// @f4 0x141df38c0
// cleanupLoadedObjecthkpAngMotorConstraintAtom   hkpconstraintatomreflection.cpp:385
namespace f4m_141df38d0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpAngMotorConstraintAtom_f()
{
}
}   // namespace f4m_141df38d0

// @f4 0x141df38d0
// finishLoadedObjecthkpBallSocketConstraintAtom   hkpconstraintatomreflection.cpp:459
namespace f4m_141df38e0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpBallSocketConstraintAtom_f()
{
}
}   // namespace f4m_141df38e0

// @f4 0x141df38e0
// cleanupLoadedObjecthkpBallSocketConstraintAtom   hkpconstraintatomreflection.cpp:465
namespace f4m_141df38f0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBallSocketConstraintAtom_f()
{
}
}   // namespace f4m_141df38f0

// @f4 0x141df38f0
// finishLoadedObjecthkpCogWheelConstraintAtom   hkpconstraintatomreflection.cpp:517
namespace f4m_141df3900 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpCogWheelConstraintAtom_f()
{
}
}   // namespace f4m_141df3900

// @f4 0x141df3900
// cleanupLoadedObjecthkpCogWheelConstraintAtom   hkpconstraintatomreflection.cpp:523
namespace f4m_141df3910 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpCogWheelConstraintAtom_f()
{
}
}   // namespace f4m_141df3910

// @f4 0x141df3910
// finishLoadedObjecthkpConeLimitConstraintAtom   hkpconstraintatomreflection.cpp:613
namespace f4m_141df3920 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpConeLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df3920

// @f4 0x141df3920
// cleanupLoadedObjecthkpConeLimitConstraintAtom   hkpconstraintatomreflection.cpp:619
namespace f4m_141df3930 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpConeLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df3930

// @f4 0x141df3930
// finishLoadedObjecthkpConstraintAtom   hkpconstraintatomreflection.cpp:739
namespace f4m_141df3940 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpConstraintAtom_f()
{
}
}   // namespace f4m_141df3940

// @f4 0x141df3940
// cleanupLoadedObjecthkpConstraintAtom   hkpconstraintatomreflection.cpp:745
namespace f4m_141df3950 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpConstraintAtom_f()
{
}
}   // namespace f4m_141df3950

// @f4 0x141df3950
// finishLoadedObjecthkpDeformableAngConstraintAtom   hkpconstraintatomreflection.cpp:817
namespace f4m_141df3960 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpDeformableAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3960

// @f4 0x141df3960
// cleanupLoadedObjecthkpDeformableAngConstraintAtom   hkpconstraintatomreflection.cpp:823
namespace f4m_141df3970 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpDeformableAngConstraintAtom_f()
{
}
}   // namespace f4m_141df3970

// @f4 0x141df3970
// finishLoadedObjecthkpDeformableLinConstraintAtom   hkpconstraintatomreflection.cpp:895
namespace f4m_141df3980 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpDeformableLinConstraintAtom_f()
{
}
}   // namespace f4m_141df3980

// @f4 0x141df3980
// cleanupLoadedObjecthkpDeformableLinConstraintAtom   hkpconstraintatomreflection.cpp:901
namespace f4m_141df3990 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpDeformableLinConstraintAtom_f()
{
}
}   // namespace f4m_141df3990

// @f4 0x141df3990
// finishLoadedObjecthkpLinConstraintAtom   hkpconstraintatomreflection.cpp:949
namespace f4m_141df39a0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpLinConstraintAtom_f()
{
}
}   // namespace f4m_141df39a0

// @f4 0x141df39a0
// cleanupLoadedObjecthkpLinConstraintAtom   hkpconstraintatomreflection.cpp:955
namespace f4m_141df39b0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinConstraintAtom_f()
{
}
}   // namespace f4m_141df39b0

// @f4 0x141df39b0
// finishLoadedObjecthkpLinFrictionConstraintAtom   hkpconstraintatomreflection.cpp:1005
namespace f4m_141df39c0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpLinFrictionConstraintAtom_f()
{
}
}   // namespace f4m_141df39c0

// @f4 0x141df39c0
// cleanupLoadedObjecthkpLinFrictionConstraintAtom   hkpconstraintatomreflection.cpp:1011
namespace f4m_141df39d0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinFrictionConstraintAtom_f()
{
}
}   // namespace f4m_141df39d0

// @f4 0x141df39d0
// finishLoadedObjecthkpLinLimitConstraintAtom   hkpconstraintatomreflection.cpp:1061
namespace f4m_141df39e0 {
// Does nothing.
void finishLoadedObjecthkpLinLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df39e0

// @f4 0x141df39e0
// cleanupLoadedObjecthkpLinLimitConstraintAtom   hkpconstraintatomreflection.cpp:1067
namespace f4m_141df39f0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df39f0

// @f4 0x141df39f0
// finishLoadedObjecthkpLinMotorConstraintAtom   hkpconstraintatomreflection.cpp:1119
namespace f4m_141df3a00 {
// Marks both 16-bit indexes of the constraint atom (+0x4 and +0x6) as unset (-1), when there is an atom.
void finishLoadedObjecthkpLinMotorConstraintAtom_f(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}
}   // namespace f4m_141df3a00

// @f4 0x141df3a10
// cleanupLoadedObjecthkpLinMotorConstraintAtom   hkpconstraintatomreflection.cpp:1125
namespace f4m_141df3a20 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinMotorConstraintAtom_f()
{
}
}   // namespace f4m_141df3a20

// @f4 0x141df3a20
// finishLoadedObjecthkpLinSoftConstraintAtom   hkpconstraintatomreflection.cpp:1175
namespace f4m_141df3a30 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpLinSoftConstraintAtom_f()
{
}
}   // namespace f4m_141df3a30

// @f4 0x141df3a30
// cleanupLoadedObjecthkpLinSoftConstraintAtom   hkpconstraintatomreflection.cpp:1181
namespace f4m_141df3a40 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpLinSoftConstraintAtom_f()
{
}
}   // namespace f4m_141df3a40

// @f4 0x141df3a40
// finishLoadedObjecthkpOverwritePivotConstraintAtom   hkpconstraintatomreflection.cpp:1229
namespace f4m_141df3a50 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpOverwritePivotConstraintAtom_f()
{
}
}   // namespace f4m_141df3a50

// @f4 0x141df3a50
// cleanupLoadedObjecthkpOverwritePivotConstraintAtom   hkpconstraintatomreflection.cpp:1235
namespace f4m_141df3a60 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpOverwritePivotConstraintAtom_f()
{
}
}   // namespace f4m_141df3a60

// @f4 0x141df3a60
// finishLoadedObjecthkpPulleyConstraintAtom   hkpconstraintatomreflection.cpp:1285
namespace f4m_141df3a70 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpPulleyConstraintAtom_f()
{
}
}   // namespace f4m_141df3a70

// @f4 0x141df3a70
// cleanupLoadedObjecthkpPulleyConstraintAtom   hkpconstraintatomreflection.cpp:1291
namespace f4m_141df3a80 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpPulleyConstraintAtom_f()
{
}
}   // namespace f4m_141df3a80

// @f4 0x141df3a80
// finishLoadedObjecthkpRackAndPinionConstraintAtom   hkpconstraintatomreflection.cpp:1343
namespace f4m_141df3a90 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpRackAndPinionConstraintAtom_f()
{
}
}   // namespace f4m_141df3a90

// @f4 0x141df3a90
// cleanupLoadedObjecthkpRackAndPinionConstraintAtom   hkpconstraintatomreflection.cpp:1349
namespace f4m_141df3aa0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpRackAndPinionConstraintAtom_f()
{
}
}   // namespace f4m_141df3aa0

// @f4 0x141df3aa0
// finishLoadedObjecthkpRagdollMotorConstraintAtom   hkpconstraintatomreflection.cpp:1400
namespace f4m_141df3ab0 {
// Sets both 16-bit indexes of the constraint atom (+0x4 and +0x6) to -1 (unset), when there is an atom.
void finishLoadedObjecthkpRagdollMotorConstraintAtom_f(char* atom)
{
    if (atom) {
        int16_t unset = -1;
        *reinterpret_cast<int16_t*>(atom + 4) = unset;
        *reinterpret_cast<int16_t*>(atom + 6) = unset;
    }
}
}   // namespace f4m_141df3ab0

// @f4 0x141df3ac0
// cleanupLoadedObjecthkpRagdollMotorConstraintAtom   hkpconstraintatomreflection.cpp:1406
namespace f4m_141df3ad0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpRagdollMotorConstraintAtom_f()
{
}
}   // namespace f4m_141df3ad0

// @f4 0x141df3ad0
// finishLoadedObjecthkpSetLocalRotationsConstraintAtom   hkpconstraintatomreflection.cpp:1454
namespace f4m_141df3ae0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetLocalRotationsConstraintAtom_f()
{
}
}   // namespace f4m_141df3ae0

// @f4 0x141df3ae0
// cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom   hkpconstraintatomreflection.cpp:1460
namespace f4m_141df3af0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetLocalRotationsConstraintAtom_f()
{
}
}   // namespace f4m_141df3af0

// @f4 0x141df3af0
// finishLoadedObjecthkpSetLocalTransformsConstraintAtom   hkpconstraintatomreflection.cpp:1508
namespace f4m_141df3b00 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetLocalTransformsConstraintAtom_f()
{
}
}   // namespace f4m_141df3b00

// @f4 0x141df3b00
// cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom   hkpconstraintatomreflection.cpp:1514
namespace f4m_141df3b10 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetLocalTransformsConstraintAtom_f()
{
}
}   // namespace f4m_141df3b10

// @f4 0x141df3b10
// finishLoadedObjecthkpSetLocalTranslationsConstraintAtom   hkpconstraintatomreflection.cpp:1562
namespace f4m_141df3b20 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetLocalTranslationsConstraintAtom_f()
{
}
}   // namespace f4m_141df3b20

// @f4 0x141df3b20
// cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom   hkpconstraintatomreflection.cpp:1568
namespace f4m_141df3b30 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetLocalTranslationsConstraintAtom_f()
{
}
}   // namespace f4m_141df3b30

// @f4 0x141df3b30
// finishLoadedObjecthkpSetupStabilizationAtom   hkpconstraintatomreflection.cpp:1642
namespace f4m_141df3b40 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpSetupStabilizationAtom_f()
{
}
}   // namespace f4m_141df3b40

// @f4 0x141df3b40
// cleanupLoadedObjecthkpSetupStabilizationAtom   hkpconstraintatomreflection.cpp:1648
namespace f4m_141df3b50 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpSetupStabilizationAtom_f()
{
}
}   // namespace f4m_141df3b50

// @f4 0x141df3b50
// finishLoadedObjecthkpStiffSpringConstraintAtom   hkpconstraintatomreflection.cpp:1696
namespace f4m_141df3b60 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpStiffSpringConstraintAtom_f()
{
}
}   // namespace f4m_141df3b60

// @f4 0x141df3b60
// cleanupLoadedObjecthkpStiffSpringConstraintAtom   hkpconstraintatomreflection.cpp:1702
namespace f4m_141df3b70 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpStiffSpringConstraintAtom_f()
{
}
}   // namespace f4m_141df3b70

// @f4 0x141df3b70
// finishLoadedObjecthkpTwistLimitConstraintAtom   hkpconstraintatomreflection.cpp:1776
namespace f4m_141df3b80 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpTwistLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df3b80

// @f4 0x141df3b80
// cleanupLoadedObjecthkpTwistLimitConstraintAtom   hkpconstraintatomreflection.cpp:1782
namespace f4m_141df3b90 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpTwistLimitConstraintAtom_f()
{
}
}   // namespace f4m_141df3b90

// @f4 0x141df3b90
// finishLoadedObjecthkpWheelFrictionConstraintAtomAxle   hkpconstraintatomreflection.cpp:1837
namespace f4m_141df3ba0 {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpWheelFrictionConstraintAtomAxle_f()
{
}
}   // namespace f4m_141df3ba0

// @f4 0x141df3ba0
// cleanupLoadedObjecthkpWheelFrictionConstraintAtomAxle   hkpconstraintatomreflection.cpp:1843
namespace f4m_141df3bb0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpWheelFrictionConstraintAtomAxle_f()
{
}
}   // namespace f4m_141df3bb0

// @f4 0x141df3bb0
// finishLoadedObjecthkpWheelFrictionConstraintAtom   hkpconstraintatomreflection.cpp:1898
namespace f4m_141df3bc0 {
// When there is an atom and the count is non-zero, clears its four 32-bit values at +0x14.
void finishLoadedObjecthkpWheelFrictionConstraintAtom_f(char* atom, int count)
{
    if (atom && count) {
        uint32_t* values = reinterpret_cast<uint32_t*>(atom + 0x14);
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values[3] = 0;
    }
}
}   // namespace f4m_141df3bc0

// @f4 0x141df3bd0
// cleanupLoadedObjecthkpWheelFrictionConstraintAtom   hkpconstraintatomreflection.cpp:1904
namespace f4m_141df3be0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpWheelFrictionConstraintAtom_f()
{
}
}   // namespace f4m_141df3be0

// @f4 0x141df3be0
// hkpWheelFrictionConstraintAtom::Axle::Axle   hkpconstraintatom.h:1068
namespace f4m_141df3bf0 {
void* hkpWheelFrictionConstraintAtom_Axle_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141df3bf0

// @f4 0x141df3bf0
// hkpOverwritePivotConstraintAtom::hkpOverwritePivotConstraintAtom   hkpconstraintatom.h:585
namespace f4m_141df3c00 {
void* hkpOverwritePivotConstraintAtom_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141df3c00

// @f4 0x141df3c00
// hkpWheelFrictionConstraintAtom::Axle::operator new   hkpconstraintatom.h:1064
namespace f4m_141df3c10 {
// Returns its second argument unchanged.
void* hkpWheelFrictionConstraintAtom_Axle_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c10

// @f4 0x141df3c10
// hkp2dAngConstraintAtom::operator new   hkpconstraintatom.h:701
namespace f4m_141df3c20 {
// Returns its second argument unchanged.
void* hkp2dAngConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c20

// @f4 0x141df3c20
// hkp3dAngConstraintAtom::operator new   hkpconstraintatom.h:227
namespace f4m_141df3c30 {
// Returns its second argument unchanged.
void* hkp3dAngConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c30

// @f4 0x141df3c30
// hkpAngConstraintAtom::operator new   hkpconstraintatom.h:729
namespace f4m_141df3c40 {
// Returns its second argument unchanged.
void* hkpAngConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c40

// @f4 0x141df3c40
// hkpAngFrictionConstraintAtom::operator new   hkpconstraintatom.h:891
namespace f4m_141df3c50 {
// Returns its second argument unchanged.
void* hkpAngFrictionConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c50

// @f4 0x141df3c50
// hkpAngLimitConstraintAtom::operator new   hkpconstraintatom.h:766
namespace f4m_141df3c60 {
// Returns its second argument unchanged.
void* hkpAngLimitConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c60

// @f4 0x141df3c60
// hkpAngMotorConstraintAtom::operator new   hkpconstraintatom.h:932
namespace f4m_141df3c70 {
// Returns its second argument unchanged.
void* hkpAngMotorConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3c70

// @f4 0x141df3c70
// hkpBallSocketConstraintAtom::operator new   hkpconstraintatom.h:363
namespace f4m_141df3c80 {
void* hkpBallSocketConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3c80

// @f4 0x141df3c80
// hkpCogWheelConstraintAtom::operator new   hkpconstraintatom.h:1305
namespace f4m_141df3c90 {
void* hkpCogWheelConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3c90

// @f4 0x141df3c90
// hkpConeLimitConstraintAtom::operator new   hkpconstraintatom.h:844
namespace f4m_141df3ca0 {
// Returns its second argument unchanged.
void* hkpConeLimitConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3ca0

// @f4 0x141df3ca0
// hkpConstraintAtom::operator new   hkpconstraintatom.h:121
namespace f4m_141df3cb0 {
void* hkpConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cb0

// @f4 0x141df3cb0
// hkpDeformableAngConstraintAtom::operator new   hkpconstraintatom.h:313
namespace f4m_141df3cc0 {
void* hkpDeformableAngConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cc0

// @f4 0x141df3cc0
// hkpDeformableLinConstraintAtom::operator new   hkpconstraintatom.h:260
namespace f4m_141df3cd0 {
void* hkpDeformableLinConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cd0

// @f4 0x141df3cd0
// hkpLinConstraintAtom::operator new   hkpconstraintatom.h:609
namespace f4m_141df3ce0 {
// Returns its second argument unchanged.
void* hkpLinConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3ce0

// @f4 0x141df3ce0
// hkpLinFrictionConstraintAtom::operator new   hkpconstraintatom.h:1024
namespace f4m_141df3cf0 {
void* hkpLinFrictionConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3cf0

// @f4 0x141df3cf0
// hkpLinLimitConstraintAtom::operator new   hkpconstraintatom.h:669
namespace f4m_141df3d00 {
void* hkpLinLimitConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d00

// @f4 0x141df3d00
// hkpLinMotorConstraintAtom::operator new   hkpconstraintatom.h:1191
namespace f4m_141df3d10 {
void* hkpLinMotorConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d10

// @f4 0x141df3d10
// hkpLinSoftConstraintAtom::operator new   hkpconstraintatom.h:638
namespace f4m_141df3d20 {
// Returns its second argument unchanged.
void* hkpLinSoftConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3d20

// @f4 0x141df3d20
// hkpOverwritePivotConstraintAtom::operator new   hkpconstraintatom.h:581
namespace f4m_141df3d30 {
void* hkpOverwritePivotConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d30

// @f4 0x141df3d30
// hkpPulleyConstraintAtom::operator new   hkpconstraintatom.h:1231
namespace f4m_141df3d40 {
void* hkpPulleyConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d40

// @f4 0x141df3d40
// hkpRackAndPinionConstraintAtom::operator new   hkpconstraintatom.h:1258
namespace f4m_141df3d50 {
void* hkpRackAndPinionConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d50

// @f4 0x141df3d50
// hkpRagdollMotorConstraintAtom::operator new   hkpconstraintatom.h:986
namespace f4m_141df3d60 {
// Returns its second argument unchanged.
void* hkpRagdollMotorConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3d60

// @f4 0x141df3d60
// hkpSetLocalRotationsConstraintAtom::operator new   hkpconstraintatom.h:559
namespace f4m_141df3d70 {
void* hkpSetLocalRotationsConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d70

// @f4 0x141df3d70
// hkpSetLocalTransformsConstraintAtom::operator new   hkpconstraintatom.h:511
namespace f4m_141df3d80 {
void* hkpSetLocalTransformsConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d80

// @f4 0x141df3d80
// hkpSetLocalTranslationsConstraintAtom::operator new   hkpconstraintatom.h:535
namespace f4m_141df3d90 {
void* hkpSetLocalTranslationsConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3d90

// @f4 0x141df3d90
// hkpSetupStabilizationAtom::operator new   hkpconstraintatom.h:153
namespace f4m_141df3da0 {
// Returns its second argument unchanged.
void* hkpSetupStabilizationAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3da0

// @f4 0x141df3da0
// hkpStiffSpringConstraintAtom::operator new   hkpconstraintatom.h:483
namespace f4m_141df3db0 {
void* hkpStiffSpringConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3db0

// @f4 0x141df3db0
// hkpTwistLimitConstraintAtom::operator new   hkpconstraintatom.h:797
namespace f4m_141df3dc0 {
void* hkpTwistLimitConstraintAtom_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141df3dc0

// @f4 0x141df3dc0
// hkpWheelFrictionConstraintAtom::operator new   hkpconstraintatom.h:1123
namespace f4m_141df3dd0 {
// Returns its second argument unchanged.
void* hkpWheelFrictionConstraintAtom_op_new(void* object, void* value)
{
    return value;
}
}   // namespace f4m_141df3dd0

// @f4 0x142b09890
// `dynamic initializer for 'hkpBallSocketConstraintAtom::Members''   hkpconstraintatomreflection.cpp:405
namespace f4m_142b098a0 {
extern void* hkpConstraintAtomSolvingMethodEnum;
extern void* DAT_14385f030;

void* init_Members()
{
    DAT_14385f030 = hkpConstraintAtomSolvingMethodEnum;
    return hkpConstraintAtomSolvingMethodEnum;
}
}   // namespace f4m_142b098a0

// @f4 0x142b098a0
// `dynamic initializer for 'hkp2dAngConstraintAtomClass''   hkpconstraintatomreflection.cpp:66
namespace f4m_142b098b0 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkp2dAngConstraintAtomClass_f;
extern hkClass hkpConstraintAtomClass_f;
extern hkClassMember hkp2dAngConstraintAtomClass_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkp2dAngConstraintAtom (2 members, 0x10 bytes).
void init_hkp2dAngConstraintAtomClass()
{
    hkClass_ctor(&hkp2dAngConstraintAtomClass_f, "hkp2dAngConstraintAtom", &hkpConstraintAtomClass_f, 0x10, 0, 0, 0, 0, &hkp2dAngConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b098b0

// @f4 0x142b09910
// `dynamic initializer for 'hkp3dAngConstraintAtomClass''   hkpconstraintatomreflection.cpp:119
namespace f4m_142b09920 {
extern unsigned char hkp3dAngConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass_f[];
extern unsigned char hkp3dAngConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkp3dAngConstraintAtomClass()
{
    hkClass_ctor(hkp3dAngConstraintAtomClass_f, "hkp3dAngConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkp3dAngConstraintAtomClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b09920

// @f4 0x142b09980
// `dynamic initializer for 'hkpAngConstraintAtomClass''   hkpconstraintatomreflection.cpp:174
namespace f4m_142b09990 {
extern unsigned char hkpAngConstraintAtomClass_Members[];
extern unsigned char hkpAngConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpAngConstraintAtomClass()
{
    hkClass_ctor(hkpAngConstraintAtomClass_f, "hkpAngConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpAngConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b09990

// @f4 0x142b099f0
// `dynamic initializer for 'hkpAngFrictionConstraintAtomClass''   hkpconstraintatomreflection.cpp:231
namespace f4m_142b09a00 {
extern unsigned char hkpAngFrictionConstraintAtomClass_Members[];
extern unsigned char hkpAngFrictionConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpAngFrictionConstraintAtomClass()
{
    hkClass_ctor(hkpAngFrictionConstraintAtomClass_f, "hkpAngFrictionConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpAngFrictionConstraintAtomClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b09a00

// @f4 0x142b09a60
// `dynamic initializer for 'hkpAngLimitConstraintAtomClass''   hkpconstraintatomreflection.cpp:309
namespace f4m_142b09a70 {
extern unsigned char hkpAngLimitConstraintAtomClass_Members[];
extern unsigned char hkpAngLimitConstraintAtom_Default[];
extern unsigned char hkpAngLimitConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkpAngLimitConstraintAtomClass()
{
    hkClass_ctor(hkpAngLimitConstraintAtomClass_f, "hkpAngLimitConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpAngLimitConstraintAtomClass_Members, 5, hkpAngLimitConstraintAtom_Default, 0, 0, 0);
}
}   // namespace f4m_142b09a70

// @f4 0x142b09ad0
// `dynamic initializer for 'hkpAngMotorConstraintAtomClass''   hkpconstraintatomreflection.cpp:369
namespace f4m_142b09ae0 {
extern unsigned char hkpAngMotorConstraintAtomClass_Members[];
extern unsigned char hkpAngMotorConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpAngMotorConstraintAtomClass()
{
    hkClass_ctor(hkpAngMotorConstraintAtomClass_f, "hkpAngMotorConstraintAtom", hkpConstraintAtomClass_f, 40, 0, 0, 0, 0, hkpAngMotorConstraintAtomClass_Members, 8, 0, 0, 0, 1);
}
}   // namespace f4m_142b09ae0

// @f4 0x142b09b40
// `dynamic initializer for 'hkpBallSocketConstraintAtomClass''   hkpconstraintatomreflection.cpp:449
namespace f4m_142b09b50 {
extern unsigned char hkpBallSocketConstraintAtom_Default[];
extern unsigned char hkpBallSocketConstraintAtom_Members[];
extern unsigned char hkpBallSocketConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpBallSocketConstraintAtomClass()
{
    hkClass_ctor(hkpBallSocketConstraintAtomClass_f, "hkpBallSocketConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpBallSocketConstraintAtom_Members, 6, hkpBallSocketConstraintAtom_Default, 0, 0, 5);
}
}   // namespace f4m_142b09b50

// @f4 0x142b09bb0
// `dynamic initializer for 'hkpCogWheelConstraintAtomClass''   hkpconstraintatomreflection.cpp:507
namespace f4m_142b09bc0 {
extern unsigned char hkpCogWheelConstraintAtomClass_Members[];
extern unsigned char hkpCogWheelConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpCogWheelConstraintAtomClass()
{
    hkClass_ctor(hkpCogWheelConstraintAtomClass_f, "hkpCogWheelConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpCogWheelConstraintAtomClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b09bc0

// @f4 0x142b09c20
// `dynamic initializer for 'hkpConeLimitConstraintAtomClass''   hkpconstraintatomreflection.cpp:603
namespace f4m_142b09c30 {
extern unsigned char hkpConeLimitConstraintAtomEnums[];
extern unsigned char hkpConeLimitConstraintAtom_Default[];
extern unsigned char hkpConeLimitConstraintAtomClass_Members_f[];
extern unsigned char hkpConeLimitConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpConeLimitConstraintAtomClass()
{
    hkClass_ctor(hkpConeLimitConstraintAtomClass_f, "hkpConeLimitConstraintAtom", hkpConstraintAtomClass_f, 32, 0, 0, hkpConeLimitConstraintAtomEnums, 1, hkpConeLimitConstraintAtomClass_Members_f, 9, hkpConeLimitConstraintAtom_Default, 0, 0, 0);
}
}   // namespace f4m_142b09c30

// @f4 0x142b09ca0
// `dynamic initializer for 'hkpConeLimitConstraintAtomClass_Members''   hkpconstraintatomreflection.cpp:559
namespace f4m_142b09cb0 {
extern void* hkpConeLimitConstraintAtomMeasurementModeEnum;
extern void* DAT_14385f318;

void* init_hkpConeLimitConstraintAtomClass_Members()
{
    DAT_14385f318 = hkpConeLimitConstraintAtomMeasurementModeEnum;
    return hkpConeLimitConstraintAtomMeasurementModeEnum;
}
}   // namespace f4m_142b09cb0

// @f4 0x142b09cb0
// `dynamic initializer for 'hkpConstraintAtomClass''   hkpconstraintatomreflection.cpp:729
namespace f4m_142b09cc0 {
extern unsigned char hkpConstraintAtomEnums[];
extern unsigned char hkpConstraintAtomClass_Members_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpConstraintAtomClass()
{
    hkClass_ctor(hkpConstraintAtomClass_f, "hkpConstraintAtom", 0, 2, 0, 0, hkpConstraintAtomEnums, 3, hkpConstraintAtomClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b09cc0

// @f4 0x142b09d20
// `dynamic initializer for 'hkpConstraintAtomClass_Members''   hkpconstraintatomreflection.cpp:713
namespace f4m_142b09d30 {
extern uint64_t hkpConstraintAtomAtomTypeEnum;
extern uint64_t DAT_14385f438;

// src: REASONED; Copies the static scalar value.
void init_hkpConstraintAtomClass_Members() {
    DAT_14385f438 = hkpConstraintAtomAtomTypeEnum;
}
}   // namespace f4m_142b09d30

// @f4 0x142b09d30
// `dynamic initializer for 'hkpDeformableAngConstraintAtomClass''   hkpconstraintatomreflection.cpp:807
namespace f4m_142b09d40 {
extern unsigned char hkpDeformableAngConstraintAtomClass_Members[];
extern unsigned char hkpDeformableAngConstraintAtom_Default[];
extern unsigned char hkpDeformableAngConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpDeformableAngConstraintAtomClass()
{
    hkClass_ctor(hkpDeformableAngConstraintAtomClass_f, "hkpDeformableAngConstraintAtom", hkpConstraintAtomClass_f, 96, 0, 0, 0, 0, hkpDeformableAngConstraintAtomClass_Members, 5, hkpDeformableAngConstraintAtom_Default, 0, 0, 1);
}
}   // namespace f4m_142b09d40

// @f4 0x142b09da0
// `dynamic initializer for 'hkpDeformableLinConstraintAtomClass''   hkpconstraintatomreflection.cpp:885
namespace f4m_142b09db0 {
extern unsigned char hkpDeformableLinConstraintAtomClass_Members[];
extern unsigned char hkpDeformableLinConstraintAtom_Default[];
extern unsigned char hkpDeformableLinConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpDeformableLinConstraintAtomClass()
{
    hkClass_ctor(hkpDeformableLinConstraintAtomClass_f, "hkpDeformableLinConstraintAtom", hkpConstraintAtomClass_f, 96, 0, 0, 0, 0, hkpDeformableLinConstraintAtomClass_Members, 5, hkpDeformableLinConstraintAtom_Default, 0, 0, 1);
}
}   // namespace f4m_142b09db0

// @f4 0x142b09e10
// `dynamic initializer for 'hkpLinConstraintAtomClass''   hkpconstraintatomreflection.cpp:939
namespace f4m_142b09e20 {
extern unsigned char hkpLinConstraintAtomClass_Members[];
extern unsigned char hkpLinConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinConstraintAtomClass()
{
    hkClass_ctor(hkpLinConstraintAtomClass_f, "hkpLinConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpLinConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b09e20

// @f4 0x142b09e80
// `dynamic initializer for 'hkpLinFrictionConstraintAtomClass''   hkpconstraintatomreflection.cpp:995
namespace f4m_142b09e90 {
extern unsigned char hkpLinFrictionConstraintAtomClass_Members[];
extern unsigned char hkpLinFrictionConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinFrictionConstraintAtomClass()
{
    hkClass_ctor(hkpLinFrictionConstraintAtomClass_f, "hkpLinFrictionConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpLinFrictionConstraintAtomClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09e90

// @f4 0x142b09ef0
// `dynamic initializer for 'hkpLinLimitConstraintAtomClass''   hkpconstraintatomreflection.cpp:1051
namespace f4m_142b09f00 {
extern unsigned char hkpLinLimitConstraintAtomClass_Members[];
extern unsigned char hkpLinLimitConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinLimitConstraintAtomClass()
{
    hkClass_ctor(hkpLinLimitConstraintAtomClass_f, "hkpLinLimitConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpLinLimitConstraintAtomClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09f00

// @f4 0x142b09f60
// `dynamic initializer for 'hkpLinMotorConstraintAtomClass''   hkpconstraintatomreflection.cpp:1109
namespace f4m_142b09f70 {
extern unsigned char hkpLinMotorConstraintAtomClass_Members[];
extern unsigned char hkpLinMotorConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpLinMotorConstraintAtomClass()
{
    hkClass_ctor(hkpLinMotorConstraintAtomClass_f, "hkpLinMotorConstraintAtom", hkpConstraintAtomClass_f, 24, 0, 0, 0, 0, hkpLinMotorConstraintAtomClass_Members, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142b09f70

// @f4 0x142b09fd0
// `dynamic initializer for 'hkpLinSoftConstraintAtomClass''   hkpconstraintatomreflection.cpp:1165
namespace f4m_142b09fe0 {
extern unsigned char hkpLinSoftConstraintAtomClass_Members[];
extern unsigned char hkpLinSoftConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinSoftConstraintAtomClass()
{
    hkClass_ctor(hkpLinSoftConstraintAtomClass_f, "hkpLinSoftConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpLinSoftConstraintAtomClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b09fe0

// @f4 0x142b0a040
// `dynamic initializer for 'hkpOverwritePivotConstraintAtomClass''   hkpconstraintatomreflection.cpp:1219
namespace f4m_142b0a050 {
extern unsigned char hkpOverwritePivotConstraintAtomClass_Members[];
extern unsigned char hkpOverwritePivotConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpOverwritePivotConstraintAtomClass()
{
    hkClass_ctor(hkpOverwritePivotConstraintAtomClass_f, "hkpOverwritePivotConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpOverwritePivotConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a050

// @f4 0x142b0a0b0
// `dynamic initializer for 'hkpPulleyConstraintAtomClass''   hkpconstraintatomreflection.cpp:1275
namespace f4m_142b0a0c0 {
class hkClass;
class hkClassMember;

extern hkClass hkpPulleyConstraintAtomClass_f;                 // hkpPulleyConstraintAtom's class
extern hkClass hkpConstraintAtomClass_f;                 // its parent class
extern const hkClassMember hkpPulleyConstraintAtomClass_Members[];   // its declared members
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpPulleyConstraintAtom" (dynamic initializer of the class's reflection data)
void InitHkpPulleyConstraintAtomClass()
{
    hkClass_ctor(&hkpPulleyConstraintAtomClass_f, "hkpPulleyConstraintAtom", &hkpConstraintAtomClass_f, 0x40, nullptr, 0, nullptr, 0,
                  hkpPulleyConstraintAtomClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace f4m_142b0a0c0

// @f4 0x142b0a120
// `dynamic initializer for 'hkpRackAndPinionConstraintAtomClass''   hkpconstraintatomreflection.cpp:1333
namespace f4m_142b0a130 {
extern unsigned char hkpRackAndPinionConstraintAtomClass_Members[];
extern unsigned char hkpRackAndPinionConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpRackAndPinionConstraintAtomClass()
{
    hkClass_ctor(hkpRackAndPinionConstraintAtomClass_f, "hkpRackAndPinionConstraintAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpRackAndPinionConstraintAtomClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a130

// @f4 0x142b0a190
// `dynamic initializer for 'hkpRagdollMotorConstraintAtomClass''   hkpconstraintatomreflection.cpp:1390
namespace f4m_142b0a1a0 {
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkClassInterface;
struct hkCustomAttributes;

extern hkClass hkpRagdollMotorConstraintAtomClass_f;
extern const hkClass hkpConstraintAtomClass_f;
extern const hkClassMember hkpRagdollMotorConstraintAtomClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces, int32_t interfaceCount,
                       const hkClassEnum* enumerations, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount,
                       const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, int32_t version);

void init_hkpRagdollMotorConstraintAtomClass()
{
    hkClass_ctor(&hkpRagdollMotorConstraintAtomClass_f, "hkpRagdollMotorConstraintAtom", &hkpConstraintAtomClass_f,
                  96, 0, 0, 0, 0, hkpRagdollMotorConstraintAtomClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a1a0

// @f4 0x142b0a200
// `dynamic initializer for 'hkpSetLocalRotationsConstraintAtomClass''   hkpconstraintatomreflection.cpp:1444
namespace f4m_142b0a210 {
extern unsigned char hkpSetLocalRotationsConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass_f[];
extern unsigned char hkpSetLocalRotationsConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSetLocalRotationsConstraintAtomClass()
{
    hkClass_ctor(hkpSetLocalRotationsConstraintAtomClass_f, "hkpSetLocalRotationsConstraintAtom", hkpConstraintAtomClass_f, 112, 0, 0, 0, 0, hkpSetLocalRotationsConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a210

// @f4 0x142b0a270
// `dynamic initializer for 'hkpSetLocalTransformsConstraintAtomClass''   hkpconstraintatomreflection.cpp:1498
namespace f4m_142b0a280 {
extern unsigned char hkpSetLocalTransformsConstraintAtomClass_Members[];
extern unsigned char hkpSetLocalTransformsConstraintAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSetLocalTransformsConstraintAtomClass()
{
    hkClass_ctor(hkpSetLocalTransformsConstraintAtomClass_f, "hkpSetLocalTransformsConstraintAtom", hkpConstraintAtomClass_f, 144, 0, 0, 0, 0, hkpSetLocalTransformsConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a280

// @f4 0x142b0a2e0
// `dynamic initializer for 'hkpSetLocalTranslationsConstraintAtomClass''   hkpconstraintatomreflection.cpp:1552
namespace f4m_142b0a2f0 {
// Havok type-info registration tables filled in by this helper.
extern uint8_t hkpSetLocalTranslationsConstraintAtomClass_f[];
extern uint8_t hkpConstraintAtomClass_f[];
extern uint8_t hkpSetLocalTranslationsConstraintAtomClass_Members[];

void hkClass_ctor(void* dst, const char* name, void* vtable, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkpSetLocalTranslationsConstraintAtom" string in the executable
void hkpSetLocalTranslationsConstraintAtom_Register()
{
    hkClass_ctor(&hkpSetLocalTranslationsConstraintAtomClass_f, "hkpSetLocalTranslationsConstraintAtom", &hkpConstraintAtomClass_f, 0x30,
                  0, 0, 0, 0, &hkpSetLocalTranslationsConstraintAtomClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a2f0

// @f4 0x142b0a350
// `dynamic initializer for 'hkpSetupStabilizationAtomClass''   hkpconstraintatomreflection.cpp:1632
namespace f4m_142b0a360 {
extern unsigned char hkpSetupStabilizationAtomClass_Members[];
extern unsigned char hkpSetupStabilizationAtom_Default[];
extern unsigned char hkpSetupStabilizationAtomClass_f[];
extern unsigned char hkpConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkpSetupStabilizationAtomClass()
{
    hkClass_ctor(hkpSetupStabilizationAtomClass_f, "hkpSetupStabilizationAtom", hkpConstraintAtomClass_f, 16, 0, 0, 0, 0, hkpSetupStabilizationAtomClass_Members, 5, hkpSetupStabilizationAtom_Default, 0, 0, 3);
}
}   // namespace f4m_142b0a360

// @f4 0x142b0a3c0
// `dynamic initializer for 'hkpStiffSpringConstraintAtomClass''   hkpconstraintatomreflection.cpp:1686
namespace f4m_142b0a3d0 {
extern unsigned char hkpStiffSpringConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass_f[];
extern unsigned char hkpStiffSpringConstraintAtomClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkpStiffSpringConstraintAtomClass()
{
    hkClass_ctor(hkpStiffSpringConstraintAtomClass_f, "hkpStiffSpringConstraintAtom", hkpConstraintAtomClass_f, 12, 0, 0, 0, 0, hkpStiffSpringConstraintAtomClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a3d0

// @f4 0x142b0a430
// `dynamic initializer for 'hkpTwistLimitConstraintAtomClass''   hkpconstraintatomreflection.cpp:1766
namespace f4m_142b0a440 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hkpTwistLimitConstraintAtomClass_f;
extern hkClass hkpConstraintAtomClass_f;
extern const hkClassMember hkpTwistLimitConstraintAtomClass_Members[];
extern const uint8_t hkpTwistLimitConstraintAtom_Default[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hkpTwistLimitConstraintAtom.
void init_hkpTwistLimitConstraintAtomClass()
{
    hkClass_ctor(&hkpTwistLimitConstraintAtomClass_f, "hkpTwistLimitConstraintAtom", &hkpConstraintAtomClass_f, 0x20, 0, 0, 0, 0,
        hkpTwistLimitConstraintAtomClass_Members, 7, hkpTwistLimitConstraintAtom_Default, 0, 0, 0);
}
}   // namespace f4m_142b0a440

// @f4 0x142b0a4a0
// `dynamic initializer for 'hkpWheelFrictionConstraintAtomAxleClass''   hkpconstraintatomreflection.cpp:1827
namespace f4m_142b0a4b0 {
extern unsigned char hkpWheelFrictionConstraintAtom_AxleClass_Members[];
extern unsigned char hkpWheelFrictionConstraintAtomAxleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWheelFrictionConstraintAtomAxleClass()
{
    hkClass_ctor(hkpWheelFrictionConstraintAtomAxleClass_f, "hkpWheelFrictionConstraintAtomAxle", 0, 44, 0, 0, 0, 0, hkpWheelFrictionConstraintAtom_AxleClass_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a4b0

// @f4 0x142b0a500
// `dynamic initializer for 'hkpWheelFrictionConstraintAtomClass''   hkpconstraintatomreflection.cpp:1888
namespace f4m_142b0a510 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkpWheelFrictionConstraintAtomClass_f;
extern hkClass hkpConstraintAtomClass_f;
extern hkClassMember hkpWheelFrictionConstraintAtomClass_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkpWheelFrictionConstraintAtom (9 members, 0x30 bytes).
void init_hkpWheelFrictionConstraintAtomClass()
{
    hkClass_ctor(&hkpWheelFrictionConstraintAtomClass_f, "hkpWheelFrictionConstraintAtom", &hkpConstraintAtomClass_f, 0x30, 0, 0, 0, 0, &hkpWheelFrictionConstraintAtomClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a510
