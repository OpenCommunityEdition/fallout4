#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"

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
        static void setEmpty(hknpMaterial &material, unsigned int next) {
            ::new (reinterpret_cast<hkPlacementNewArg *>(&material)) hknpMaterial;
            material.m_maxContactImpulse = -1.0f;
            material.m_isExclusive = next;
        }
        static unsigned int getNext(const hknpMaterial &other) { return other.m_isExclusive; }
        static unsigned int isEmpty(const hknpMaterial &material) { return material.m_maxContactImpulse < 0.0f; }
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMaterial);
    static const hkClass &staticClass();
    hknpMaterial(const hknpMaterial &);
    hknpMaterial(hkFinishLoadedObjectFlag);
    hknpMaterial();
    bool operator==(const hknpMaterial &other) const {
        return hkString::strCmp(m_name, other.m_name) == 0 && hkString::memCmp(&m_isExclusive, &other.m_isExclusive, 64) == 0;
    }
    void synchronizeFlags();
    void mergeWith(const hknpMaterial &);
    static hkSimdFloat32 getCombinedDynamicFriction(const hknpMaterial &matA, const hknpMaterial &matB) {
        const CombinePolicy policy = hkMath::max2<CombinePolicy>(matA.m_frictionCombinePolicy, matB.m_frictionCombinePolicy);
        hkSimdFloat32 valueA;
        valueA.load<1>(&matA.m_dynamicFriction);
        hkSimdFloat32 valueB;
        valueB.load<1>(&matB.m_dynamicFriction);
        hkSimdFloat32 result;
        if (policy == COMBINE_AVG) {
            result = (valueA * valueB).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        } else if (policy == COMBINE_MIN) {
            result.setMin(valueA, valueB);
        } else {
            result.setMax(valueA, valueB);
        }
        return result;
    }
    static hkSimdFloat32 getCombinedStaticFriction(const hknpMaterial &matA, const hknpMaterial &matB) {
        hkSimdFloat32 valueA;
        valueA.load<1>(&matA.m_staticFriction);
        hkSimdFloat32 valueB;
        valueB.load<1>(&matB.m_staticFriction);
        valueA.setMax(valueA, valueB);
        return valueA;
    }
    static hkSimdFloat32 getCombinedRestitution(const hknpMaterial &matA, const hknpMaterial &matB) {
        const CombinePolicy policy = hkMath::max2<CombinePolicy>(matA.m_restitutionCombinePolicy, matB.m_restitutionCombinePolicy);
        hkSimdFloat32 valueA;
        valueA.load<1>(&matA.m_restitution);
        hkSimdFloat32 valueB;
        valueB.load<1>(&matB.m_restitution);
        hkSimdFloat32 result;
        if (policy == COMBINE_AVG) {
            result = (valueA * valueB).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        } else if (policy == COMBINE_MIN) {
            result.setMin(valueA, valueB);
        } else {
            result.setMax(valueA, valueB);
        }
        return result;
    }
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    hkEnum<TriggerType, unsigned char> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;
    hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkEnum<MassChangerCategory, unsigned char> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity *m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    unsigned __int64 m_userData;
protected:
    hkBool m_isShared;
};

class hknpRefMaterial : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpRefMaterial);
    static const hkClass &staticClass();
    hknpRefMaterial(hkFinishLoadedObjectFlag);
    hknpRefMaterial();
    static const hkInternalClassMember Members[];
    hknpMaterial m_material;
};

struct hknpMaterialDescriptor {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMaterialDescriptor);
    static const hkClass &staticClass();
    hknpMaterialDescriptor(hkFinishLoadedObjectFlag);
    hknpMaterialDescriptor();
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<hknpRefMaterial> m_material;
    hknpMaterialId m_materialId;
};
