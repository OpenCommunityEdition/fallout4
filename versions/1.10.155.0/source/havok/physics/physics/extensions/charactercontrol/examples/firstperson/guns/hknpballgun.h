#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpShape;
class hknpWorld;
struct hkInternalClassMember;
struct hknpBodyId;
template <class T> class hkQueue;

class hknpBallGun : public hknpFirstPersonGun {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBallGun);
    static const hkClass &staticClass();
    hknpBallGun(hkFinishLoadedObjectFlag);
    hknpBallGun(int, unsigned int);
    virtual ~hknpBallGun();
    virtual void fireGun(hknpWorld *, const hkTransformf &);
    virtual void reset(hknpWorld *);
    static const hkInternalClassMember Members[];
    float m_bulletRadius;
    float m_bulletVelocity;
    float m_bulletMass;
    float m_damageMultiplier;
    int m_maxBulletsInWorld;
    hkVector4f m_bulletOffsetFromCenter;
    hkQueue<hknpBodyId> *m_addedBodyIds;
protected:
    hknpMaterialId m_materialId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkRefPtr<hknpShape> m_bulletShape;
public:
    unsigned int m_raiseContactEvents;
};
