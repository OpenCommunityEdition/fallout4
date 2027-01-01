#pragma once
#include "sdk/sdkenums.h"

struct FlexExtAsset {
    float * mParticles;  // 0x0
    int mNumParticles;  // 0x8
    int * mSpringIndices;  // 0x10
    float * mSpringCoefficients;  // 0x18
    float * mSpringRestLengths;  // 0x20
    int mNumSprings;  // 0x28
    int * mShapeIndices;  // 0x30
    int mNumShapeIndices;  // 0x38
    int * mShapeOffsets;  // 0x40
    float * mShapeCoefficients;  // 0x48
    float * mShapeCenters;  // 0x50
    int mNumShapes;  // 0x58
    int * mTriangleIndices;  // 0x60
    int mNumTriangles;  // 0x68
    bool mInflatable;  // 0x6c
    float mInflatableVolume;  // 0x70
    float mInflatablePressure;  // 0x74
    float mInflatableStiffness;  // 0x78
};

struct FlexExtForceField {
    float mPosition[3];  // 0x0
    float mRadius;  // 0xc
    float mStrengthMin;  // 0x10
    float mStrengthMax;  // 0x14
    float mBias[3];  // 0x18
    FlexForceExtMode mMode;  // 0x24
    bool mLinearFalloff;  // 0x28
};

struct FlexExtSmoothTimeStepper {
    FlexExtSmoothTimeStepper(float maxDt) : mCount(0), mMaxDt(maxDt) {}

    void Push(float dt) {
        int index = mCount % mMaxSamples;
        mData[index] = Min(dt, mMaxDt);
        ++mCount;
    }

    // The average of the last frames.
    float Pull() const {
        int count = mCount < mMaxSamples ? mCount : mMaxSamples;
        if (count == 0)
            return 0.0f;
        float sum = 0.0f;
        for (int i = 0; i < count; ++i)
            sum += mData[i];
        return sum / count;
    }

    static float Min(float a, float b) { return a < b ? a : b; }

    static const int mMaxSamples = 128;
    float mData[128];  // 0x0
    int mCount;  // 0x200
    float mMaxDt;  // 0x204
};

struct FlexExtFixedTimeStepper {
    void Push(float);
    int Pull();
    float mAvailableTime;  // 0x0
    float mFixedDt;  // 0x4
    float mMaxDt;  // 0x8
    int mMaxSubsteps;  // 0xc
};
