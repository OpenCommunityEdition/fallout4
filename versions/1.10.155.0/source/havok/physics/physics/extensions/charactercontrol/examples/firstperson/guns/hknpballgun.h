#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpfirstpersongun.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBallGun(hkFinishLoadedObjectFlag);
    hknpBallGun(int, unsigned int);
    virtual ~hknpBallGun();
    virtual void fireGun(hknpWorld *, const hkTransformf &);
    virtual void reset(hknpWorld *);
    static const hkInternalClassMember Members[0];
    float m_bulletRadius;  // 0x40
    float m_bulletVelocity;  // 0x44
    float m_bulletMass;  // 0x48
    float m_damageMultiplier;  // 0x4c
    int m_maxBulletsInWorld;  // 0x50
    hkVector4f m_bulletOffsetFromCenter;  // 0x60
    hkQueue<hknpBodyId> * m_addedBodyIds;  // 0x70
protected:
    hknpMaterialId m_materialId;  // 0x78
    hknpMotionPropertiesId m_motionPropertiesId;  // 0x7a
    hkRefPtr<hknpShape> m_bulletShape;  // 0x80
public:
    unsigned int m_raiseContactEvents;  // 0x88
};
