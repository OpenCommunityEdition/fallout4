#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/havokenums.h"
#include "havok/source/cloth/cloth/constraint/collision/hclcontactpointset.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/utilities/constraintstiffness/hclconstraintstiffnessmodelutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hclAction;
class hclBuffer;
class hclCollidable;
class hclCollisionConvexes;
class hclCollisionTriangles;
class hkBool;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;

class hclSimClothInstance : public hkReferencedObject {
public:
    struct ConstraintInstanceData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        int m_constraintSetIndex;  // 0x0
        hkReferencedObject * m_data;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclSimClothInstance(hkFinishLoadedObjectFlag);
    hclSimClothInstance(const hclSimClothData *, const hkTransformf &);
    virtual ~hclSimClothInstance();
    int getNumberOfParticles() const;
    hclBuffer * createCurrentPositionsPlug();
    hclBuffer * createPreviousPositionsPlug();
    hkReferencedObject * getConstraintInstanceData(int) const;
    void addAction(const hclAction *);
    void removeAction(const hclAction *);
    void addWorldCollidable(const hclCollidable *);
    void removeWorldCollidable(const hclCollidable *);
    void updateParticlesAabb();
    void updateAabbs();
    void overrideSimulationInfo(const hclSimClothData::OverridableSimulationInfo &);
    const hclSimClothData::OverridableSimulationInfo & getSimulationInfo() const;
    void resetSimulationInfo();
    hkBool hasOverriddenSimulationInfo() const;
    void enableCollisionAabbsUpdate(bool);
    const hclCollidable * getRuntimeCollidable(int) const;
    const hclCollidable * getRuntimeCollidable(const char *) const;
    int getRuntimeCollidableIndex(const hclCollidable *) const;
    bool isPinchDetectionRequired() const;
    hkReferencedObject * getAntiPinchConstraintInstanceData(int) const;
    void addLandscapeCollision(hclCollisionTriangles *, hclCollisionConvexes *);
    void removeLandscapeCollision();
    hclCollidable * getLandscapePlanes() const;
    bool isLandscapeCollisionEnabled() const;
    int getNumberOfLandscapeCollidableParticles() const;
    const hclSimClothData * m_simClothData;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;  // 0x18
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;  // 0x28
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;  // 0x38
    hkAabb m_particlesAabb;  // 0x50
    hkAabb m_collisionParticlesAabb;  // 0x70
    hkAabb m_landscapeCollisionParticlesAabb;  // 0x90
    hkArray<hclSimClothInstance::ConstraintInstanceData, hkContainerHeapAllocator> m_constraintInstanceDatas;  // 0xb0
    hkArray<hclSimClothInstance::ConstraintInstanceData, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;  // 0xc0
    hkArray<hclCollidable *, hkContainerHeapAllocator> m_instanceCollidables;  // 0xd0
    hkArray<const hclCollidable *, hkContainerHeapAllocator> m_worldCollidables;  // 0xe0
    hclCollidable * m_landscapePlanes;  // 0xf0
    hclCollisionTriangles * m_landscapeTriangles;  // 0xf8
    hclCollisionConvexes * m_landscapeConvexes;  // 0x100
    float m_lastTimeStepUsed;  // 0x108
    float m_effectiveGlobalDampingInv;  // 0x10c
    hkArray<const hclAction *, hkContainerHeapAllocator> m_actions;  // 0x110
    hkTransformf m_previousTransferWorldFromModel;  // 0x120
    hkVector4f * m_forceAccumulator;  // 0x160
    hkArray<const hclAction *, hkContainerHeapAllocator> m_allActions;  // 0x168
    hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator> m_allActionIds;  // 0x178
    hclContactPointSet m_contactPointSet;  // 0x188
    int m_runtimeCollidablesSize;  // 0x1b8
    int m_runtimeCollidablesCapacity;  // 0x1bc
    hclCollidable * m_runtimeCollidables;  // 0x1c0
    bool m_updateCollisionAabbs;  // 0x1c8
    hclConstraintStiffnessModelUtil::Type m_constraintStiffnessModelType;  // 0x1cc
    float m_slowMotionFactor;  // 0x1d0
    float m_worldSteppingFactor;  // 0x1d4
protected:
    hclSimClothData::OverridableSimulationInfo * m_overriddenSimulationInfo;  // 0x1d8
};
