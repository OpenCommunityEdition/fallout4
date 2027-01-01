#pragma once
#include "bshavok/bhkallocator.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/source/animation/physicsbridge/penetration/hkanpragdollpenetrationdetector.h"

class BSTArrayHeapAllocator;
class INISettingCollection;
class NiAVObject;
class bhkRagdollSystem;
class hkBool;
class hkVector4f;
class hknpBSWorld;
template <class T> class SettingT;

class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted {
public:
    struct ConstrainedSystem {
        ConstrainedSystem();
        ~ConstrainedSystem();
        void ClearRagdollBodyCollideFlags();
        NiAVObject *pRoot3d;
        NiPointer<bhkRagdollSystem> spRagdollSystem;
        hkaNpRagdollPenetrationDetector *pDetectionUtil;
        hkaNpRagdollPenetrationDetector::Output PenetratedBones;
        bool bPenetrating;
    };
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkRagdollPenetrationUtil();
    virtual ~bhkRagdollPenetrationUtil();
    bool Initialize(NiAVObject *apRoot, int aiGroup);
    void Update();
    void ResetSystems();
    virtual hkBool castRay(const hkVector4f &arFromWS, const hkVector4f &arToWS, hkVector4f &arHitPointWS, hkVector4f &arHitNormalWS);
    void Clear();
    bool QInitializeOnNextUpdate() const { return bAttemptToInitializeNextUpdate; }
    void RequestInitializeOnNextUpdate() { bAttemptToInitializeNextUpdate = true; }
protected:
    static SettingT<INISettingCollection> fDesiredVel;
    static SettingT<INISettingCollection> fImpulseLimit;
    static SettingT<INISettingCollection> fDetectionUpdateTimeSec;
    BSTArray<ConstrainedSystem *, BSTArrayHeapAllocator> ActiveSystems;
    const hknpBSWorld *pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};
