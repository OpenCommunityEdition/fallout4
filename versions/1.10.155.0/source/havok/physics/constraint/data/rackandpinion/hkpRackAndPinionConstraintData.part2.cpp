#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141f76d30
// hkpRackAndPinionConstraintData::setInBodySpace   hkprackandpinionconstraintdata.cpp:75
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f76d40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: original reciprocal square root constants
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: reasoned from the constraint data and atom layouts
class hkpConstraintData : public hkReferencedObject
{
    hkUlong m_userData;
};

// src: reasoned name for the shared atom header
struct hkpConstraintAtom
{
    hkUint16 m_type;
};

// src: PC_PDB_2019 symbols and the two local transforms
struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

// src: PC_PDB_2019 symbols and the rack and pinion settings
struct hkpRackAndPinionConstraintAtom : hkpConstraintAtom
{
    hkReal m_pinionRadiusOrScrewPitch;
    hkBool m_isScrew;
};

// src: PC_PDB_2019 0x141f76d40
class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
    // src: reasoned from the constraint modes
    enum Type
    {
        TYPE_RACK_AND_PINION,
        TYPE_SCREW
    };

    void setInBodySpace(const hkVector4f& pinionARotationPivotInA,
        const hkVector4f& pinionARotationPivotInB, const hkVector4f& pinionARotationAxisInA,
        const hkVector4f& rackBShiftAxisInB, float pinionRadiusOrScrewPitch, Type type);

private:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpRackAndPinionConstraintAtom m_rackAndPinion;
    };

    Atoms m_atoms;
};

// src: PC_PDB_2019 0x141f76d40
void hkpRackAndPinionConstraintData::setInBodySpace(const hkVector4f& pinionARotationPivotInA,
    const hkVector4f& pinionARotationPivotInB, const hkVector4f& pinionARotationAxisInA,
    const hkVector4f& rackBShiftAxisInB, float pinionRadiusOrScrewPitch, Type type)
{
    hkTransformf& transformA = m_atoms.m_transforms.m_transformA;
    hkTransformf& transformB = m_atoms.m_transforms.m_transformB;
    hkRotationf& rotationA = transformA.getRotation();
    hkRotationf& rotationB = transformB.getRotation();

    rotationA.setColumn<0>(pinionARotationAxisInA);
    rotationB.setColumn<0>(rackBShiftAxisInB);

    hkVector4Util::calculatePerpendicularVector(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    hkVector4Util::calculatePerpendicularVector(rotationB.getColumn<0>(), rotationB.getColumn<1>());
    rotationA.getColumn<1>().normalize<3>();
    rotationB.getColumn<1>().normalize<3>();
    rotationA.getColumn<2>().setCross(rotationA.getColumn<0>(), rotationA.getColumn<1>());
    rotationB.getColumn<2>().setCross(rotationB.getColumn<0>(), rotationB.getColumn<1>());

    transformA.setTranslation(pinionARotationPivotInA);
    // Q14: Read the second pivot before updating the rack and pinion settings.
    const hkVector4f pivotB = pinionARotationPivotInB;
    m_atoms.m_rackAndPinion.m_pinionRadiusOrScrewPitch = pinionRadiusOrScrewPitch;
    transformB.setTranslation(pivotB);
    m_atoms.m_rackAndPinion.m_isScrew = (type == TYPE_SCREW);
}
}   // namespace f4m_141f76d40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
