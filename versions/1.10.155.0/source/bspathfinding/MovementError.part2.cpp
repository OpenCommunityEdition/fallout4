#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <emmintrin.h>

// @f4 0x14256aca0
// MovementErrorTracker::AddNewFrameInternal   movementerror.cpp:126
namespace f4m_14256acb0 {
struct MovementErrorFrame {
    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

class MovementErrorTracker {
public:
    MovementErrorFrame* Frames;
    uint8_t pad[0x10];
    float fTimeWindow;
    float fTotalTime;
    float fTotalError;
    float fTotalErrorXY;
    float fTotalPredictedDisplacement;
    float fTotalActualDisplacement;
    uint16_t ErrorBufferSize;
    uint16_t ErrorFrameCurrentIndex;
    bool Buffering;

private:
    void AddNewFrameInternal(MovementErrorFrame& aNewFrame);
};

uint32_t BSTArray_Add(MovementErrorTracker* array, const MovementErrorFrame& frame);

// src: PC_PDB_2019 0x14256acb0
void MovementErrorTracker::AddNewFrameInternal(MovementErrorFrame& aNewFrame)
{
    ++ErrorFrameCurrentIndex;
    if (ErrorFrameCurrentIndex >= ErrorBufferSize) {
        Buffering = true;
        ErrorFrameCurrentIndex = 0;
    }
    if (Buffering)
    {
        MovementErrorFrame& removed = Frames[ErrorFrameCurrentIndex];

        fTotalTime -= removed.fFrameDelta;

        float dx = removed.PredictedLocation.x - removed.ActualLocation.x;
        float dy = removed.PredictedLocation.y - removed.ActualLocation.y;
        float dz = removed.PredictedLocation.z - removed.ActualLocation.z;
        float dist2 = dx * dx;
        dist2 += dy * dy;
        dist2 += dz * dz;
        fTotalError -= sqrtf(dist2);

        float ex = removed.PredictedLocation.x - removed.ActualLocation.x;
        float ey = removed.PredictedLocation.y - removed.ActualLocation.y;
        fTotalErrorXY -= sqrtf(ex * ex + ey * ey);

        float px = removed.PredictedDisplacement.x;
        float py = removed.PredictedDisplacement.y;
        float pz = removed.PredictedDisplacement.z;
        float pred2 = px * px;
        pred2 += py * py;
        pred2 += pz * pz;
        fTotalPredictedDisplacement -= sqrtf(pred2);

        float ay2 = removed.ActualDisplacement.y * removed.ActualDisplacement.y;
        float act2 = removed.ActualDisplacement.x * removed.ActualDisplacement.x;
        act2 += ay2;
        act2 += removed.ActualDisplacement.z * removed.ActualDisplacement.z;
        fTotalActualDisplacement -= sqrtf(act2);

        removed = aNewFrame;
    }
    else
    {
        BSTArray_Add(this, aNewFrame);
    }
}
}   // namespace f4m_14256acb0

// @f4 0x14256b920
// MovementErrorFrame::GetErrorAmount   movementerror.h:180
namespace f4m_14256b930 {
struct Vec3
{
    float x, y, z;
};

struct Seg
{
    Vec3 a;
    Vec3 b;
};

float MovementErrorFrame_GetErrorAmount(Seg *self)
{
    Vec3 a = self->a;
    Vec3 b = self->b;

    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;

    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;
    return sqrtf(sum);
}
}   // namespace f4m_14256b930

// @f4 0x14256b960
// MovementErrorFrame::GetErrorAmountXY   movementerror.h:188
namespace f4m_14256b970 {

struct NiPoint2
{
    float x, y;
    float Dot(const NiPoint2& rhs) const { return x * rhs.x + y * rhs.y; }
    float Length() const { return sqrtf(Dot(*this)); }
    NiPoint2 operator-(const NiPoint2& rhs) const { NiPoint2 difference = {x - rhs.x, y - rhs.y}; return difference; }
};
struct NiPoint3
{
    float x, y, z;
    NiPoint2 XY() const { NiPoint2 point = {x, y}; return point; }
};

struct MovementErrorFrame
{
    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;

    float GetErrorAmountXY() const;
};

// src: PC_PDB_2019 0x14256b970
float MovementErrorFrame::GetErrorAmountXY() const
{
    return (PredictedLocation.XY() - ActualLocation.XY()).Length();
}

}   // namespace f4m_14256b970
