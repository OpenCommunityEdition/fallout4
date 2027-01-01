#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hknpMaterial;
class hknpRefMaterial;
class hknpSurfaceVelocity;
struct hkInternalClassMember;

class hknpMaterial {
public:
    enum MassChangerCategory {
        MASS_CHANGER_IGNORE,
        MASS_CHANGER_DEBRIS,
        MASS_CHANGER_HEAVY,
    };
    enum TriggerType {
        TRIGGER_TYPE_NONE,
        TRIGGER_TYPE_BROAD_PHASE,
        TRIGGER_TYPE_NARROW_PHASE,
        TRIGGER_TYPE_CONTACT_SOLVER,
    };
    enum CombinePolicy {
        COMBINE_AVG,
        COMBINE_MIN,
        COMBINE_MAX,
    };
    struct FreeListArrayOperations {
        static void setEmpty(hknpMaterial &, unsigned int);
        static unsigned int getNext(const hknpMaterial &);
        static unsigned int isEmpty(const hknpMaterial &);
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMaterial(const hknpMaterial &);
    hknpMaterial(hkFinishLoadedObjectFlag);
    hknpMaterial();
    bool operator==(const hknpMaterial & other) const;
    void synchronizeFlags();
    void mergeWith(const hknpMaterial &);
    static hkSimdFloat32 getCombinedDynamicFriction(const hknpMaterial & matA, const hknpMaterial & matB);
    static hkSimdFloat32 getCombinedStaticFriction(const hknpMaterial &, const hknpMaterial &);
    static hkSimdFloat32 getCombinedRestitution(const hknpMaterial &, const hknpMaterial &);
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    unsigned int m_isExclusive;  // 0x8
    hknpCollisionFlags m_flags;  // 0xc
    hkEnum<hknpMaterial::TriggerType, unsigned char> m_triggerType;  // 0x10
    hkUFloat8 m_triggerManifoldTolerance;  // 0x11
    hkHalf m_dynamicFriction;  // 0x12
    hkHalf m_staticFriction;  // 0x14
    hkHalf m_restitution;  // 0x16
    hkEnum<hknpMaterial::CombinePolicy, unsigned char> m_frictionCombinePolicy;  // 0x18
    hkEnum<hknpMaterial::CombinePolicy, unsigned char> m_restitutionCombinePolicy;  // 0x19
    hkHalf m_weldingTolerance;  // 0x1a
    float m_maxContactImpulse;  // 0x1c
    float m_fractionOfClippedImpulseToApply;  // 0x20
    hkEnum<hknpMaterial::MassChangerCategory, unsigned char> m_massChangerCategory;  // 0x24
    hkHalf m_massChangerHeavyObjectFactor;  // 0x26
    hkHalf m_softContactForceFactor;  // 0x28
    hkHalf m_softContactDampFactor;  // 0x2a
    hkUFloat8 m_softContactSeperationVelocity;  // 0x2c
    hknpSurfaceVelocity * m_surfaceVelocity;  // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;  // 0x38
    unsigned __int64 m_userData;  // 0x40
protected:
    hkBool m_isShared;  // 0x48
};

class hknpRefMaterial : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpRefMaterial(hkFinishLoadedObjectFlag);
    hknpRefMaterial();
    static const hkInternalClassMember Members[0];
    hknpMaterial m_material;  // 0x10
};

struct hknpMaterialDescriptor {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpMaterialDescriptor(hkFinishLoadedObjectFlag);
    hknpMaterialDescriptor();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    hkRefPtr<hknpRefMaterial> m_material;  // 0x8
    hknpMaterialId m_materialId;  // 0x10
};
