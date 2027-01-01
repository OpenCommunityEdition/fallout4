#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419303d0
// hkpRagdollConstraintData::isValid   hkpragdollconstraintdata.cpp:201
namespace f4m_1419303e0 {
extern const float DAT_142c49dd8;
extern const float DAT_142c6a538;
extern const float DAT_142c89518;

struct hkpRagdollConstraintData
{
    char pad00[0x30];
    hkRotationf rotationA;
    char pad60[0x10];
    hkRotationf rotationB;
    char padA0[0x12];
    unsigned char solvingMethod;
    char padB3[0x85];
    float twistMinAngle;
    float twistMaxAngle;
    char pad140[0x18];
    float coneMinAngle;
    float coneMaxAngle;
    char pad160[0x18];
    float planesMinAngle;
    float planesMaxAngle;
    char pad180[0x12];
    unsigned char setupEnabled;
    char pad193[0x0d];

    hkBool isValid() const;
};

// src: PC_PDB_2019 0x1419303e0
hkBool hkpRagdollConstraintData::isValid() const
{
    if (setupEnabled == 0 && solvingMethod == 0)
        return false;

    bool valid = rotationA.isOrthonormal(DAT_142c89518) &&
                 rotationB.isOrthonormal(DAT_142c89518) &&
                 coneMinAngle == DAT_142c6a538 &&
                 coneMaxAngle >= 0.0f &&
                 coneMaxAngle <= DAT_142c49dd8 &&
                 planesMinAngle <= planesMaxAngle &&
                 twistMinAngle <= twistMaxAngle;
    return hkBool(valid);
}
}   // namespace f4m_1419303e0
