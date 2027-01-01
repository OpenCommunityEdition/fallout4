#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1408c8070
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:1141
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408c8080 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatFlagsT<char>
template <class T> class CombatFlagsT {
public:
    T Flags;
};

namespace CombatMathUtilities {

// src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<T>
template <class T> class ShapeT : public Shape {
public:
    static unsigned int uiShapeType;
};

// src: PC_PDB_2019 CombatMathUtilities::Sphere
class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

// src: PC_PDB_2019 CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

// src: PC_PDB_2019 0x1408c8080
bool CalculateIntersection(const SweptShape<Sphere>& arSweptSphere1, const SweptShape<Sphere>& arSweptSphere2, float& arfIntersection)
{
    arfIntersection = -1.0f;

    float fRadius = arSweptSphere1.mShape.fRadius + arSweptSphere2.mShape.fRadius;                   // src: reasoned (sum of radii)
    NiPoint3 kDelta = arSweptSphere2.mShape.Center - arSweptSphere1.mShape.Center;                // src: reasoned (center delta)
    NiPoint3 kVelocity = arSweptSphere2.Translation - arSweptSphere1.Translation;                   // src: reasoned (relative sweep)

    float fC = kDelta.y * kDelta.y + kDelta.x * kDelta.x + kDelta.z * kDelta.z - fRadius * fRadius;  // src: reasoned (quadratic c)
    if (fC < 0.0f) {
        arfIntersection = 0.0f;
    } else {
        float fA = kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y + kVelocity.z * kVelocity.z;    // src: reasoned (quadratic a)
        if (fA > 0.0001f) {
            float fB = kVelocity.x * kDelta.x + kVelocity.y * kDelta.y + kVelocity.z * kDelta.z;        // src: reasoned (quadratic b/2)
            if (fB < 0.0f) {
                float fDisc = fB * fB - fA * fC;                                                         // src: reasoned (discriminant)
                if (fDisc >= 0.0f) {
                    arfIntersection = (-fB - sqrtf(fDisc)) / fA;
                }
            }
        }
    }
    return arfIntersection >= 0.0f && arfIntersection <= 1.0f;
}

}
}   // namespace f4m_1408c8080
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
