#include "f4_common.h"
#include <stdint.h>
#include <string.h>


// 1.10.163: 0x141b3d040
namespace f4m_141b3d040 {
struct Vec3A
{
    char unk00[0x10];
    float x;
    float y;
    float z;
};

struct Vec3
{
    float x;
    float y;
    float z;
};

void FUN_141b3d040(const Vec3A* a, const Vec3* b, Vec3* out)
{
    out->x = (a->x > b->x) ? -(a->x - b->x) : (b->x - a->x);
    out->y = (a->y > b->y) ? -(a->y - b->y) : (b->y - a->y);
    out->z = (a->z > b->z) ? -(a->z - b->z) : (b->z - a->z);
}
}   // namespace f4m_141b3d040

// 1.10.163: 0x141b3d0c0
namespace f4m_141b3d0c0 {
struct PointCoordinates
{
    float x;
    float y;
    float z;
};

struct GridCoordinates
{
    int32_t x;
    int32_t y;
    int32_t z;
};

struct GridRegion
{
    uint8_t regionHeader[0x6c];
    GridCoordinates lower;
    GridCoordinates upper;
};

inline float SquaredEndpointDistances(float coordinate, int32_t lower, int32_t upper)
{
    float lowerDistance = static_cast<float>(lower) - coordinate;
    float upperDistance = coordinate - static_cast<float>(upper);
    return upperDistance * upperDistance + lowerDistance * lowerDistance;
}

void FUN_141b3d0c0(const GridRegion* region, PointCoordinates* distances, const PointCoordinates* point)
{
    distances->x = SquaredEndpointDistances(point->x, region->lower.x, region->upper.x);
    distances->y = SquaredEndpointDistances(point->y, region->lower.y, region->upper.y);
    distances->z = SquaredEndpointDistances(point->z, region->lower.z, region->upper.z);
}
}   // namespace f4m_141b3d0c0

// 1.10.163: 0x141b3d150
namespace f4m_141b3d150 {
struct Vec3_141b3d150 { float x, y, z; };

struct Point_141b3d150
{
    char pad00[0x10];
    float x, y, z;      // 0x10

    void FUN_141b3d150(Vec3_141b3d150* out, const Vec3_141b3d150* other, const Vec3_141b3d150* limit);
};

void Point_141b3d150::FUN_141b3d150(Vec3_141b3d150* out, const Vec3_141b3d150* other, const Vec3_141b3d150* limit)
{
    float dx = x - other->x;
    if (dx > limit->x)
        dx = limit->x;
    else if (dx < -limit->x)
        dx = -limit->x;
    out->x = x - dx;

    float dy = y - other->y;
    if (dy > limit->y)
        dy = limit->y;
    else if (dy < -limit->y)
        dy = -limit->y;
    out->y = y - dy;

    float dz = z - other->z;
    if (dz > limit->z)
        dz = limit->z;
    else if (dz < -limit->z)
        dz = -limit->z;
    out->z = z - dz;
}
}   // namespace f4m_141b3d150

// 1.10.163: 0x141b3d1e0
namespace f4m_141b3d1e0 {
// Reasoned: bit 0 of the flags as 0 or 1.
int32_t FUN_141b3d1e0(uint8_t flags)
{
    int32_t result = 0;
    if (flags & 1)
        result = 1;
    return result;
}
}   // namespace f4m_141b3d1e0

// 1.10.163: 0x141b3d1f0
namespace f4m_141b3d1f0 {
struct Point_141b3d1f0 {
    float x;
    float y;
    float z;
};

// src: reasoned; 1 when every coordinate of a is greater than b's. Name unknown.
int FUN_141b3d1f0(const Point_141b3d1f0* a, const Point_141b3d1f0* b)
{
    int result = 0;
    if (a->x > b->x && a->y > b->y && a->z > b->z) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_141b3d1f0

// 1.10.163: 0x141b3d220
namespace f4m_141b3d220 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x6c];
	unsigned __int64 u6c;
	unsigned __int64 u74;
	unsigned __int64 u7c;
	unsigned __int64 u84;
	unsigned int u8c;
	char pad90[0x2];
	unsigned short u92;
};
#pragma pack(pop)

void FUN_141b3d220(Object* apThis)
{
	apThis->u92 = 0;
	apThis->u6c = 0;
	apThis->u74 = 0;
	apThis->u7c = 0;
	apThis->u84 = 0;
	apThis->u8c = 0;
}
}   // namespace f4m_141b3d220

// 1.10.163: 0x141b3d250
namespace f4m_141b3d250 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void FUN_141b3d250(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace f4m_141b3d250

// 1.10.163: 0x141b3d270
namespace f4m_141b3d270 {
// Integer 3D point.
struct IntPoint
{
    int x;
    int y;
    int z;
};

// Running bounds and sum of the points added so far.
struct PointAccumulator
{
    uint8_t header[0x6c];
    IntPoint maximum;  // 0x6c
    IntPoint minimum;  // 0x78
    IntPoint sum;      // 0x84
    uint8_t pad90[2];
    uint16_t count;    // 0x92

    void FUN_141b3d270(int16_t x, int16_t y, int16_t z);
};

// Adds a point: updates the count, the sum and the bounding box.
void PointAccumulator::FUN_141b3d270(int16_t x, int16_t y, int16_t z)
{
    ++count;
    sum.x += x;
    sum.y += y;
    sum.z += z;
    if (count == 1)
    {
        maximum.x = x;
        maximum.y = y;
        maximum.z = z;
        minimum.x = x;
        minimum.y = y;
        minimum.z = z;
    }
    else
    {
        if (maximum.x < x)
            maximum.x = x;
        if (minimum.x > x)
            minimum.x = x;
        if (maximum.y < y)
            maximum.y = y;
        if (minimum.y > y)
            minimum.y = y;
        if (maximum.z < z)
            maximum.z = z;
        if (minimum.z > z)
            minimum.z = z;
    }
}
}   // namespace f4m_141b3d270

// 1.10.163: 0x141b3d360
namespace f4m_141b3d360 {
// A packed integer segment: start point, end point and the number of steps between them.
struct PackedSegment_141b3d360
{
    int16_t sStartX;
    int16_t sStartY;
    int16_t sStartZ;
    int16_t sEndX;
    int16_t sEndY;
    int16_t sEndZ;
    int16_t sSteps;
    int16_t sCount;
};

// Per-step stepping parameters derived from a packed segment.
struct SegmentStepper_141b3d360
{
    uint32_t uiActive;
    float fStepX;
    float fStepY;
    float fStepZ;
    float fStartX;
    float fStartY;
    float fStartZ;
    uint32_t uiValid;
    uint8_t pad20[0x30];
    float fRangeX;
    float fRangeY;
    float fRangeZ;
    float fSpreadX;
    float fSpreadY;
    float fSpreadZ;
    float fWeight;
    uint8_t pad6c[0x24];
    uint16_t usLifetime;
};


// Absolute distance per step along one axis.
inline float StepLength(int32_t iDelta, int32_t iSteps)
{
    float fDistance = static_cast<float>(iDelta);
    fDistance = fDistance < 0.0f ? -fDistance : fDistance;
    return fDistance / static_cast<float>(iSteps);
}
// src: reasoned name unknown; kept as the placeholder.
void FUN_141b3d360(SegmentStepper_141b3d360* apStepper, const PackedSegment_141b3d360* apSegment)
{
    if (apSegment->sSteps == 0 || apSegment->sCount == 0)
    {
        return;
    }

    apStepper->uiValid = 1;
    apStepper->fStartX = static_cast<float>(apSegment->sStartX);
    apStepper->fStartY = static_cast<float>(apSegment->sStartY);
    apStepper->fStartZ = static_cast<float>(apSegment->sStartZ);
    apStepper->fStepX = StepLength(apSegment->sEndX - apSegment->sStartX, apSegment->sSteps);
    apStepper->fStepY = StepLength(apSegment->sEndY - apSegment->sStartY, apSegment->sSteps);
    apStepper->fStepZ = StepLength(apSegment->sEndZ - apSegment->sStartZ, apSegment->sSteps);
    apStepper->fWeight = 1.0f;
    apStepper->uiActive = 1;
    apStepper->usLifetime = 250;
    apStepper->fRangeX = apStepper->fStepX * 6.0f;
    apStepper->fRangeY = apStepper->fStepY * 6.0f;
    apStepper->fRangeZ = apStepper->fStepZ * 6.0f;
    apStepper->fSpreadX = apStepper->fStepX * apStepper->fStepX;
    apStepper->fSpreadX += apStepper->fSpreadX;
    apStepper->fSpreadY = apStepper->fStepY * apStepper->fStepY;
    apStepper->fSpreadY += apStepper->fSpreadY;
    apStepper->fSpreadZ = apStepper->fStepZ * apStepper->fStepZ;
    apStepper->fSpreadZ += apStepper->fSpreadZ;
}
}   // namespace f4m_141b3d360

// 1.10.163: 0x141b3d4b0
namespace f4m_141b3d4b0 {
// src: PDB 1.10.155 (type and member names)
struct GyroValF
{
    float fX;
    float fY;
    float fZ;
};

// src: PDB 1.10.155 (type and member names)
struct GyroBiasEstimatePrm
{
    int32_t iEnabled;                    // 0x00
    uint32_t unk04;                      // 0x04
    uint64_t unk08;                      // 0x08
    GyroValF kCurrent;                   // 0x10
    uint8_t ucFlags;                     // 0x1c
    uint8_t unk1D;                       // 0x1d
    uint16_t unk1E;                      // 0x1e
    uint64_t unk20;                      // 0x20
    uint64_t unk28;                      // 0x28
    uint64_t unk30;                      // 0x30
    uint64_t unk38;                      // 0x38
    uint64_t unk40;                      // 0x40
    uint64_t unk48;                      // 0x48
    float fMaxStep[3];                   // 0x50
    float fVarianceLimit[3];             // 0x5c
    uint32_t unk68;                      // 0x68
    int32_t iMaxSamples[3];              // 0x6c
    int32_t iMinSamples[3];              // 0x78
    int32_t iSums[3];                    // 0x84
    uint16_t usTargetCount;              // 0x90
    uint16_t usSampleCount;              // 0x92
};

// @f4-second-body 0x141b3d270
static void FUN_141b3d270(GyroBiasEstimatePrm* apPrm, short asX, short asY, short asZ)
{
    apPrm->usSampleCount++;
    apPrm->iSums[0] += asX;
    apPrm->iSums[1] += asY;
    apPrm->iSums[2] += asZ;
    if (apPrm->usSampleCount == 1)
    {
        apPrm->iMaxSamples[0] = asX;
        apPrm->iMaxSamples[1] = asY;
        apPrm->iMaxSamples[2] = asZ;
        apPrm->iMinSamples[0] = asX;
        apPrm->iMinSamples[1] = asY;
        apPrm->iMinSamples[2] = asZ;
    }
    else
    {
        if (apPrm->iMaxSamples[0] < asX)
            apPrm->iMaxSamples[0] = asX;
        if (apPrm->iMinSamples[0] > asX)
            apPrm->iMinSamples[0] = asX;
        if (apPrm->iMaxSamples[1] < asY)
            apPrm->iMaxSamples[1] = asY;
        if (apPrm->iMinSamples[1] > asY)
            apPrm->iMinSamples[1] = asY;
        if (apPrm->iMaxSamples[2] < asZ)
            apPrm->iMaxSamples[2] = asZ;
        if (apPrm->iMinSamples[2] > asZ)
            apPrm->iMinSamples[2] = asZ;
    }
}

// @f4-second-body 0x141b3d040
static void FUN_141b3d040(GyroBiasEstimatePrm* apPrm, GyroValF* apSource, GyroValF* apDelta)
{
    apDelta->fX = apPrm->kCurrent.fX > apSource->fX ? -(apPrm->kCurrent.fX - apSource->fX) : apSource->fX - apPrm->kCurrent.fX;
    apDelta->fY = apPrm->kCurrent.fY > apSource->fY ? -(apPrm->kCurrent.fY - apSource->fY) : apSource->fY - apPrm->kCurrent.fY;
    apDelta->fZ = apPrm->kCurrent.fZ > apSource->fZ ? -(apPrm->kCurrent.fZ - apSource->fZ) : apSource->fZ - apPrm->kCurrent.fZ;
}

// Folds one full window of gyro samples into the bias estimate; true when the estimate was updated.
// src: PDB 1.10.155 0x141b3d4b0
int gbeUpdate(GyroBiasEstimatePrm* apPrm, short asX, short asY, short asZ, GyroValF* apUpdated, GyroValF* apDelta)
{
    int iResult = 0;
    if (apPrm->iEnabled == 0)
        return 0;

    FUN_141b3d270(apPrm, asX, asY, asZ);
    if (apPrm->usSampleCount == apPrm->usTargetCount)
    {
        unsigned int uiCount = apPrm->usTargetCount; // Q14: converted per division, a float local for the count compiles differently
        float fCenter[3]; // mean of the samples, per axis
        // spread of the samples around their mean, per axis
        float fVariance[3]; // Q14: kept as an array, as three locals the variances fold into the condition
        fCenter[0] = apPrm->iSums[0] / (float)uiCount;
        fCenter[1] = apPrm->iSums[1] / (float)uiCount;
        fCenter[2] = apPrm->iSums[2] / (float)uiCount;
        for (int iAxis = 0; iAxis < 3; iAxis++)
        {
            // squared distance from the mean up to the highest sample, then down to the lowest one;
            // Q14: added in two statements, as one expression the compiler orders them differently
            fVariance[iAxis] = (apPrm->iMaxSamples[iAxis] - fCenter[iAxis]) * (apPrm->iMaxSamples[iAxis] - fCenter[iAxis]);
            fVariance[iAxis] += (fCenter[iAxis] - apPrm->iMinSamples[iAxis]) * (fCenter[iAxis] - apPrm->iMinSamples[iAxis]);
        }

        if (fVariance[0] < apPrm->fVarianceLimit[0] && fVariance[1] < apPrm->fVarianceLimit[1]
            && fVariance[2] < apPrm->fVarianceLimit[2] && (apPrm->ucFlags & 1))
        {
            float fDeltaX = apPrm->kCurrent.fX - fCenter[0];
            if (fDeltaX > apPrm->fMaxStep[0])
                fDeltaX = apPrm->fMaxStep[0];
            else if (fDeltaX < -apPrm->fMaxStep[0])
                fDeltaX = -apPrm->fMaxStep[0];
            apUpdated->fX = apPrm->kCurrent.fX - fDeltaX;

            float fDeltaY = apPrm->kCurrent.fY - fCenter[1];
            if (fDeltaY > apPrm->fMaxStep[1])
                fDeltaY = apPrm->fMaxStep[1];
            else if (fDeltaY < -apPrm->fMaxStep[1])
                fDeltaY = -apPrm->fMaxStep[1];
            apUpdated->fY = apPrm->kCurrent.fY - fDeltaY;

            float fDeltaZ = apPrm->kCurrent.fZ - fCenter[2];
            if (fDeltaZ > apPrm->fMaxStep[2])
                fDeltaZ = apPrm->fMaxStep[2];
            else if (fDeltaZ < -apPrm->fMaxStep[2])
                fDeltaZ = -apPrm->fMaxStep[2];
            apUpdated->fZ = apPrm->kCurrent.fZ - fDeltaZ;

            FUN_141b3d040(apPrm, apUpdated, apDelta);
            apPrm->kCurrent = *apUpdated;
            iResult = 1;
        }

        apPrm->usSampleCount = 0;
        memset(apPrm->iMaxSamples, 0, sizeof(apPrm->iMaxSamples));
        memset(apPrm->iMinSamples, 0, sizeof(apPrm->iMinSamples));
        memset(apPrm->iSums, 0, sizeof(apPrm->iSums));
    }
    return iResult;
}
}   // namespace f4m_141b3d4b0
