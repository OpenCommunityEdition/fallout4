#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <new>
#include <cstdint>

// @f4 0x141768cd0
// hkArrayUtil::constructWithCopy<hkMassElement>   hkarrayutil.inl:33
namespace f4m_141768ce0 {
class hkVector4f
{
    __m128 m_quad;
};

class hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void constructWithCopy(Element* elements, int count, const Element& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141768ce0
template <>
void hkArrayUtil::constructWithCopy<hkMassElement>(
    hkMassElement* elements, int count, const hkMassElement& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMassElement(value);
}
}   // namespace f4m_141768ce0
