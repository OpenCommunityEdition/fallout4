#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include <cstddef>
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <algorithm>

// @f4 0x1414dc4a0
// hknpPhysicsSystemData::findBodyByName   hknpphysicssystem.cpp:168
namespace f4m_1414dc4b0 {
struct Item_1414dc4b0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t key;                
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
};

struct Container_1414dc4b0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    Item_1414dc4b0* items;       
    int32_t count;               
    int32_t unk4c;               
};

int hkString_strCmp(uint64_t key, void* context);

int32_t* hknpPhysicsSystemData_findBodyByName(Container_1414dc4b0* container, int32_t* result, void* context)
{
    int index = 0;
    if (container->count > 0)
    {
        do
        {
            uint64_t key = container->items[index].key & ~1ull;
            int compare;
            if (key != 0)
            {
                if (context != 0)
                    compare = hkString_strCmp(key, context);
                else
                    compare = 1;
            }
            else
                compare = context ? -1 : 0;
            if (compare == 0)
            {
                *result = index;
                return result;
            }
            ++index;
        } while (index < container->count);
    }
    *result = 0x7fffffff;
    return result;
}
}   // namespace f4m_1414dc4b0

// @f4 0x1414dc8e0
// hknpPhysicsSystemData::removeMotionProperty   hknpphysicssystem.cpp:384
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414dc8f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMotionProperty@hknpPhysicsSystemData@@QEAAXUhknpMotionPropertiesId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkAabb16;
class hkLocalFrame;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpPhysicsSystemData;
class hknpShape;
class hknpSurfaceVelocity;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMotionProperty(hknpMotionPropertiesId propertyId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
class hknpMotionProperties
{
public:
	enum FlagsEnum {};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
void hknpPhysicsSystemData::removeMotionProperty(hknpMotionPropertiesId propertyId)
{
    if (propertyId.value() == 0xffff)
    {
        return;
    }
    int id = (int)propertyId.value();
    hknpMotionPropertiesId lastId((int)(unsigned short)(m_motionProperties.getSize() - 1));
    for (int i = m_motionCinfos.getSize() - 1; i >= 0; i--)
    {
        if (m_motionCinfos[i].m_motionPropertiesId == lastId)
        {
            m_motionCinfos[i].m_motionPropertiesId = propertyId;
        }
    }
    m_motionProperties.popBack();
    if (m_motionProperties.getSize() != id)
    {
        hkMemUtil::memCpyOneAligned<64, 8>(&m_motionProperties[id], &m_motionProperties[m_motionProperties.getSize()]);
    }
}
}   // namespace f4m_1414dc8f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dc980
// hknpPhysicsSystemData::removeMaterial   hknpphysicssystem.cpp:406
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414dc990 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMaterial@hknpPhysicsSystemData@@QEAAXUhknpMaterialId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkAabb16;
class hkLocalFrame;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpPhysicsSystemData;
class hknpShape;
class hknpSurfaceVelocity;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMaterial(hknpMaterialId materialId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpMaterial
{
public:
	enum CombinePolicy {};
	enum MassChangerCategory {};
	enum TriggerType {};
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;
	hkUFloat8 m_triggerManifoldTolerance;
	hkHalf m_dynamicFriction;
	hkHalf m_staticFriction;
	hkHalf m_restitution;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;
	hkHalf m_weldingTolerance;
	float m_maxContactImpulse;
	float m_fractionOfClippedImpulseToApply;
	hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;
	hkHalf m_massChangerHeavyObjectFactor;
	hkHalf m_softContactForceFactor;
	hkHalf m_softContactDampFactor;
	hkUFloat8 m_softContactSeperationVelocity;
	hknpSurfaceVelocity* m_surfaceVelocity;
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned __int64 m_userData;
	hkBool m_isShared;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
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
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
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
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpPhysicsSystemData::removeMaterial(hknpMaterialId materialId)
{
    if (materialId.value() == 0xffff)
    {
        return;
    }
    int id = (int)materialId.value();
    hknpMaterialId lastId((int)(unsigned short)(m_materials.getSize() - 1));
    for (int i = m_bodyCinfos.getSize() - 1; i >= 0; i--)
    {
        if (m_bodyCinfos[i].m_materialId == lastId)
        {
            m_bodyCinfos[i].m_materialId = materialId;
        }
    }
    m_materials.removeAt(id);
}
}   // namespace f4m_1414dc990
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dca60
// hknpPhysicsSystemData::removeConstraint   hknpphysicssystem.cpp:428
namespace f4m_1414dca70 {
struct HkReferencedObject
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    unsigned int m8;
    virtual void vf3();
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

static __forceinline void Help_1(uint64_t*& dst, uint64_t*& src, int64_t& count)
{
    *dst = *src;
    dst = dst + 1;
    src = src + 1;
    count = count - 1;
}

static inline void Help_2(uint64_t*& dst, uint64_t* arr2, uint64_t r14, uint64_t* src)
{
    dst = (uint64_t*)((uint8_t*)arr2 + r14);
    int64_t count = 3;
    do
    {
        Help_1(dst, src, count);
    } while (count != 0);
}

void hknpPhysicsSystemData_removeConstraint(void* a1, int a2)
{
    uint64_t* rsi = *(uint64_t**)(0x50 + (uint8_t*)a1);
    
    uint64_t idx3;
    int rdi = a2;
    idx3 = (uint64_t)rdi + (uint64_t)rdi * 2;
    uint64_t r14 = 8 * idx3;
    {
      uint64_t ref = rsi[idx3];
      if (ref != 0)
      {
          HkRemoveReference((void*)ref);
      }
    }
    *(uint64_t*)((uint8_t*)rsi + r14) = 0;
    *(int*)((uint8_t*)a1 + 0x58) = *(int*)(0x58 + (uint8_t*)a1) - 1;
    int newSize = *(int*)((uint8_t*)a1 + 0x58);
    if (newSize != rdi)
    {
        
        uint64_t* arr2 = *(uint64_t**)((uint8_t*)a1 + 0x50);
        uint64_t* r8 = arr2 + ((int64_t)newSize + (int64_t)newSize * 2);
        uint64_t* src = r8;
        uint64_t* dst;
        Help_2(dst, arr2, r14, src);
    }
}
}   // namespace f4m_1414dca70

// @f4 0x1414de040
// hknpPhysicsSystemData::disableCollisionsBetweenConstraintBodies   hknpphysicssystem.cpp:370
namespace f4m_1414de050 {
extern void updateConstraintBodiesCollisionFilters_f(uint64_t, uint64_t, uint32_t, uint64_t);

void hknpPhysicsSystemData_disableCollisionsBetweenConstraintBodies(int64_t argument1,uint32_t argument2)
{
  int value1;
  int64_t value2;
  uint32_t buffer8 [2];

  value1 = 0;
  buffer8[0] = 0;
  if (0 < *(int *)(argument1 + 0x58)) {
    value2 = 0;
    do {
      updateConstraintBodiesCollisionFilters_f((uint64_t)((int64_t)*(int *)(*(int64_t *)(argument1 + 0x50) + 8 + value2) * 0x60 +
                    *(int64_t *)(argument1 + 0x40) + 0x14), (uint64_t)(*(int64_t *)(argument1 + 0x40) + 0x14 +
                    (int64_t)*(int *)(*(int64_t *)(argument1 + 0x50) + 0xc + value2) * 0x60), (uint32_t)(argument2), (uint64_t)(buffer8));
      value1 = value1 + 1;
      value2 = value2 + 0x18;
    } while (value1 < *(int *)(argument1 + 0x58));
  }
  return;
}
}   // namespace f4m_1414de050

// @f4 0x1414de130
// hknpPhysicsSystemData::addMotion   hknpphysicssystem.cpp:488
namespace f4m_1414de140 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

struct hknpMotionId
{
    unsigned int m_value;
};

struct hknpMotionCinfo
{
    __m128 m_data[7];
};

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpPhysicsSystemData
{
public:
    hknpMotionId addMotion(const hknpMotionCinfo& newMotion);

private:
    unsigned char pad00[0x30];
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    unsigned char pad40[0x40];
};

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);

// src: PC_PDB_2019 0x1414de140
hknpMotionId hknpPhysicsSystemData::addMotion(const hknpMotionCinfo& newMotion)
{
    hknpMotionId id;
    id.m_value = (unsigned int)m_motionCinfos.m_size;

    hkArray<hknpMotionCinfo, hkContainerHeapAllocator>* motions = &m_motionCinfos;

    if (motions->m_size == (motions->m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, motions, 0x70);
    }

    hknpMotionCinfo* slot = &motions->m_data[motions->m_size];
    if (slot != 0)
    {
        *slot = newMotion;
    }
    ++motions->m_size;

    return id;
}
}   // namespace f4m_1414de140

// @f4 0x1414de1d0
// hknpPhysicsSystemData::checkConsistency   hknpphysicssystem.cpp:181
namespace f4m_1414de1e0 {
class hknpPhysicsSystemData
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x1414de1e0
void hknpPhysicsSystemData::checkConsistency() const
{
}
}   // namespace f4m_1414de1e0

// @f4 0x1414df3f0
// `anonymous namespace'::updateConstraintBodiesCollisionFilters   hknpphysicssystem.cpp:23
namespace f4m_1414df400 {
static inline uint32_t getLayer(uint32_t info) { return info & 0x1f; }
static inline uint32_t getSubSystemId(uint32_t info) { return (info >> 5) & 0x1f; }
static inline uint32_t getSubSystemDontCollideWith(uint32_t info) { return (info >> 10) & 0x1f; }

static inline uint32_t calcFilterInfo(uint32_t layer, uint32_t systemGroup, uint32_t subSystemId, uint32_t subSystemDontCollideWith)
{
    return layer | (subSystemId << 5) | (subSystemDontCollideWith << 10) | (systemGroup << 15);
}

// src: PC_PDB_2019 0x1414df400
void updateConstraintBodiesCollisionFilters_f(uint32_t& childCollisionFilterInfo, uint32_t& parentCollisionFilterInfoB, uint32_t groupFilterSystemGroup, uint32_t& subSystemId)
{
    uint32_t child = childCollisionFilterInfo;
    uint32_t parent = parentCollisionFilterInfoB;
    uint32_t childSubSystemId = getSubSystemId(child);
    uint32_t parentSubSystemId = getSubSystemId(parent);
    uint32_t childDontCollide = getSubSystemDontCollideWith(child);
    uint32_t parentDontCollide = getSubSystemDontCollideWith(parent);
    uint32_t childLayer = getLayer(child);
    uint32_t parentLayer = getLayer(parent);

    if (childSubSystemId == 0)
        childSubSystemId = subSystemId++;
    if (parentSubSystemId == 0)
        parentSubSystemId = subSystemId++;
    if (childDontCollide == 0)
        childDontCollide = parentSubSystemId;
    else
        parentDontCollide = childSubSystemId;

    childCollisionFilterInfo = calcFilterInfo(childLayer, groupFilterSystemGroup, childSubSystemId, childDontCollide);
    parentCollisionFilterInfoB = calcFilterInfo(parentLayer, groupFilterSystemGroup, parentSubSystemId, parentDontCollide);
}
}   // namespace f4m_1414df400

// @f4 0x1414df510
// hkArrayUtil::construct<hknpMotionProperties>   hkarrayutil.inl:15
namespace f4m_1414df520 {
namespace hkTrait { template <int B> struct TraitBool {}; }

struct hknpMotionPropertiesId { enum Preset { PRESET_DEFAULT = 0, PRESET_CUSTOM = 1 }; };

class hknpMotionProperties
{
public:
    unsigned int m_isExclusive;
    unsigned char m_reserved[60];
    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity, float timeFactor);
};

struct hkArrayUtil
{
    template <typename T> static void construct(T* t, int n, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1414df520
template <typename T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<0> formal)
{
    (void)formal;
    intptr_t count = n;
    if (n > 0)
    {
        do
        {
            if (t)
            {
                t->m_isExclusive = 0;
                t->setPreset(hknpMotionPropertiesId::PRESET_CUSTOM, 9.81f, 1.0f);
            }
            ++t;
        } while (--count != 0);
    }
}

template void hkArrayUtil::construct<hknpMotionProperties>(hknpMotionProperties*, int, hkTrait::TraitBool<0>);
}   // namespace f4m_1414df520

// @f4 0x1414df600
// hkArrayUtil::constructWithArray<hknpMaterial>   hkarrayutil.inl:52
namespace f4m_1414df610 {
void hknpMaterial_ctor(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hknpMaterial_ctor(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x50;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_1414df610

// @f4 0x1414df820
// hkAllocateStack<int>   hkmemoryrouter.h:372
namespace f4m_1414df830 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void* blockAlloc(int numBytes)
    {
        char* p = (char*)m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x1414df830
template<typename T>
T* hkAllocateStack(int n, const char* what);

template<>
int* hkAllocateStack<int>(int n, const char* what)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (n * (int)sizeof(int) + 127) & 0xffffff80;
    return (int*)allocator->blockAlloc(numBytes);
}
}   // namespace f4m_1414df830

// @f4 0x1414df870
// hkAllocateStack<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >   hkmemoryrouter.h:372
namespace f4m_1414df880 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void* blockAlloc(int numBytes)
    {
        char* p = (char*)m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

struct hknpConstraintIdDiscriminant {};

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

typedef hkHandle<uint32_t, 2147483647u, hknpConstraintIdDiscriminant> ConstraintId_1414df880;

// src: PC_PDB_2019 0x1414df880
template <typename T>
T* hkAllocateStack(int n, const char* what);

template <>
ConstraintId_1414df880* hkAllocateStack<ConstraintId_1414df880>(int n, const char* what)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (n * (int)sizeof(ConstraintId_1414df880) + 127) & 0xffffff80;
    return (ConstraintId_1414df880*)allocator->blockAlloc(numBytes);
}
}   // namespace f4m_1414df880

// @f4 0x1414df8c0
// hkDeallocateStack<int>   hkmemoryrouter.h:385
namespace f4m_1414df8d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x1414df8d0
void hkDeallocateStack_f(int* ptr, int n)
{
    int numBytes = (n * 4 + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(ptr) + alignedBytes) == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace f4m_1414df8d0

// @f4 0x1414df930
// hkDeallocateStack<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >   hkmemoryrouter.h:385
namespace f4m_1414df940 {
extern "C" DWORD hkMemoryRouter_s_memoryRouter;

struct hknpConstraintIdDiscriminant
{
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkLifoAllocator
{
public:
    void blockFree(void* p, int numBytes)
    {
        int aligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_current && m_first != p)
        {
            m_current = (char*)p;
        }
        else
        {
            slowBlockFree(p, aligned);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
    char* m_first;
};

// src: PC_PDB_2019 0x1414df940
template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
    int numBytes = (int(n * sizeof(T)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    allocator->blockFree(ptr, numBytes);
}

template void hkDeallocateStack<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>*, int);
}   // namespace f4m_1414df940

// @f4 0x1414e0030
// hkBitField::hkBitField   hkbitfield.h:469
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1414e0040 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufAlloc is slot 3)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // Takes a buffer without checks.  src: reasoned
    HK_FORCE_INLINE void _setDataUnchecked(T* ptr, int size, int capacityAndFlags)
    {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacityAndFlags;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    // Makes an array of n elements.  src: reasoned
    HK_FORCE_INLINE explicit hkArray(int capacity)
    {
        const int n = capacity;
        T* p = 0;
        if (n) {
            int numBytes = n * (int)sizeof(T);
            p = static_cast<T*>(Allocator::get().bufAlloc(numBytes));
            capacity = numBytes / (int)sizeof(T);
        }
        this->_setDataUnchecked(p, n, capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }
    // Copies n elements.  src: reasoned
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            *dst++ = *src++;
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        this->m_size = n;
    }
};

// The words of a bit field and its bit count.  src: PC_PDB_2019 (class name)
template <class ArrayType>
class hkBitFieldStorage {
public:
    static HK_FORCE_INLINE int getNumWords(int numBits) { return (numBits + 31) >> 5; }

    HK_FORCE_INLINE explicit hkBitFieldStorage(int numBits)
        : m_words(getNumWords(numBits)), m_numBits(numBits)
    {
        m_words.setSize(getNumWords(numBits));
    }

    ArrayType m_words;
    int m_numBits;
};

// The operations of a bit field over its storage.  src: PC_PDB_2019 (class name)
template <class Storage>
class hkBitFieldBase {
public:
    HK_FORCE_INLINE explicit hkBitFieldBase(int numBits) : m_storage(numBits) {}

    // Sets every bit to the value.  src: reasoned
    HK_FORCE_INLINE void assignAll(int value)
    {
        const int last = m_storage.m_words.getSize() - 1;
        if (last >= 0) {
            unsigned int* words = m_storage.m_words.m_data;
            const unsigned int fill = (unsigned int)(-value);
            for (unsigned int i = 0; i <= (unsigned int)last; i++) {
                words[i] = fill;
            }
        }
    }

    Storage m_storage;
};

// The value every bit of a new bit field starts with.  src: PC_PDB_2019 (struct name)
struct hkBitFieldValue {
    // src: reasoned
    enum Initialized { ZERO = 0, ONE = 1 };
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(int numBits, hkBitFieldValue::Initialized initialValue);
};

// Makes a field of numBits bits, all set to the value.
// src: PC_PDB_2019 0x1414e0040
hkBitField::hkBitField(int numBits, hkBitFieldValue::Initialized initialValue)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(numBits)
{
    assignAll(initialValue);
}
}   // namespace f4m_1414e0040
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414e0120
// hknpMotionProperties::hknpMotionProperties   hknpmotionproperties.inl:12
namespace f4m_1414e0130 {
struct Object;

struct Object
{
    int m0; // +0x0
};

void hknpMotionProperties_setPreset(Object*, void*, float, float);

void* hknpMotionProperties_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m0 = 0;
    hknpMotionProperties_setPreset(apArg1, apArg2, 9.81f, 1.0f);
    return apArg1;
}
}   // namespace f4m_1414e0130

// @f4 0x1414e0160
// hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1414e0170 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e0170

// @f4 0x1414e01c0
// hkArray<hknpMaterialId,hkContainerTempAllocator>::~hkArray<hknpMaterialId,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1414e01d0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpMaterialId { uint16_t m_value; };

// src: PC_PDB_2019 0x1414e01d0
template hkArray<hknpMaterialId, hkContainerTempAllocator>::~hkArray();
}   // namespace f4m_1414e01d0

// @f4 0x1414e0220
// hkArray<hknpMotionId,hkContainerTempAllocator>::~hkArray<hknpMotionId,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1414e0230 {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e0230)

struct hkMemoryAllocator_1414e0230 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1414e0230 {
    uint32_t f;
};

template <typename T>
struct hkArray_1414e0230 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414e0230*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414e0230<Elem_1414e0230>;
}   // namespace f4m_1414e0230

// @f4 0x1414e0280
// hkArray<hknpMotionPropertiesId,hkContainerTempAllocator>::~hkArray<hknpMotionPropertiesId,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1414e0290 {
// src: PC_PDB_2019 0x1414e0290
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMotionPropertiesId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e0290
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e0290
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::~hkArray();
}   // namespace f4m_1414e0290

// @f4 0x1414e04a0
// hkRefPtr<hknpPhysicsSystemData const >::~hkRefPtr<hknpPhysicsSystemData const >   hkrefptr.inl:61
namespace f4m_1414e04b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1414e04b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1414e04b0();
};

hkRefPtr_1414e04b0::~hkRefPtr_1414e04b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1414e04b0

// @f4 0x1414e0500
// hkRefPtr<hknpWorld>::~hkRefPtr<hknpWorld>   hkrefptr.inl:61
namespace f4m_1414e0510 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1414e0510 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1414e0510();
};

hkRefPtr_1414e0510::~hkRefPtr_1414e0510() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1414e0510

// @f4 0x1414e0560
// hknpPhysicsSystem::operator delete   hknpphysicssystem.h:125
namespace f4m_1414e0570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpPhysicsSystem_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414e0570

// @f4 0x1414e0a80
// hkArray<hknpMotionProperties,hkContainerHeapAllocator>::operator=   hkarray.inl:583
#pragma push_macro("s_alloc")
namespace f4m_1414e0a90 {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

class hknpMotionProperties { __m128 m_data[4]; };
typedef hkArray<hknpMotionProperties,hkContainerHeapAllocator> Arr;

// src: PC_PDB_2019 0x1414e0a90
Arr& hkArray_op_assign(Arr* self, Arr const& a) { *self = a; return *self; }
}   // namespace f4m_1414e0a90
#pragma pop_macro("s_alloc")

// @f4 0x1414e0b90
// hkRefPtr<hkpConstraintData>::operator=   hkrefptr.inl:73
namespace f4m_1414e0ba0 {
// hkRefPtr<hkpConstraintData>::operator=  // src: PDB 1.10.155 0x1414e0ba0

static short AtomicIncrement16(short* value)
{
    long* pair = reinterpret_cast<long*>(value);
    long oldValue;
    long newValue;
    do
    {
        oldValue = *pair;
        newValue = (oldValue & 0xFFFF0000L) | ((oldValue + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(pair, newValue, oldValue) != oldValue);
    return static_cast<short>(newValue);
}

static short AtomicDecrement16(short* value)
{
    long* pair = reinterpret_cast<long*>(value);
    long oldValue;
    long newValue;
    do
    {
        oldValue = *pair;
        newValue = (oldValue & 0xFFFF0000L) | ((oldValue - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(pair, newValue, oldValue) != oldValue);
    return static_cast<short>(newValue);
}

struct hkReferencedObject
{
    virtual void Unused0() {}
    virtual void Unused1() {}
    virtual void Unused2() {}
    virtual void DeleteThis() {}

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            AtomicIncrement16(&m_referenceCount);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            if (AtomicDecrement16(&m_referenceCount) == 0)
            {
                const_cast<hkReferencedObject*>(this)->DeleteThis();
            }
        }
    }

    mutable short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

struct hkpConstraintData : hkReferencedObject
{
};

void hkRefPtr_op_assign(hkpConstraintData** self, hkpConstraintData* const* other)
{
    if (*other)
    {
        (*other)->addReference();
    }
    if (*self)
    {
        (*self)->removeReference();
    }
    *self = *other;
}
}   // namespace f4m_1414e0ba0

// @f4 0x1414e0c30
// hkRefPtr<hkpConstraintData>::operator=   hkrefptr.inl:109
namespace f4m_1414e0c40 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkReferencedObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }
    void removeReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                vf3();
            }
        }
    }
    unsigned int m_memSizeAndRefCount;
};

class hkpConstraintData : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1414e0c40
template <>
void hkRefPtr<hkpConstraintData>::operator=(hkpConstraintData* e)
{
    if (e != 0)
    {
        e->addReference();
    }
    if (m_pntr != 0)
    {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1414e0c40

// @f4 0x1414e0e30
// hknpPhysicsSystem::`scalar deleting destructor'
namespace f4m_1414e0e40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSystem_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1414e0e40(hkObj* self, uint32_t flags) {
    hknpPhysicsSystem_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414e0e40

// @f4 0x1414e0e90
// hkArrayBase<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414e0ea0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpConstraintIdDiscriminant {};
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PC_PDB_2019 0x1414e0ea0
template <>
void hkArrayBase<hknpConstraintId>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpConstraintId));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1414e0ea0

// @f4 0x1414e0ef0
// hkArrayBase<hknpMaterialId>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414e0f00 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

struct hknpMaterialId
{
    uint16_t m_value;
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e0f00
template <>
void hkArrayBase<hknpMaterialId>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpMaterialId));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1414e0f00

// @f4 0x1414e0f50
// hkArrayBase<hknpMotionId>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414e0f60 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1414e0f60)

struct hkMemoryAllocator_1414e0f60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1414e0f60 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1414e0f60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1414e0f60& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1414e0f60<Elem_1414e0f60>;
}   // namespace f4m_1414e0f60

// @f4 0x1414e0fb0
// hkArrayBase<hknpMotionPropertiesId>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1414e0fc0 {
// src: PC_PDB_2019 0x1414e0fc0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn_1414e0fc0
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1414e0fc0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn_1414e0fc0>;
}   // namespace f4m_1414e0fc0

// @f4 0x1414e1010
// hkArrayBase<hknpConstraintCinfo>::_expandOne   hkarray.inl:361
namespace f4m_1414e1020 {
// Grow a hkArrayBase by one element and hand back a reference to the new slot. The storage is
// widened first, through the caller's allocator, when the element count has reached the capacity
// stored in the low 30 bits of the capacity-and-flags word. The fresh slot is cleared through the
// members that carry a zero-initialisation convention; the plain integer members keep whatever the
// allocator returned. The count is published as the slot is handed out, so the caller sees the
// array as one element longer than it was.
// src: PC_PDB_2019 0x1414e1020

class hkMemoryAllocator {
public:
    void* vtbl;
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& arAllocator, void* pArray, int iElementSize);
};

class hkpConstraintData;

template<class T>
class hkRefPtr {
public:
    T* m_pRef;
};

template<class TEnum, class TStorage>
class hkFlags {
public:
    TStorage m_flags;
};

template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    int m_id;
};

class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<int, unsigned char> m_flags;
};

extern "C" hknpConstraintCinfo& hkArrayBase_expandOne(hkArrayBase<hknpConstraintCinfo>* pArray, hkMemoryAllocator& arAlloc) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(arAlloc, pArray, 24);
    }

    hknpConstraintCinfo* pItem = &pArray->m_data[pArray->m_size];
    if (pItem) {
        pItem->m_constraintData.m_pRef = NULL;
        pItem->m_flags.m_flags = 0;
    }

    return pArray->m_data[pArray->m_size++];
}
}   // namespace f4m_1414e1020

// @f4 0x1414e1080
// hkArrayBase<hknpMotionProperties>::_expandOne   hkarray.inl:361
namespace f4m_1414e1090 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
struct hknpMotionPropertiesId { enum Preset { PRESET_0, PRESET_1 }; };

extern const float DAT_142c48d60;
extern const float DAT_142dbc0e0;

class hknpMotionProperties {
public:
    hknpMotionProperties() throw() { float t = DAT_142c48d60; float g = DAT_142dbc0e0; m_isExclusive = 0; setPreset(hknpMotionPropertiesId::PRESET_1, g, t); }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    void setPreset(hknpMotionPropertiesId::Preset preset, float a, float b) throw();
    unsigned int m_isExclusive;
    char pad[60];
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <typename T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e1090
template <>
hknpMotionProperties& hkArrayBase<hknpMotionProperties>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpMotionProperties));
    new (m_data + m_size) hknpMotionProperties();
    return m_data[m_size++];
}
}   // namespace f4m_1414e1090

// @f4 0x1414e10f0
// hkArrayBase<hknpMaterialId>::_pushBack   hkarray.inl:274
namespace f4m_1414e1100 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

struct hknpMaterialId
{
public:
    short unk00;
};

// src: PC_PDB_2019 0x1414e1100
template <>
void hkArrayBase<hknpMaterialId>::_pushBack(hkMemoryAllocator& alloc, hknpMaterialId const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hknpMaterialId)));
    hkArrayUtil::constructWithCopy<hknpMaterialId>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1414e1100

// @f4 0x1414e1140
// hkArrayBase<hknpMotionCinfo>::_pushBack   hkarray.inl:274
namespace f4m_1414e1150 {
struct QwordArray_1414e37c0;

struct Object_1414e1150
{
    __m128 unk00; 
    __m128 unk10; 
    __m128 unk20; 
    __m128 unk30; 
    __m128 unk40; 
    __m128 unk50; 
    __m128 unk60; 
};

struct EntryArray_1414e1150
{
    Object_1414e1150* data; 
    int32_t size;          
    uint32_t capacityBits; 
};
void hkArrayUtil_reserveMore(void*,QwordArray_1414e37c0*,uint32_t);

void hkArrayBase_pushBack(EntryArray_1414e1150* array, void* lock, const Object_1414e1150* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray_1414e37c0*)array, 0x70);

    Object_1414e1150* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_1414e1150

// @f4 0x1414e11d0
// hkArrayBase<hknpMotionId>::_pushBack   hkarray.inl:274
namespace f4m_1414e11e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::hkArrayBase_pushBack_2(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void hkArrayBase_pushBack_2(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::hkArrayBase_pushBack_2(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::hkArrayBase_pushBack_2(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace f4m_1414e11e0

// @f4 0x1414e1230
// hkArrayBase<hknpMotionPropertiesId>::_pushBack   hkarray.inl:274
namespace f4m_1414e1240 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::hkArrayBase_pushBack_3(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void hkArrayBase_pushBack_3(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::hkArrayBase_pushBack_3(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::hkArrayBase_pushBack_3(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace f4m_1414e1240

// @f4 0x1414e1290
// hkArrayBase<hknpMotionProperties>::_pushBack   hkarray.inl:274
namespace f4m_1414e12a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hknpMotionProperties {
public:
    hknpMotionProperties();
    unsigned m_isExclusive;
    unsigned m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    hkVector4f m_maxLinearSpeedEtc;
    hkVector4f m_linearDampingEtc;
    hkVector4f m_deactivation;
};

// src: PC_PDB_2019 0x1414e12a0
template <>
void hkArrayBase<hknpMotionProperties>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionProperties& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpMotionProperties));
    ::new (static_cast<void*>(m_data + m_size)) hknpMotionProperties(t);
    m_size++;
}
}   // namespace f4m_1414e12a0

// @f4 0x1414e1300
// hkArrayBase<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::_reserve   hkarray.inl:76
namespace f4m_1414e1310 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e1310
{
    uint32_t value;
};

struct HashTable_1414e1310
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e1310* hkArrayBase_reserve(HashTable_1414e1310* table, HashSlot_1414e1310* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e1310

// @f4 0x1414e1350
// hkArrayBase<hknpMaterialId>::_reserve   hkarray.inl:76
namespace f4m_1414e1360 {
// Havok result of an array operation.
struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResultEnum m_enum;
};

struct hkMemoryAllocator
{
};

struct hknpMaterialId
{
};

// Havok array storage: data pointer, element count, and (capacity | flags).
template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Reserves raw storage through the array utility; alignment is passed on the stack.
void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* alloc, void** data, int n, int alignment);

hkResult* hkArrayBase_reserve_2(hkArrayBase<hknpMaterialId>* array, hkResult* result, hkMemoryAllocator* alloc, int n)
{
    int capacity = array->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        if (n < doubled)
            n = doubled;

        hkArrayUtil_reserve(result, alloc, (void**)&array->m_data, n, 2);
    }
    else
    {
        result->m_enum = hkResult::HK_SUCCESS;
    }
    return result;
}
}   // namespace f4m_1414e1360

// @f4 0x1414e13a0
// hkArrayBase<hknpMotionCinfo>::_reserve   hkarray.inl:76
namespace f4m_1414e13b0 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e13b0
{
    uint32_t value;
};

struct HashTable_1414e13b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e13b0* hkArrayBase_reserve_3(HashTable_1414e13b0* table, HashSlot_1414e13b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e13b0

// @f4 0x1414e13f0
// hkArrayBase<hknpMotionId>::_reserve   hkarray.inl:76
namespace f4m_1414e1400 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e1400
{
    uint32_t value;
};

struct HashTable_1414e1400
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e1400* hkArrayBase_reserve_4(HashTable_1414e1400* table, HashSlot_1414e1400* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e1400

// @f4 0x1414e1440
// hkArrayBase<hknpMaterial>::_reserve   hkarray.inl:76
namespace f4m_1414e1450 {
struct HashSlot_1414e1450
{
    uint32_t value;
};

struct HashTable_1414e1450
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1414e1450* slot, void* key, HashTable_1414e1450* table, int capacity, int mode);

HashSlot_1414e1450* hkArrayBase_reserve_5(HashTable_1414e1450* table, HashSlot_1414e1450* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x50);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e1450

// @f4 0x1414e1490
// hkArrayBase<hknpMotionProperties>::_reserve   hkarray.inl:76
namespace f4m_1414e14a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e14a0 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e14a0
template <>
hkResult hkArrayBase<Elem_1414e14a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e14a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1414e14a0

// @f4 0x1414e14e0
// hkArrayBase<hknpBodyId>::_setSize   hkarray.inl:310
namespace f4m_1414e14f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e14f0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e14f0
template <>
void hkArrayBase<Elem_1414e14f0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e14f0)));
    }
    m_size = n;
}
}   // namespace f4m_1414e14f0

// @f4 0x1414e1540
// hkArrayBase<hknpMaterialId>::_setSize   hkarray.inl:310
namespace f4m_1414e1550 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1414e1550 (void hkArrayBase<struct hknpMaterialId>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

struct hknpMaterialId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpMaterialId>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1414e1550

// @f4 0x1414e15a0
// hkArrayBase<hknpMotionId>::_setSize   hkarray.inl:310
namespace f4m_1414e15b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e15b0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e15b0
template <>
void hkArrayBase<Elem_1414e15b0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e15b0)));
    }
    m_size = n;
}
}   // namespace f4m_1414e15b0

// @f4 0x1414e1740
// hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414e1750 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpConstraintIdDiscriminant;

struct hkContainerHeapAllocator {
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

template <typename T>
class hkArrayBase {
public:
    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PC_PDB_2019 0x1414e1750
template <>
void hkArray<hknpConstraintId, hkContainerHeapAllocator>::clearAndDeallocate()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpConstraintId));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414e1750

// @f4 0x1414e17a0
// hkArray<hknpMaterialId,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414e17b0 {
// src: PC_PDB_2019 0x1414e17b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMaterialId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e17b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e17b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpMaterialId, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace f4m_1414e17b0

// @f4 0x1414e1800
// hkArray<hknpMotionId,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414e1810 {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e1810)

struct hkMemoryAllocator_1414e1810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1414e1810 {
    uint32_t f;
};

template <typename T>
struct hkArray_1414e1810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414e1810*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414e1810<Elem_1414e1810>;
}   // namespace f4m_1414e1810

// @f4 0x1414e1860
// hkArray<hknpMotionPropertiesId,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1414e1870 {
// src: PC_PDB_2019 0x1414e1870
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMotionPropertiesId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e1870
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e1870
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace f4m_1414e1870

// @f4 0x1414e18c0
// hkArrayBase<hknpMotionCinfo>::copy   hkarray.inl:99
namespace f4m_1414e18d0 {
template <typename T>
class hkArrayBase {
public:
    static void __cdecl copy(T* dst, const T* src, int32_t n);
};

struct __declspec(align(16)) hknpMotionCinfo {
    uint16_t m_motionPropertiesId;
    uint8_t m_enableDeactivation;
    uint32_t m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    __m128 m_inverseInertiaLocal;
    __m128 m_centerOfMassWorld;
    __m128 m_orientation;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;

    __forceinline hknpMotionCinfo& operator=(const hknpMotionCinfo& r)
    {
        m_motionPropertiesId = r.m_motionPropertiesId;
        m_enableDeactivation = r.m_enableDeactivation;
        m_inverseMass = r.m_inverseMass;
        m_massFactor = r.m_massFactor;
        m_maxLinearAccelerationDistancePerStep = r.m_maxLinearAccelerationDistancePerStep;
        m_maxRotationToPreventTunneling = r.m_maxRotationToPreventTunneling;
        m_inverseInertiaLocal = r.m_inverseInertiaLocal;
        m_centerOfMassWorld = r.m_centerOfMassWorld;
        m_orientation = r.m_orientation;
        m_linearVelocity = r.m_linearVelocity;
        m_angularVelocity = r.m_angularVelocity;
        return *this;
    }
};

// src: PC_PDB_2019 0x1414e18d0
template <>
void __cdecl hkArrayBase<hknpMotionCinfo>::copy(hknpMotionCinfo* dst, const hknpMotionCinfo* src, int32_t n)
{
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_1414e18d0

// @f4 0x1414e1d00
// hkArrayBase<hknpMotionCinfo>::copyFromArray   hkarray.inl:137
namespace f4m_1414e1d10 {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct __declspec(align(16)) hknpMotionCinfo {
    uint16_t m_motionPropertiesId;
    uint8_t m_enableDeactivation;
    uint32_t m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    __m128 m_inverseInertiaLocal;
    __m128 m_centerOfMassWorld;
    __m128 m_orientation;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;

    hknpMotionCinfo& operator=(const hknpMotionCinfo& r)
    {
        m_motionPropertiesId = r.m_motionPropertiesId;
        m_enableDeactivation = r.m_enableDeactivation;
        m_inverseMass = r.m_inverseMass;
        m_massFactor = r.m_massFactor;
        m_maxLinearAccelerationDistancePerStep = r.m_maxLinearAccelerationDistancePerStep;
        m_maxRotationToPreventTunneling = r.m_maxRotationToPreventTunneling;
        m_inverseInertiaLocal = r.m_inverseInertiaLocal;
        m_centerOfMassWorld = r.m_centerOfMassWorld;
        m_orientation = r.m_orientation;
        m_linearVelocity = r.m_linearVelocity;
        m_angularVelocity = r.m_angularVelocity;
        return *this;
    }
};

// src: PC_PDB_2019 0x1414e1d10
template <>
hkArrayBase<hknpMotionCinfo>&
hkArrayBase<hknpMotionCinfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hknpMotionCinfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hknpMotionCinfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1414e1d10

// @f4 0x1414e21c0
// hkArrayBase<hknpMotionProperties>::copyFromArray   hkarray.inl:137
namespace f4m_1414e21d0 {
class hkMemoryAllocator;
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

namespace hkTrait {
template <bool B>
struct TraitBool {
};
}

class hkVector4f {
public:
    __m128 m_quad;
};

struct hknpMotionProperties {
    hkVector4f m_data[4];
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static void constructWithCopy(T* dst, int n, const T* src) {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e21d0
template <>
hkArrayBase<hknpMotionProperties>& hkArrayBase<hknpMotionProperties>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hknpMotionProperties>& a, hkTrait::TraitBool<false>) {
    int oldSize = m_size;
    int newSize = a.m_size;
    int copiedSize = newSize > oldSize ? oldSize : newSize;
    reserve(alloc, newSize);
    copy(m_data, a.m_data, copiedSize);
    constructWithCopy(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1414e21d0

// @f4 0x1414e22d0
// hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414e22e0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkpConstraintData;

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

class hknpConstraintCinfo
{
public:
    hknpConstraintCinfo() : m_flags(0) {}

    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId                  m_bodyIdA;
    hknpBodyId                  m_bodyIdB;
    unsigned char               m_flags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414e22e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hknpConstraintCinfo& hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_1414e22e0

// @f4 0x1414e2340
// hkArray<hknpMotionProperties,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1414e2350 {
struct QwordArray_1414e37c0;

struct Object_1414e2350
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryArray_1414e2350
{
    Object_1414e2350* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern float DAT_142c48d60;
extern float DAT_142dbc0e0;
void hkArrayUtil_reserveMore(void*,QwordArray_1414e37c0*,uint32_t);
void hknpMotionProperties_setPreset(Object_1414e2350* entry, int flag, float gravity, float scale);

Object_1414e2350* hkArray_expandOne(EntryArray_1414e2350* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1414e37c0*)array, 0x40);

    Object_1414e2350* entry = array->data + array->size;
    if (entry != 0)
    {
        float scale = DAT_142c48d60;
        float gravity = DAT_142dbc0e0;
        entry->unk00 = 0;
        hknpMotionProperties_setPreset(entry, 1, gravity, scale);
    }

    return array->data + array->size++;
}
}   // namespace f4m_1414e2350

// @f4 0x1414e2650
// hkArray<hknpMaterialId,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1414e2660 {
// src: PC_PDB_2019 0x1414e2660
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hknpMaterialId { unsigned short m_value; };
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

template<>
void hkArray<hknpMaterialId, hkContainerTempAllocator>::pushBack(const hknpMaterialId& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hknpMaterialId));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_1414e2660

// @f4 0x1414e26b0
// hkArray<hknpMotionCinfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414e26c0 {
struct QwordArray_1414e37c0;

struct Object_1414e26c0
{
    __m128 unk00;                      
    __m128 unk10;                      
    __m128 unk20;                      
    __m128 unk30;                      
    __m128 unk40;                      
    __m128 unk50;                      
    __m128 unk60;                      
};

struct EntryArray_1414e26c0
{
    Object_1414e26c0* data;             
    int32_t size;                      
    uint32_t capacityBits;             
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1414e37c0*,uint32_t);

void hkArray_pushBack(EntryArray_1414e26c0* array, const Object_1414e26c0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1414e37c0*)array, 0x70);

    Object_1414e26c0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_1414e26c0

// @f4 0x1414e2740
// hkArray<hknpMotionId,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1414e2750 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::hkArray_pushBack_2(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void hkArray_pushBack_2(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::hkArray_pushBack_2(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::hkArray_pushBack_2(const hknpMotionId& e);
}   // namespace f4m_1414e2750

// @f4 0x1414e27a0
// hkArray<hknpMotionPropertiesId,hkContainerTempAllocator>::pushBack   hkarray.h:345
namespace f4m_1414e27b0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::hkArray_pushBack_3(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void hkArray_pushBack_3(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::hkArray_pushBack_3(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::hkArray_pushBack_3(const hknpMotionPropertiesId& e);
}   // namespace f4m_1414e27b0

// @f4 0x1414e2800
// hkArray<hknpMotionProperties,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1414e2810 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

__declspec(align(16)) class hknpMotionProperties
{
public:
    unsigned char m_data[64];
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x1414e2810
template <>
void hkArray<hknpMotionProperties, hkContainerHeapAllocator>::pushBack(const hknpMotionProperties& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpMotionProperties));
    }
    new (m_data + m_size) hknpMotionProperties(e);
    ++m_size;
}
}   // namespace f4m_1414e2810

// @f4 0x1414e29e0
// hkArrayBase<hknpConstraintCinfo>::removeAt   hkarray.inl:202
namespace f4m_1414e29f0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414e29f0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkpConstraintData : public hkReferencedObject
{
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

class hknpConstraintCinfo
{
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId                  m_bodyIdA;
    hknpBodyId                  m_bodyIdB;
    unsigned char               m_flags;
};

template void hkArrayBase<hknpConstraintCinfo>::removeAt(int index);
}   // namespace f4m_1414e29f0

// @f4 0x1414e2aa0
// hkArrayBase<hknpMaterial>::removeAt   hkarray.inl:202
namespace f4m_1414e2ab0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414e2ab0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

// A physics material (80 bytes); only its name needs destruction.
class hknpMaterial
{
public:
    hkStringPtr m_name;
    uint64_t    unk08;
    uint64_t    unk10;
    uint64_t    unk18;
    uint64_t    unk20;
    uint64_t    unk28;
    uint64_t    unk30;
    uint64_t    unk38;
    uint64_t    unk40;
    uint64_t    unk48;
};

template void hkArrayBase<hknpMaterial>::removeAt(int index);
}   // namespace f4m_1414e2ab0

// @f4 0x1414e2b70
// hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1414e2b80 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e2b80
{
    uint32_t value;
};

struct HashTable_1414e2b80
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e2b80* hkArray_reserve(HashTable_1414e2b80* table, HashSlot_1414e2b80* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1414e1450*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_1414e1450*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e2b80

// @f4 0x1414e2bd0
// hkArray<hknpBodyId,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1414e2be0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1414e2be0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1414e2be0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414e2be0
template <>
void hkArray<Elem_1414e2be0, Alloc_1414e2be0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1414e2be0::get(), this, newCap, static_cast<int>(sizeof(Elem_1414e2be0)));
    }
    m_size = n;
}
}   // namespace f4m_1414e2be0

// @f4 0x1414e2c30
// hkArray<hknpMaterialId,hkContainerTempAllocator>::setSize   hkarray.h:348
namespace f4m_1414e2c40 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2c40 (void hkArray<struct hknpMaterialId,struct hkContainerTempAllocator>::setSize(int)); 0x1414d7140 (hkArrayUtil::_reserve)

struct hknpMaterialId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void setSize(int n);
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::setSize(int n)
{
    hkArrayBase<T>::_setSize(AllocatorType().get(this), n);
}

template void hkArray<hknpMaterialId, hkContainerTempAllocator>::setSize(int n);
}   // namespace f4m_1414e2c40

// @f4 0x1414e2c90
// hkArray<hknpMotionId,hkContainerTempAllocator>::setSize   hkarray.h:348
namespace f4m_1414e2ca0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1414e2ca0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem_1414e2ca0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414e2ca0
template <>
void hkArray<Elem_1414e2ca0, Alloc_1414e2ca0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1414e2ca0::get(), this, newCap, static_cast<int>(sizeof(Elem_1414e2ca0)));
    }
    m_size = n;
}
}   // namespace f4m_1414e2ca0
