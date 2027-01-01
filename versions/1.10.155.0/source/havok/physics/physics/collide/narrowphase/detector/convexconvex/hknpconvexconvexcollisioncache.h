#pragma once
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/hknptypes.h"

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
    template <class T>
    T *promoteTo(int sizeOfT);
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    void init();
    void _destructCollisionCacheImpl(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, hknpJacobianConsumer *jacConsumer, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpCollisionCacheDestructReason::Enum reason) const;
    void resetCollisionCacheImpl();
    bool hasManifoldData() const { return m_sizeDiv16 > 2; }
    void getLeafShapeKeysImpl(unsigned int *shapeKeyA, unsigned int *shapeKeyB) const;
    unsigned char getEdgeWeldingInfo() const;
    void setEdgeWeldingInfo(unsigned char);
    void setQuality(const hknpSolverInfo &solverInfo, const hknpBody &bodyA, const hknpBodyQuality *qualityA, const hknpMaterial &materialA, const hknpShape &shapeA, const hknpBody &bodyB, const hknpBodyQuality *qualityB, const hknpMaterial &materialB, const hknpShape &shapeB);
    unsigned char getPropertiesStartOffset() const;
    void setPropertiesStartOffset(unsigned char);
protected:
    hknpGskCollisionCache();
public:
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;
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
    typedef hkFlags<FlagsEnum, unsigned char> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpManifoldSolverInfo);
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<FlagsEnum, unsigned char> m_flags;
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
    template <class T>
    T *accessProperty(PropertyKey) const;
    bool isNew() const { return m_propertyOffsets == 0xAAA00; }
    int getNumContactPoints() const { return m_numContactPoints; }
    void setNumContactPoints(int numContactPoints, bool keepImpulses);
    void setNumContactPointsAssumingSameCacheSize(int numContactPoints) { m_numContactPoints = numContactPoints; }
    float *getImpulsesApplied() const;
    float *getDistanceOffsets() const;
    float *getPreviousFrameRhs() const;
    const float &getImpulseApplied(int) const;
    void setFrictionAndRestitution(const hknpMaterial &, const hknpMaterial &);
    hknpContactJacobian *getContactJacobian() const;
    void setContactJacobian(hknpCsContactJacWriter *jacobianWriter, void *jacobianStart);
    void fireManifoldDestroyed(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpCollisionCacheDestructReason::Enum);
    void _fireManifoldDestroyed(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
    void demoteToCvxCvxCache();
    int getSolverPropertiesSize() const;
    int getModifierPropertiesSize() const;
    void clearSolverProperties();
    void copySolverProperties(void *dst);
    void getPointIds(unsigned int *) const;
    void *allocateProperty(PropertyKey, unsigned int, unsigned int);
    template <class T>
    T *allocateProperty(PropertyKey key, unsigned int alignment);
protected:
    hknpManifoldCollisionCache();
    int getPropertiesBufferOffset() const;
    int getModifierPropertiesOffset() const;
    int getSolverPropertiesBufferOffset() const;
    int getPropertyOffset(unsigned char key) const;
    void setPropertyOffset(unsigned char key, unsigned int offset);
    hknpContactPointSolverProperties *getSolverProperties() const;
public:
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block *m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
protected:
    unsigned char m_numContactPoints;
public:
    union {
        struct CvxCvx {
            unsigned short m_contactCacheLinearTim;
            unsigned char m_contactCacheMaxAngTim;
        };
        CvxCvx m_cvxCvx;
        unsigned int m_generic;
    } m_scratch2;
    hkVector4f m_integratedFrictionRhs;
};

struct hknpConvexConvexManifoldCollisionCache : public hknpManifoldCollisionCache {
private:
    hknpConvexConvexManifoldCollisionCache();
public:
    int *getVertexMask() { return reinterpret_cast<int *>(m_bestQuad); }
    void setFaceIndices(int faceA, int faceB) { m_faceIndices = static_cast<unsigned short>((faceA << 8) | faceB); }
    void getPointIds(unsigned int *) const;
    hkPackedUnitVector<3> m_normal;
    unsigned short m_faceIndices;
    unsigned char m_bestQuad[4];
    unsigned char m_angularTim;
    unsigned char m_angularTimPadding[1];
    unsigned char m_startPointIndex;
    unsigned short m_contactCacheLinearTim;
};

struct hknpConvexConvexManifoldCollisionCacheWithFaceIndex : public hknpConvexConvexManifoldCollisionCache {
    unsigned int m_faceIdA;
    unsigned int m_faceIdB;
    unsigned char m_padding5[8];
};

struct hknpContactPointSolverProperties {
    static int getTotalSize(int numContactPoints);
    static int getSizeOfBuffer(int numContactPoints);
    float *getImpulsesApplied() { return m_impulsesAppliedBuffer; }
    float *getDistanceOffsets(int numContactPoints);
    float *getPrevFrameRhs(int numContactPoints);
    void clear(int numContactPoints);
    void relocate(int, int);
protected:
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];
};

#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.inl"
