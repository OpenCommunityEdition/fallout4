#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/math/vector/hkpackedvector3.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/hknptypes.h"

class hknpBody;
class hknpBodyQuality;
class hknpCollisionCacheWriter;
class hknpCsContactJacWriter;
class hknpMaterial;
class hknpModifierSharedData;
class hknpShape;
class hknpSimulationThreadContext;
class hknpWorld;
struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpContactPointSolverProperties;
struct hknpJacobianConsumer;
struct hknpSolverInfo;
namespace hkBlockStreamBase { struct Block; }

struct hknpGskCollisionCache : public hknpCollisionCache {
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    void init();
    void _destructCollisionCacheImpl(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpJacobianConsumer *, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpCollisionCacheDestructReason::Enum) const;
    void resetCollisionCacheImpl();
    bool hasManifoldData() const;
    void getLeafShapeKeysImpl(unsigned int *, unsigned int *) const;
    unsigned char getEdgeWeldingInfo() const;
    void setEdgeWeldingInfo(unsigned char);
    void setQuality(const hknpSolverInfo &, const hknpBody &, const hknpBodyQuality *, const hknpMaterial &, const hknpShape &, const hknpBody &, const hknpBodyQuality *, const hknpMaterial &, const hknpShape &);
    unsigned char getPropertiesStartOffset() const;
    void setPropertiesStartOffset(unsigned char);
protected:
    hknpGskCollisionCache();
public:
    hkcdGsk::Cache m_gskCache;  // 0x10
    unsigned char m_propertyKeysUsed;  // 0x15
    hknpMaterialId m_shapeBmaterialId;  // 0x16
    unsigned int m_propertyOffsets;  // 0x18
    hkPackedUnitVector8 m_separatingNormal;  // 0x1c
};

struct hknpManifoldSolverInfo {
    enum FlagsEnum {
        WAS_CONTACT_IMPULSE_APPLIED = 1,
        RAISE_CONTACT_IMPULSE_CONTINUED_EVENTS,
        RAISE_CONTACT_IMPULSE_FINISHED_EVENTS = 4,
        WAS_TRIGGER_ENTERED = 8,
        WAS_TRIGGER_PENETRATING = 16,
        USER_FLAG_0 = 32,
        USER_FLAG_1 = 64,
        USER_FLAG_2 = 128,
    };
    typedef hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkHalf m_frictionRhsMultiplier;  // 0x0
    unsigned char m_manifoldIndex;  // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;  // 0x3
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache {
    enum PropertyKey {
        BUFFER_SIZE_PROPERTY,
        FIRST_PROPERTY_KEY,
        RESTITUTION_PROPERTY = 1,
        SOFT_CONTACT_PROPERTY,
        RESERVED_PROPERTY,
        USER_PROPERTY_0,
        USER_PROPERTY_1,
        USER_PROPERTY_2,
        USER_PROPERTY_3,
        NUM_PROPERTY_KEYS,
    };
    bool isNew() const;
    int getNumContactPoints() const;
    void setNumContactPoints(int, bool);
    void setNumContactPointsAssumingSameCacheSize(int);
    float * getImpulsesApplied() const;
    float * getDistanceOffsets() const;
    float * getPreviousFrameRhs() const;
    const float & getImpulseApplied(int) const;
    void setFrictionAndRestitution(const hknpMaterial &, const hknpMaterial &);
    hknpContactJacobian * getContactJacobian() const;
    void setContactJacobian(hknpCsContactJacWriter * jacobianWriter, void * jacobianStart);
    void fireManifoldDestroyed(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpCollisionCacheDestructReason::Enum);
    void _fireManifoldDestroyed(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpCollisionCacheDestructReason::Enum);
    void demoteToCvxCvxCache();
    int getSolverPropertiesSize() const;
    int getModifierPropertiesSize() const;
    void clearSolverProperties();
    void copySolverProperties(void * dst);
    void getPointIds(unsigned int *) const;
    void * allocateProperty(hknpManifoldCollisionCache::PropertyKey, unsigned int, unsigned int);
protected:
    hknpManifoldCollisionCache();
    int getPropertiesBufferOffset() const;
    int getModifierPropertiesOffset() const;
    int getSolverPropertiesBufferOffset() const;
    int getPropertyOffset(unsigned char key) const;
    void setPropertyOffset(unsigned char, unsigned int);
    hknpContactPointSolverProperties * getSolverProperties() const;
public:
    hknpManifoldSolverInfo m_manifoldSolverInfo;  // 0x20
    hknpCollisionFlags m_collisionFlags;  // 0x24
    hkBlockStreamBase::Block * m_contactJacobianBlock;  // 0x28
    unsigned short m_contactJacobianOffset;  // 0x30
    hkHalf m_friction;  // 0x32
    hkHalf m_staticFrictionExtra;  // 0x34
    hkHalf m_restitution;  // 0x36
    hkHalf m_maxImpulse;  // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;  // 0x3a
protected:
    unsigned char m_numContactPoints;  // 0x3b
public:
    union {
        hknpManifoldCollisionCache::<unnamed-type-m_scratch2>::CvxCvx m_cvxCvx;
        unsigned int m_generic;
    } m_scratch2;
    hkVector4f m_integratedFrictionRhs;  // 0x40
};

struct hknpConvexConvexManifoldCollisionCache : public hknpManifoldCollisionCache {
private:
    hknpConvexConvexManifoldCollisionCache();
public:
    int * getVertexMask();
    void setFaceIndices(int faceA, int faceB);
    void getPointIds(unsigned int *) const;
    hkPackedUnitVector<3> m_normal;  // 0x50
    unsigned short m_faceIndices;  // 0x56
    unsigned char m_bestQuad[4];  // 0x58
    unsigned char m_angularTim;  // 0x5c
    unsigned char m_angularTimPadding[1];  // 0x5d
    unsigned char m_startPointIndex;  // 0x5e
    unsigned short m_contactCacheLinearTim;  // 0x60
};

struct hknpConvexConvexManifoldCollisionCacheWithFaceIndex : public hknpConvexConvexManifoldCollisionCache {
    unsigned int m_faceIdA;  // 0x70
    unsigned int m_faceIdB;  // 0x74
    unsigned char m_padding5[8];  // 0x78
};

struct hknpContactPointSolverProperties {
    static int getTotalSize(int);
    static int getSizeOfBuffer(int numContactPoints);
    float * getImpulsesApplied();
    float * getDistanceOffsets(int numContactPoints);
    float * getPrevFrameRhs(int numContactPoints);
    void clear(int);
    void relocate(int, int);
protected:
    float m_impulsesAppliedBuffer[4];  // 0x0
    float m_distanceOffset[4];  // 0x10
    float m_prevFrameRhs[4];  // 0x20
};
