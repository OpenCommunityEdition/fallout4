#pragma once
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkcollisionquery.h"
#include "bsmain/bsspring.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

class NiPoint2;
class NiPoint3;
class hknpSphereShape;

class CameraCollisionRigImpl {
public:
    enum SAMPLE_STATE {
        SAMPLES_INVALID,
        SAMPLES_PENDING,
        SAMPLES_READY,
    };
    CameraCollisionRigImpl();
    ~CameraCollisionRigImpl();
    void Reset();
    float CalculateSampleYawOffset(unsigned int auiColumn);
    float CalculateSamplePitchOffset(unsigned int auiRow);
    void SamplePoints(const NiPoint3 & arFrom, const NiPoint3 & arTo);
    NiPoint2 CalculateAdjustment();
    void SetCollisionGroup(unsigned int auiGroup);
private:
    void ProcessSamples();
    static const unsigned int uiSampleRows;
    static const unsigned int uiSampleCols;
    static const float fRowSpreadRad;
    static const float fColSpreadRad;
    static const float fStartRowOffsetRad;
    static const float fStartColOffsetRad;
    static const unsigned int uiShapeBufferSize;
    unsigned char QueryShapeBuffer[256];  // 0x0
    bhkCollisionQueryResultHandle SampleQueries[4][5];  // 0x100
    float SampleHitFractions[4][5];  // 0x1a0
    BSSpring::SpringState<NiPoint2> AdjustmentSpring;  // 0x1f0
    CFilter QueryFilter;  // 0x204
    hknpSphereShape * pQueryShape;  // 0x208
    float fSphereRadius;  // 0x210
    CameraCollisionRigImpl::SAMPLE_STATE eSampleState;  // 0x214
};
