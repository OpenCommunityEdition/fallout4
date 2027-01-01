#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>
#include "BSTArray.h"

// @f4 0x142569f30
// PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle   pathfollowerstateturntoangle.cpp:32
namespace f4m_142569f40 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& src) throw() : x(src.x), y(src.y), z(src.z) {}
    float x, y, z;
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;


class IPathFollowerState
{
public:
    IPathFollowerState() throw();
    virtual ~IPathFollowerState();
};

struct BSPathingFaceTarget
{
    BSPathingFaceTarget() throw()
        : eType(0)
        , Direction(NiPoint3_INFINITY_POINT3)
    {
        fAngle = 0.0f;
        fMin = FLT_MAX;
        fMax = FLT_MAX;
    }

    uint32_t eType;     // 0x00
    NiPoint3 Direction; // 0x04
    float fAngle;       // 0x10
    float fMin;         // 0x14
    float fMax;         // 0x18
};

// src: RTTI
class PathFollowerStateTurnToAngle : public IPathFollowerState
{
public:
    PathFollowerStateTurnToAngle() throw();
    virtual ~PathFollowerStateTurnToAngle();

    BSPathingFaceTarget FaceTarget;     // 0x08
};

// src: PC_PDB_2019 0x142569f40
PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle() throw()
{
}
}   // namespace f4m_142569f40
