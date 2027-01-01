#pragma once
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
        NiAVObject * pRoot3d;  // 0x0
        NiPointer<bhkRagdollSystem> spRagdollSystem;  // 0x8
        hkaNpRagdollPenetrationDetector * pDetectionUtil;  // 0x10
        hkaNpRagdollPenetrationDetector::Output PenetratedBones;  // 0x18
        bool bPenetrating;  // 0x28
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    bhkRagdollPenetrationUtil();
    virtual ~bhkRagdollPenetrationUtil();
    bool Initialize(NiAVObject * apRoot, int aiGroup);
    void Update();
    void ResetSystems();
    virtual hkBool castRay(const hkVector4f & arFromWS, const hkVector4f & arToWS, hkVector4f & arHitPointWS, hkVector4f & arHitNormalWS);
    void Clear();
    bool QInitializeOnNextUpdate() const;
    void RequestInitializeOnNextUpdate();
protected:
    static SettingT<INISettingCollection> fDesiredVel;
    static SettingT<INISettingCollection> fImpulseLimit;
    static SettingT<INISettingCollection> fDetectionUpdateTimeSec;
    BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator> ActiveSystems;  // 0x10
    const hknpBSWorld * pWorld;  // 0x28
    BSPrecisionTimer DetectionTimer;  // 0x30
    int iGroup;  // 0x40
    unsigned int uiInitAttempts;  // 0x44
    bool bAttemptToInitializeNextUpdate;  // 0x48
};
