#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hclAction;
class hclBuffer;
class hclCollidable;
class hclConstraintSet;
class hclSimClothInstance;
class hclSimClothPose;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclSimClothData : public hkReferencedObject {
public:
    struct LandscapeCollisionData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        LandscapeCollisionData(hkFinishLoadedObjectFlag);
        LandscapeCollisionData();
        static const hkInternalClassMember Members[0];
        float m_landscapeRadius;  // 0x0
        hkBool m_enableStuckParticleDetection;  // 0x4
        float m_stuckParticlesStretchFactorSq;  // 0x8
        hkBool m_pinchDetectionEnabled;  // 0xc
        signed char m_pinchDetectionPriority;  // 0xd
        float m_pinchDetectionRadius;  // 0x10
    };
    struct OverridableSimulationInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        OverridableSimulationInfo(hkFinishLoadedObjectFlag);
        OverridableSimulationInfo();
        static const hkInternalClassMember Members[0];
        hkVector4f m_gravity;  // 0x0
        float m_globalDampingPerSecond;  // 0x10
        float m_collisionTolerance;  // 0x14
        unsigned int m_subSteps;  // 0x18
        hkBool m_pinchDetectionEnabled;  // 0x1c
        hkBool m_landscapeCollisionEnabled;  // 0x1d
        hkBool m_transferMotionEnabled;  // 0x1e
    };
    struct ParticleData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        ParticleData(hkFinishLoadedObjectFlag);
        ParticleData();
        void setMass(float);
        static const hkInternalClassMember Members[0];
        float m_mass;  // 0x0
        float m_invMass;  // 0x4
        float m_radius;  // 0x8
        float m_friction;  // 0xc
    };
    struct CollidableTransformMap {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        CollidableTransformMap(hkFinishLoadedObjectFlag);
        CollidableTransformMap();
        static const hkInternalClassMember Members[0];
        int m_transformSetIndex;  // 0x0
        hkArray<unsigned int, hkContainerHeapAllocator> m_transformIndices;  // 0x8
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;  // 0x18
    };
    struct CollidablePinchingData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkBool m_pinchDetectionEnabled;  // 0x0
        signed char m_pinchDetectionPriority;  // 0x1
        float m_pinchDetectionRadius;  // 0x4
    };
    struct TransferMotionData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        TransferMotionData(hkFinishLoadedObjectFlag);
        TransferMotionData();
        static const hkInternalClassMember Members[0];
        unsigned int m_transformSetIndex;  // 0x0
        unsigned int m_transformIndex;  // 0x4
        hkBool m_transferTranslationMotion;  // 0x8
        float m_minTranslationSpeed;  // 0xc
        float m_maxTranslationSpeed;  // 0x10
        float m_minTranslationBlend;  // 0x14
        float m_maxTranslationBlend;  // 0x18
        hkBool m_transferRotationMotion;  // 0x1c
        float m_minRotationSpeed;  // 0x20
        float m_maxRotationSpeed;  // 0x24
        float m_minRotationBlend;  // 0x28
        float m_maxRotationBlend;  // 0x2c
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclSimClothData(hkFinishLoadedObjectFlag);
    hclSimClothData(const char *, int);
    virtual ~hclSimClothData();
    void addConstraintSet(const hclConstraintSet *);
    int getNumConstraintSets() const;
    const hclConstraintSet * getConstraintSet(int) const;
    int getNumberOfParticles() const;
    void addPose(const hclSimClothPose *);
    int getNumPoses() const;
    const hclSimClothPose * getPose(int) const;
    void addAction(const hclAction *);
    void removeAction(const hclAction *);
    void addPerInstanceCollidable(const hclCollidable *, const hkArray<unsigned short, hkContainerHeapAllocator> &, hkBool, signed char, float);
    void addPerInstanceCollidable(const hclCollidable *, hkBool, signed char, float);
    void removePerInstanceCollidable(const hclCollidable *);
    void enableLandscapeCollision(hclSimClothData::LandscapeCollisionData &, const hkArray<unsigned short, hkContainerHeapAllocator> &);
    void enableLandscapeCollision(hclSimClothData::LandscapeCollisionData &);
    void disableLandscapeCollision();
    hclSimClothInstance * createInstance(const hkTransformf &) const;
    hclBuffer * createPoseBuffer(unsigned int) const;
    void enableTransferMotion(hclSimClothData::TransferMotionData &);
    void disableTransferMotion();
    static const hkInternalClassMember Members[0];
    hclSimClothData::OverridableSimulationInfo m_simulationInfo;  // 0x10
    hkStringPtr m_name;  // 0x30
    hkArray<hclSimClothData::ParticleData, hkContainerHeapAllocator> m_particleDatas;  // 0x38
    hkArray<unsigned short, hkContainerHeapAllocator> m_fixedParticles;  // 0x48
    hkArray<unsigned short, hkContainerHeapAllocator> m_triangleIndices;  // 0x58
    hkArray<unsigned char, hkContainerHeapAllocator> m_triangleFlips;  // 0x68
    float m_totalMass;  // 0x78
    hclSimClothData::CollidableTransformMap m_collidableTransformMap;  // 0x80
    hkArray<const hclCollidable *, hkContainerHeapAllocator> m_perInstanceCollidables;  // 0xa8
    hkArray<const hclConstraintSet *, hkContainerHeapAllocator> m_staticConstraintSets;  // 0xb8
    hkArray<const hclConstraintSet *, hkContainerHeapAllocator> m_antiPinchConstraintSets;  // 0xc8
    hkArray<const hclSimClothPose *, hkContainerHeapAllocator> m_simClothPoses;  // 0xd8
    hkArray<const hclAction *, hkContainerHeapAllocator> m_actions;  // 0xe8
    hkArray<unsigned int, hkContainerHeapAllocator> m_staticCollisionMasks;  // 0xf8
    hkArray<hkBool, hkContainerHeapAllocator> m_perParticlePinchDetectionEnabledFlags;  // 0x108
    hkArray<hclSimClothData::CollidablePinchingData, hkContainerHeapAllocator> m_collidablePinchingDatas;  // 0x118
    unsigned short m_minPinchedParticleIndex;  // 0x128
    unsigned short m_maxPinchedParticleIndex;  // 0x12a
    unsigned int m_maxCollisionPairs;  // 0x12c
    float m_maxParticleRadius;  // 0x130
    hclSimClothData::LandscapeCollisionData m_landscapeCollisionData;  // 0x134
    unsigned int m_numLandscapeCollidableParticles;  // 0x148
    hkBool m_doNormals;  // 0x14c
    hclSimClothData::TransferMotionData m_transferMotionData;  // 0x150
};
