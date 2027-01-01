#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"

// @f4 0x14097e650
// CombatMathUtilities::GetShapeLocation<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:2005
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14097e660 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<SweptShape<AABB> >>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<SweptShape<AABB> >&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e660
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14097e760
// CombatMathUtilities::GetShapeLocation<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:2005
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14097e770 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<AABB>>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<AABB>&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e770
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14097e870
// CombatMathUtilities::GetShapeLocation<CombatMathUtilities::AABB>   combatmathutilities.cpp:2005
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14097e880 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<AABB>(const Shape& shape, NiPoint3& position)
{
    static_cast<const AABB&>(shape).GetPosition(position);
}

}
}   // namespace f4m_14097e880
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988420
// CombatMathUtilities::SetShapeLocation<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> > >   combatmathutilities.cpp:2014
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140988430 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<SweptShape<AABB> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<AABB> >&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988430
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988580
// CombatMathUtilities::SetShapeLocation<CombatMathUtilities::SweptShape<CombatMathUtilities::AABB> >   combatmathutilities.cpp:2014
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140988590 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<AABB>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<AABB>&>(shape).SetPosition(position);
}

}
}   // namespace f4m_140988590
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409886e0
// CombatMathUtilities::SetShapeLocation<CombatMathUtilities::AABB>   combatmathutilities.cpp:2014
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1409886f0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<AABB>(Shape& shape, const NiPoint3& position)
{
    static_cast<AABB&>(shape).SetPosition(position);
}

}
}   // namespace f4m_1409886f0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
