#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f93840
// hknpPhysicsSceneData::hknpPhysicsSceneData   hknpphysicsscenedata.cpp:22
namespace f4m_141f93850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea99c8[];

Object* hknpPhysicsSceneData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea99c8;
    return apArg1;
}
}   // namespace f4m_141f93850

// @f4 0x141f93ae0
// hknpPhysicsSceneData::getSystemByName   hknpphysicsscenedata.cpp:51
namespace f4m_141f93af0 {
struct Item_141f93af0 {
    uint8_t unk00[0x70];     
    uint64_t flags;          
};

struct Container_141f93af0 {
    uint8_t unk00[0x10];     
    Item_141f93af0** items;  
    int32_t count;           
};

int hkString_strCmp(uint64_t key, void* context);

Item_141f93af0* hknpPhysicsSceneData_getSystemByName(Container_141f93af0* container, void* context)
{
    for (int index = 0; index < container->count; ++index)
    {
        Item_141f93af0* item = container->items[index];
        uint64_t flags = item->flags & ~1ull;
        int result;
        if (flags != 0)
        {
            if (context == 0)
                continue;
            result = hkString_strCmp(flags, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return container->items[index];
    }
    return 0;
}
}   // namespace f4m_141f93af0

// @f4 0x141f93c20
// hknpPhysicsSceneData::getBodyCinfo   hknpphysicsscenedata.cpp:84
namespace f4m_141f93c30 {
struct Entry_141f93c30
{
    uint8_t unk00[0x40];
    void* data;                     
};

struct Container_141f93c30
{
    uint8_t unk00[0x40];
    Entry_141f93c30* entries;       
};

Container_141f93c30* hknpPhysicsSceneData_getBodySystem(void* self, int* index);

void* hknpPhysicsSceneData_getBodyCinfo(void* self, int index)
{
    Container_141f93c30* container = hknpPhysicsSceneData_getBodySystem(self, &index);
    if (container != 0)
    {
        long long idx = index;
        return (char*)container->entries + (idx * 3) * 32;
    }
    return 0;
}
}   // namespace f4m_141f93c30

// @f4 0x141f93c60
// hknpPhysicsSceneData::accessBodyCinfo   hknpphysicsscenedata.cpp:95
namespace f4m_141f93c70 {
// src: PC_PDB_2019 0x141f93c70

struct hknpBodyCinfo;

struct hknpBodyId
{
    unsigned int m_value;
};

class hknpPhysicsSceneData
{
public:
    const hknpBodyCinfo* getBodyCinfo(hknpBodyId bodyId) const;

    // Mutable access for the scene builder; the shape data itself is read-only
    // through the const accessor.
    hknpBodyCinfo* accessBodyCinfo(hknpBodyId bodyId);
};

hknpBodyCinfo* hknpPhysicsSceneData::accessBodyCinfo(hknpBodyId bodyId)
{
    return const_cast<hknpBodyCinfo*>(getBodyCinfo(bodyId));
}
}   // namespace f4m_141f93c70

// @f4 0x141f93c80
// hknpPhysicsSceneData::tryRemoveShape   hknpphysicsscenedata.cpp:128
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f93c90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?tryRemoveShape@hknpPhysicsSceneData@@QEAAXPEBVhknpShape@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSceneData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
struct hkAabb16;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkLocalFrame;
class hkRefCountedProperties;
struct hkSignal;
struct hkSlot;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpCdBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpContactSolverType;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpPhysicsSceneData;
class hknpPhysicsSystemData;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpRefWorldCinfo;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSurfaceVelocity;
struct hknpWorldCinfo;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSceneData : public hkReferencedObject
{
public:
	void tryRemoveShape(hknpShape const * shape);
	hkArray<hkRefPtr<hknpPhysicsSystemData>,hkContainerHeapAllocator> m_systemDatas;
	hknpRefWorldCinfo* m_worldCinfo;
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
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
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
void hknpPhysicsSceneData::tryRemoveShape(hknpShape const * shape) throw()
{
    for (int i = m_systemDatas.getSize() - 1; i >= 0; i--)
    {
        const hknpPhysicsSystemData* sd = m_systemDatas[i];
        const hkArray<hknpBodyCinfo,hkContainerHeapAllocator>& bodyCinfos = sd->m_bodyCinfos;
        for (int j = bodyCinfos.getSize() - 1; j >= 0; j--)
        {
            if (bodyCinfos[j].m_shape == shape)
            {
                return;
            }
        }
    }
    for (int i = m_systemDatas.getSize() - 1; i >= 0; i--)
    {
        hknpPhysicsSystemData* sd = m_systemDatas[i];
        int idx = sd->m_referencedObjects.indexOf(hkRefPtr<hkReferencedObject const>(shape));
        if (idx >= 0)
        {
            sd->m_referencedObjects.removeAt(idx);
        }
    }
}
}   // namespace f4m_141f93c90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f93e50
// hknpPhysicsSceneData::getBodySystem   hknpphysicsscenedata.cpp:100
namespace f4m_141f93e60 {
struct Segment_141f93e60 {
    uint8_t unk00[0x48];
    int32_t length;   
};

struct SegmentList_141f93e60 {
    uint8_t unk00[0x10];
    Segment_141f93e60** segments;   
    int32_t count;                  
};

Segment_141f93e60* hknpPhysicsSceneData_getBodySystem(SegmentList_141f93e60* list, int32_t* offset)
{
    int64_t count = list->count;
    int32_t target = *offset;
    int32_t base = 0;
    int64_t i = 0;
    if (count > 0) {
        Segment_141f93e60** entry = list->segments;
        do {
            Segment_141f93e60* segment = *entry;
            int32_t relative = target - base;
            int32_t length = segment->length;
            if (relative >= 0 && relative < length) {
                *offset = relative;
                return segment;
            }
            ++i;
            base += length;
            entry = entry + 1;
        } while (i < count);
    }
    return 0;
}
}   // namespace f4m_141f93e60

// @f4 0x141f93fe0
// hknpRefWorldCinfo::hknpRefWorldCinfo   hknpphysicsscenedata.h:25
namespace f4m_141f93ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e91ec0[];
void hknpWorldCinfo_ctor(void*);

void* hknpRefWorldCinfo_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e91ec0;
    hknpWorldCinfo_ctor(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141f93ff0

// @f4 0x141f94210
// hknpPhysicsSceneData::`scalar deleting destructor'
namespace f4m_141f94220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSceneData_dtor(void* self);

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

hkObj* target_141f94220(hkObj* self, uint32_t flags) {
    hknpPhysicsSceneData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f94220
