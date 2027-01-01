#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"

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
namespace hkTrait { template <bool B> struct TraitBool; }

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
    typedef hkFlags<SpuFlagsEnum, unsigned char> SpuFlags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBody);
    static const hkClass &staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    hknpBody();
    void operator=(const hknpBody &other);
    unsigned int isValid() const;
    unsigned int isAddedToWorld() const;
    unsigned int isStatic() const;
    unsigned int isDynamic() const;
    unsigned int isKeyframed() const;
    unsigned int isStaticOrKeyframed() const;
    unsigned int isActive() const;
    unsigned int isInactive() const;
    const hkTransformf &getTransform() const { return m_transform; }
    const float &getCollisionLookAheadDistance() const;
    void getCenterOfMassLocal(hkVector4f &centerOfMass) const;
    void initialize(hknpBodyId, const hknpBodyCinfo &);
    void destroy();
    void setShape(const hknpShape *shape);
    void setTransform(const hkTransformf &transform);
    void setTransformComAndLookAhead(const hkTransformf &transform);
    void setCollisionLookAheadDistance(float distance);
    void setBodyToMotionTranslation(const hkVector4f &);
    void getBodyToMotionTransform(hkQTransform &) const;
    void getMotionToBodyTransformEstimate(hkQTransform *transform) const;
    void updateMotionToBodyTransform(const hknpMotion &, const hkQuaternionf *);
    void updateComCenteredBoundingRadius(const hknpMotion &);
    void syncStaticMotionToBodyTransform();
    int getDeactivatedIslandIndex() const { return m_indexIntoActiveListOrDeactivatedIslandId; }
    static const hkInternalClassMember Members[];
    static bool s_isShapeReferenceCountingEnabled;
protected:
    hkTransformf m_transform;
public:
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned __int64 m_userData;
};

struct hknpBodyCinfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBodyCinfo);
    static const hkClass &staticClass();
    hknpBodyCinfo(hkFinishLoadedObjectFlag flag) : m_reservedBodyId(flag), m_name(flag), m_localFrame(flag) {}
    hknpBodyCinfo();
    static const hkInternalClassMember Members[];
    const hknpShape *m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

#include "havok/physics/physics/dynamics/body/hknpbody.inl"
