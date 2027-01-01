#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkSimdFloat32;
class hkVector4f;
class hkaPose;
class hkaRaycastInterface;
class hkaSkeleton;

class hkaRaycastInterface {
public:
    virtual ~hkaRaycastInterface();
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkaFootPlacementIkSolver : public hkReferencedObject {
public:
    struct Setup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Setup();
        const hkaSkeleton * m_skeleton;  // 0x0
        short m_hipIndex;  // 0x8
        short m_kneeIndex;  // 0xa
        short m_ankleIndex;  // 0xc
        hkVector4f m_kneeAxisLS;  // 0x10
        hkVector4f m_footEndLS;  // 0x20
        hkVector4f m_worldUpDirectionWS;  // 0x30
        hkVector4f m_modelUpDirectionMS;  // 0x40
        float m_originalGroundHeightMS;  // 0x50
        float m_footPlantedAnkleHeightMS;  // 0x54
        float m_footRaisedAnkleHeightMS;  // 0x58
        float m_maxAnkleHeightMS;  // 0x5c
        float m_minAnkleHeightMS;  // 0x60
        float m_cosineMaxKneeAngle;  // 0x64
        float m_cosineMinKneeAngle;  // 0x68
        float m_raycastDistanceUp;  // 0x6c
        float m_raycastDistanceDown;  // 0x70
        bool m_useFootLocking;  // 0x74
    };
    struct Input {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Input();
        hkQsTransformf m_originalAnkleTransformMS;  // 0x0
        hkQsTransformf m_worldFromModel;  // 0x30
        bool m_footPlacementOn;  // 0x60
        hkaRaycastInterface * m_raycastInterface;  // 0x68
        float m_onOffGain;  // 0x70
        float m_groundAscendingGain;  // 0x74
        float m_groundDescendingGain;  // 0x78
        float m_footPlantedGain;  // 0x7c
        float m_footRaisedGain;  // 0x80
        float m_footLockingGain;  // 0x84
        float m_maxKneeAngleDifference;  // 0x88
        unsigned int m_collisionFilterInfo;  // 0x8c
        bool m_useCollisionFilterInfo;  // 0x90
        hkBool m_keepSourceFootEndAboveGround;  // 0x91
    };
    struct Output {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkVector4f m_groundNormal;  // 0x0
        float m_verticalError;  // 0x10
        hkVector4f m_targetProjectedPositionWS;  // 0x20
        bool m_hitSomething;  // 0x30
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaFootPlacementIkSolver(const hkaFootPlacementIkSolver::Setup &);
    void doFootPlacement(const hkaFootPlacementIkSolver::Input &, hkaFootPlacementIkSolver::Output &, hkaPose &);
private:
    bool castFoot(const hkaFootPlacementIkSolver::Input &, const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f &) const;
    bool castRay(const hkaFootPlacementIkSolver::Input &, const hkVector4f &, const hkVector4f &, float &, hkVector4f &) const;
    void calcBlendedGroundHeight(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkaFootPlacementIkSolver::Input &, hkSimdFloat32 &);
    void setFootNotPlanted(const hkVector4f &, const hkSimdFloat32 &, const hkQsTransformf &, const hkVector4f &, hkaFootPlacementIkSolver::Output &, bool &, hkSimdFloat32 &, hkSimdFloat32 &, hkVector4f &, hkVector4f &);
public:
    hkaFootPlacementIkSolver::Setup m_setup;  // 0x10
private:
    float m_currentWeight;  // 0x90
    float m_previousGroundHeightWS;  // 0x94
    hkVector4f m_previousGroundNormalWS;  // 0xa0
    float m_previousVerticalDisplacement;  // 0xb0
    hkBool m_isFootLocked;  // 0xb4
    hkVector4f m_lockedFootPositionInWS;  // 0xc0
    float m_footLockUnlockFactor;  // 0xd0
    hkBool m_firstTime;  // 0xd4
    hkVector4f m_footUnlockingOffset;  // 0xe0
};
