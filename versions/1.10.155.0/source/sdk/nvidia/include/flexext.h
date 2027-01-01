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
    FlexExtSmoothTimeStepper(float maxDt);
    void Push(float dt);
    float Pull() const;
    static const int mMaxSamples;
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
