#pragma once

struct FlexCallback;
struct FlexCallbackData;
struct FlexSDF;
struct FlexTriangleMesh;

enum FlexRelaxationMode {
    eFlexRelaxationGlobal,
    eFlexRelaxationLocal,
};

struct FlexParams {
    int mNumIterations;  // 0x0
    float mGravity[3];  // 0x4
    float mRadius;  // 0x10
    float mSolidRestDistance;  // 0x14
    float mFluidRestDistance;  // 0x18
    float mDynamicFriction;  // 0x1c
    float mStaticFriction;  // 0x20
    float mParticleFriction;  // 0x24
    float mRestitution;  // 0x28
    float mAdhesion;  // 0x2c
    float mSleepThreshold;  // 0x30
    float mMaxSpeed;  // 0x34
    float mShockPropagation;  // 0x38
    float mDissipation;  // 0x3c
    float mDamping;  // 0x40
    float mInertiaBias;  // 0x44
    float mWind[3];  // 0x48
    float mDrag;  // 0x54
    float mLift;  // 0x58
    bool mFluid;  // 0x5c
    float mCohesion;  // 0x60
    float mSurfaceTension;  // 0x64
    float mViscosity;  // 0x68
    float mVorticityConfinement;  // 0x6c
    float mAnisotropyScale;  // 0x70
    float mAnisotropyMin;  // 0x74
    float mAnisotropyMax;  // 0x78
    float mSmoothing;  // 0x7c
    float mSolidPressure;  // 0x80
    float mFreeSurfaceDrag;  // 0x84
    float mBuoyancy;  // 0x88
    float mDiffuseThreshold;  // 0x8c
    float mDiffuseBuoyancy;  // 0x90
    float mDiffuseDrag;  // 0x94
    int mDiffuseBallistic;  // 0x98
    float mDiffuseSortAxis[3];  // 0x9c
    float mPlasticThreshold;  // 0xa8
    float mPlasticCreep;  // 0xac
    float mCollisionDistance;  // 0xb0
    float mParticleCollisionMargin;  // 0xb4
    float mShapeCollisionMargin;  // 0xb8
    float mPlanes[8][4];  // 0xbc
    int mNumPlanes;  // 0x13c
    FlexRelaxationMode mRelaxationMode;  // 0x140
    float mRelaxationFactor;  // 0x144
};

enum FlexPhase {
    eFlexPhaseGroupMask = 0xffffff,
    eFlexPhaseSelfCollide,
    eFlexPhaseSelfCollideFilter = 0x2000000,
    eFlexPhaseFluid = 0x4000000,
};

struct FlexTimers {
    float mPredict;  // 0x0
    float mCreateCellIndices;  // 0x4
    float mSortCellIndices;  // 0x8
    float mCreateGrid;  // 0xc
    float mReorder;  // 0x10
    float mCollideParticles;  // 0x14
    float mCollideShapes;  // 0x18
    float mCollideTriangles;  // 0x1c
    float mCollideFields;  // 0x20
    float mCalculateDensity;  // 0x24
    float mSolveDensities;  // 0x28
    float mSolveVelocities;  // 0x2c
    float mSolveShapes;  // 0x30
    float mSolveSprings;  // 0x34
    float mSolveContacts;  // 0x38
    float mSolveInflatables;  // 0x3c
    float mCalculateAnisotropy;  // 0x40
    float mUpdateDiffuse;  // 0x44
    float mUpdateTriangles;  // 0x48
    float mUpdateNormals;  // 0x4c
    float mFinalize;  // 0x50
    float mUpdateBounds;  // 0x54
    float mTotal;  // 0x58
};

enum FlexError {
    eFlexErrorNone,
    eFlexErrorWrongVersion,
    eFlexErrorInsufficientGPU,
    eFlexErrorDriverFailure,
};

enum FlexMemory {
    eFlexMemoryHost,
    eFlexMemoryDevice,
    eFlexMemoryHostAsync,
    eFlexMemoryDeviceAsync,
};

struct FlexCollisionSphere {
    float mRadius;  // 0x0
};

struct FlexCollisionCapsule {
    float mRadius;  // 0x0
    float mHalfHeight;  // 0x4
};

struct FlexCollisionPlane {
    float mPlane[4];  // 0x0
};

struct FlexCollisionTriangleMesh {
    FlexTriangleMesh * mMesh;  // 0x0
    float mScale;  // 0x8
};

struct FlexCollisionSDF {
    FlexSDF * mField;  // 0x0
    float mScale;  // 0x8
};

union FlexCollisionGeometry {
    union {
        FlexCollisionSphere mSphere;  // 0x0
        FlexCollisionCapsule mCapsule;  // 0x0
        FlexCollisionPlane mPlane;  // 0x0
        FlexCollisionTriangleMesh mTriMesh;  // 0x0
        FlexCollisionSDF mSDF;  // 0x0
    };
};

enum FlexCollisionShapeType {
    eFlexShapeSphere,
    eFlexShapeCapsule,
    eFlexShapeConvexMesh,
    eFlexShapeTriangleMesh,
    eFlexShapeSDF,
};

enum FlexCollisionShapeFlags {
    eFlexShapeFlagTypeMask = 7,
    eFlexShapeFlagDynamic,
    eFlexShapeFlagReserved = -256,
};

struct FlexCallbackData {
    float * mPositions;  // 0x0
    float * mVelocities;  // 0x8
    int mNumActive;  // 0x10
    int * mActiveIndices;  // 0x18
};

struct FlexCallback {
    void (*mFunction)(FlexCallback *);  // 0x0
    FlexCallbackData * mSolverData;  // 0x8
    void * mUserData;  // 0x10
    int mNumBytesInAnswer;  // 0x18
    void * mHostAnswer;  // 0x20
    void * mDeviceAnswer;  // 0x28
};

inline int flexMakePhase(int group, int flags) {
    return (group & eFlexPhaseGroupMask) | flags;
}

inline int flexMakeShapeFlags(FlexCollisionShapeType type, bool dynamic) {
    return type | (dynamic ? eFlexShapeFlagDynamic : 0);
}
