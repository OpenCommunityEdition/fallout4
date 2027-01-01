#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/math/vector/hkpackedvector3.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkQuaternionf;
class hkVector4f;
class hknpBody;
class hknpMotion;
class hknpShape;
struct hkInternalClassMember;
struct hkQTransform;
struct hknpBodyCinfo;
namespace hkTrait { template <int T> struct TraitBool; }

class hknpBody {
public:
    enum Flags {
        IS_STATIC = 1,
        IS_DYNAMIC,
        IS_KEYFRAMED = 4,
        IS_ACTIVE = 8,
    };
    enum SpuFlagsEnum {
        FORCE_NARROW_PHASE_PPU = 1,
    };
    typedef hkFlags<hknpBody::SpuFlagsEnum, unsigned char> SpuFlags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hknpBody();
    void operator=(const hknpBody &);
    unsigned int isValid() const;
    unsigned int isAddedToWorld() const;
    unsigned int isStatic() const;
    unsigned int isDynamic() const;
    unsigned int isKeyframed() const;
    unsigned int isStaticOrKeyframed() const;
    unsigned int isActive() const;
    unsigned int isInactive() const;
    const hkTransformf & getTransform() const;
    const float & getCollisionLookAheadDistance() const;
    void getCenterOfMassLocal(hkVector4f &) const;
    void initialize(hknpBodyId, const hknpBodyCinfo &);
    void destroy();
    void setShape(const hknpShape *);
    void setTransform(const hkTransformf &);
    void setTransformComAndLookAhead(const hkTransformf &);
    void setCollisionLookAheadDistance(float);
    void setBodyToMotionTranslation(const hkVector4f &);
    void getBodyToMotionTransform(hkQTransform &) const;
    void getMotionToBodyTransformEstimate(hkQTransform *) const;
    void updateMotionToBodyTransform(const hknpMotion &, const hkQuaternionf *);
    void updateComCenteredBoundingRadius(const hknpMotion &);
    void syncStaticMotionToBodyTransform();
    int getDeactivatedIslandIndex() const;
    static const hkInternalClassMember Members[0];
    static bool s_isShapeReferenceCountingEnabled;
protected:
    hkTransformf m_transform;  // 0x0
public:
    hknpCollisionFlags m_flags;  // 0x40
    unsigned int m_collisionFilterInfo;  // 0x44
    const hknpShape * m_shape;  // 0x48
    hkAabb16 m_aabb;  // 0x50
    hknpBodyId m_id;  // 0x60
    hknpBodyId m_nextAttachedBodyId;  // 0x64
    hknpMotionId m_motionId;  // 0x68
    unsigned int m_broadPhaseId;  // 0x6c
    hknpMaterialId m_materialId;  // 0x70
    hknpBodyQualityId m_qualityId;  // 0x72
    unsigned char m_timAngle;  // 0x73
    unsigned short m_maxTimDistance;  // 0x74
    unsigned short m_maxContactDistance;  // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;  // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;  // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;  // 0x7e
    unsigned char m_shapeSizeDiv16;  // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;  // 0x80
    unsigned __int64 m_userData;  // 0x88
};

struct hknpBodyCinfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBodyCinfo(hkFinishLoadedObjectFlag);
    hknpBodyCinfo();
    static const hkInternalClassMember Members[0];
    const hknpShape * m_shape;  // 0x0
    hknpBodyId m_reservedBodyId;  // 0x8
    hknpMotionId m_motionId;  // 0xc
    hknpBodyQualityId m_qualityId;  // 0x10
    hknpMaterialId m_materialId;  // 0x12
    unsigned int m_collisionFilterInfo;  // 0x14
    hknpCollisionFlags m_flags;  // 0x18
    float m_collisionLookAheadDistance;  // 0x1c
    hkStringPtr m_name;  // 0x20
    unsigned __int64 m_userData;  // 0x28
    hkVector4f m_position;  // 0x30
    hkQuaternionf m_orientation;  // 0x40
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;  // 0x50
    hkRefPtr<hkLocalFrame> m_localFrame;  // 0x58
};
