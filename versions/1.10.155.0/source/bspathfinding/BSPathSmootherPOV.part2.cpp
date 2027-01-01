#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>

// @f4 0x1424d0a50
// `anonymous namespace'::AngleArcStartSort   bspathsmootherpov.cpp:576
namespace f4m_1424d0a60 {
// The quadrant a direction points into, counted counter-clockwise from the positive x axis.
inline int GetQuadrant(const NiPoint2& direction)
{
    int quadrant = 0;
    if (direction.y < 0.0f)
        quadrant = 3;
    if (direction.x < 0.0f)
        quadrant ^= 1;
    return quadrant;
}

// Within a quadrant y alone orders unit directions: it rises with the angle on the right side and falls on the left.
inline bool HasSmallerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant < rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y < right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y > right.y)
            return true;
    }
    return false;
}

inline bool HasLargerAngle(const NiPoint2& left, const NiPoint2& right)
{
    int leftQuadrant = GetQuadrant(left);
    int rightQuadrant = GetQuadrant(right);
    if (leftQuadrant > rightQuadrant)
        return true;
    if (leftQuadrant == rightQuadrant)
    {
        if ((leftQuadrant == 0 || leftQuadrant == 3) && left.y > right.y)
            return true;
        if ((leftQuadrant == 1 || leftQuadrant == 2) && left.y < right.y)
            return true;
    }
    return false;
}

// Sort order for unit directions: the largest angle first.
// src: reasoned name (a comparison by angle that returns 1, -1 or 0, next to FindBestExitAngle)
int CompareDirectionsByAngle(const NiPoint2& left, const NiPoint2& right)
{
    int result = 0;
    if (HasSmallerAngle(left, right))
        result = 1;
    else if (HasLargerAngle(left, right))
        result = -1;
    return result;
}
}   // namespace f4m_1424d0a60

// @f4 0x1424d5340
// AngleSinCosArc::GetAngleLength   anglesincos.h:454
namespace f4m_1424d5350 {
// AngleSinCosArc::GetAngleLength: the angle swept from Start to End going in Dir, in radians (0 to 2 pi).

// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

    float GetAngle() const { return atan2f(fSin, fCos); }
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        kResult.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return kResult;
    }
};

// src: PC_PDB_2019 (layout)
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_INCREASING = 0,
    ANGLE_DIRECTION_DECREASING = 1
};

// src: PC_PDB_2019 (layout)
struct AngleSinCosArc
{
    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10

    float GetAngleLength() const;
};

extern float TWOPI;     // 2 pi, a writable global

// src: PC_PDB_2019 0x1424d5350
float AngleSinCosArc::GetAngleLength() const
{
    const float fAngle = (End - Start).GetAngle();
    float fResult;
    if (Dir == ANGLE_DIRECTION_INCREASING)
        fResult = fAngle >= 0.0f ? fAngle : TWOPI + fAngle;
    else
        fResult = fAngle < 0.0f ? -fAngle : TWOPI - fAngle;
    return fResult;
}
}   // namespace f4m_1424d5350

// @f4 0x1424d5580
// AngleSinCosArc::GetMidAngle   anglesincos.h:487
namespace f4m_1424d5590 {
enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

struct AngleSinCos
{
    float fCos;
    float fSin;

    void AngleSinCos_DivideBy2();
};

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;

    void AngleSinCosArc_GetMidAngle(AngleSinCos& arOutMidAngle) const;
};

extern float AngleSinCos_AngleSinCosPI;
extern float DAT_1438ad3a4;

void AngleSinCosArc::AngleSinCosArc_GetMidAngle(AngleSinCos& arOutMidAngle) const
{
    arOutMidAngle.fCos = End.fCos;
    arOutMidAngle.fSin = End.fSin;
    float fCos = arOutMidAngle.fCos;
    float fSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fCos * Start.fCos + fSin * Start.fSin;
    arOutMidAngle.fSin = fSin * Start.fCos - fCos * Start.fSin;

    int iQuadrant = 0;
    if (arOutMidAngle.fSin < 0.0f)
    {
        iQuadrant = 3;
    }
    if (arOutMidAngle.fCos < 0.0f)
    {
        iQuadrant ^= 1;
    }

    bool bFlip = (iQuadrant >= 2) == (Dir == AD_CCW);
    arOutMidAngle.AngleSinCos_DivideBy2();
    if (bFlip)
    {
        float fOldCos = arOutMidAngle.fCos;
        float fOldSin = arOutMidAngle.fSin;
        arOutMidAngle.fCos = AngleSinCos_AngleSinCosPI * fOldCos - DAT_1438ad3a4 * fOldSin;
        arOutMidAngle.fSin = AngleSinCos_AngleSinCosPI * fOldSin + DAT_1438ad3a4 * fOldCos;
    }

    float fMidCos = arOutMidAngle.fCos;
    float fMidSin = arOutMidAngle.fSin;
    arOutMidAngle.fCos = fMidCos * Start.fCos - fMidSin * Start.fSin;
    arOutMidAngle.fSin = fMidCos * Start.fSin + fMidSin * Start.fCos;
}
}   // namespace f4m_1424d5590
