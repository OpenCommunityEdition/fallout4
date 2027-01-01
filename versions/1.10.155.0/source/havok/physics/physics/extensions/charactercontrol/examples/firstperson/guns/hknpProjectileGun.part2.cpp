#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x141f8c6d0
// hknpGunProjectile::setHitListening   hknpprojectilegun.cpp:85
namespace f4m_141f8c6e0 {
void hknpWorld_enableBodyFlags(void* context, uint32_t id, uint32_t mask, uint32_t extra);
void hknpWorld_disableBodyFlags(void* context, uint32_t id, uint32_t mask, uint32_t extra);

struct Object_141f8c6e0
{
    bool IsEnabled() const { return (flags >> 2) & 1; }

    void hknpGunProjectile_setHitListening(void* context, bool enable);

    char pad00[0x10];
    uint8_t flags;      // 0x10
    char pad11[3];
    uint32_t id;        // 0x14
};

void Object_141f8c6e0::hknpGunProjectile_setHitListening(void* context, bool enable)
{
    if (enable != IsEnabled())
    {
        if (enable)
        {
            hknpWorld_enableBodyFlags(context, id, 0x80, 0);
            flags |= 4;
        }
        else
        {
            hknpWorld_disableBodyFlags(context, id, 0x80, 0);
            flags &= ~4;
        }
    }
}
}   // namespace f4m_141f8c6e0

// @f4 0x141f8c730
// hknpGunProjectile::addToWorld   hknpprojectilegun.cpp:43
namespace f4m_141f8c740 {
void* hknpWorld_enableBodyFlags(void* block, uint32_t size, uint32_t alignment, uint32_t flags);

// When bit 2 of the flags at +0x10 is set, runs hknpWorld_enableBodyFlags on the block (the object's size at +0x14, alignment
// 0x80) and returns its result; otherwise returns the block.
void* hknpGunProjectile_addToWorld(const char* object, void* block)
{
    if (object[0x10] & 4) {
        return hknpWorld_enableBodyFlags(block, *reinterpret_cast<const uint32_t*>(object + 0x14), 0x80, 0);
    }
    return block;
}
}   // namespace f4m_141f8c740

// @f4 0x141f8c7d0
// hknpGunProjectile::flyTrue   hknpprojectilegun.cpp:104
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f8c7e0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
struct hknpBodyId {
  unsigned m_value;
};
struct hknpActivationBehavior {
  enum Enum { ACTIVATE, DO_NOT_ACTIVATE };
};
struct hknpThreadSafetyCheck {
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  hkTransformf m_transform;
  char collisionAndMotion[80];
};
class hknpWorld {
  char managerHeader[32];
  hkArray<hknpBody> m_bodies;
  char managersAndSignals[1632];
  hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  const hkTransformf &getBodyTransform(hknpBodyId id) {
    m_threadSafetyCheck.acquireReadAccess();
    m_threadSafetyCheck.acquireReadAccess();
    const hknpBody &body = m_bodies[id.m_value];
    m_threadSafetyCheck.releaseReadAccess();
    m_threadSafetyCheck.releaseReadAccess();
    return body.m_transform;
  }
  const hkVector4f &getBodyLinearVelocity(hknpBodyId) const;
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
};
extern void hkRotationf_setAxisAngle(hkRotationf *, const hkVector4f &, float);
class hknpGunProjectile {
public:
  static void flyTrue(hknpWorld *, hknpBodyId, float, float);
};
// src: PC_PDB_2019 0x141f8c7e0
void hknpGunProjectile::flyTrue(hknpWorld *npWorld, hknpBodyId bodyId,
                                float minVelocity, float timeStep) {
  hkTransformf trans;
  trans = npWorld->getBodyTransform(bodyId);
  const hkVector4f &velocity = npWorld->getBodyLinearVelocity(bodyId);
  if (velocity.lengthSquared<3>().isGreater(
          hkSimdFloat32::fromFloat(minVelocity * minVelocity))) {
    hkVector4f direction;
    direction.load<4, HK_IO_SIMD_ALIGNED>(&velocity(0));
    direction.normalize<3>();
    hkVector4f cross;
    cross.setCross(direction, trans.getColumn(0));
    hkSimdFloat32 length = cross.length<3>();
    if (length.isGreater(hkSimdFloat32::fromFloat(0.00001f))) {
      cross.normalize<3>();
      hkRotationf rot, finalRot;
      hkRotationf_setAxisAngle(&rot, cross, length.getReal() * timeStep * -5.0f);
      finalRot.setMul(rot, trans.getRotation());
      trans.setRotation(finalRot);
      npWorld->setBodyTransform(bodyId, trans,
                                hknpActivationBehavior::DO_NOT_ACTIVATE);
    }
  }
}
}   // namespace f4m_141f8c7e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f8cac0
// hknpProjectileGun::hknpProjectileGun   hknpprojectilegun.cpp:141
namespace f4m_141f8cad0 {
extern const void* const DAT_142ea8e88[];
extern const char DAT_142ea8ef0[];

void hknpFirstPersonGun_ctor(void* object);
void* hknpWorld_getEventSignal(void* context, uint32_t index);
void hkSignal2_subscribe(void* signal, void* object, void* callback, const char* name);
void hknpProjectileGun_onContactImpulseEvent();

struct hknpFirstPersonGun
{
    const void* vtable;
    uint8_t pad08[0x38];
};

struct hknpWorld;

struct ProjectileArray
{
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct hknpProjectileGun : hknpFirstPersonGun
{
    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    uint8_t pad4c[4];
    ProjectileArray m_projectiles;
    hknpWorld* m_npWorld;

    hknpProjectileGun(hknpWorld* npWorld);
};

// src: PC_PDB_2019 0x141f8cad0
hknpProjectileGun::hknpProjectileGun(hknpWorld* npWorld)
{
    hknpFirstPersonGun_ctor(this);
    m_maxProjectiles = 5;
    m_reloadTime = 0.3f;
    vtable = DAT_142ea8e88;
    m_reload = 0.0f;
    (&m_projectiles.capacity)[0] = 0x80000000u;
    m_projectiles.data = nullptr;
    (&m_projectiles.size)[0] = 0;
    m_npWorld = npWorld;
    void* signal = hknpWorld_getEventSignal(npWorld, 3);
    hkSignal2_subscribe(signal, this, hknpProjectileGun_onContactImpulseEvent, DAT_142ea8ef0);
}
}   // namespace f4m_141f8cad0

// @f4 0x141f8cb80
// hknpProjectileGun::~hknpProjectileGun   hknpprojectilegun.cpp:156
namespace f4m_141f8cb90 {
class Allocator_141f8cb90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141f8cb90 hkContainerHeapAllocator_s_alloc;
extern void* DAT_142ea8e88;

void hknpProjectileGun_clearProjectiles(void* self);
void* hknpWorld_getEventSignal(void* handle, int type);
void hkSignal_unsubscribeAll(void* target, void* value);
void hknpFirstPersonGun_dtor(void* self);

struct ProjectileGun_141f8cb90 {
    void* vtable;                 
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* data;                   
    uint32_t unk58;
    int32_t count;                
    uint64_t unk60;
};

void hknpProjectileGun_dtor(ProjectileGun_141f8cb90* self)
{
    self->vtable = &DAT_142ea8e88;
    hknpProjectileGun_clearProjectiles(self);

    void* handle = reinterpret_cast<void*>(self->unk60);
    void* result = hknpWorld_getEventSignal(handle, 3);
    hkSignal_unsubscribeAll(result, self);

    int32_t count = self->count;
    self->unk58 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_141f8cb90* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(self->data, bytes);
    }
    self->data = 0;
    self->count = static_cast<int32_t>(0x80000000u);

    hknpFirstPersonGun_dtor(self);
}
}   // namespace f4m_141f8cb90

// @f4 0x141f8ccc0
// hknpProjectileGun::onContactImpulseEvent   hknpprojectilegun.cpp:291
namespace f4m_141f8ccd0 {
struct hknpEventHandlerInput;
struct hknpBodyId { unsigned int m_serialAndIndex; };

struct hknpEvent
{
	uint8_t unk00[8];
	hknpBodyId m_bodyIds[2];  // 08
};

class hknpWorld;

template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hknpProjectile
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void onHit(hknpWorld* world, const hknpEvent& event);  // 28
	uint8_t unk08[8];
	unsigned char m_flags;   // 10
	uint8_t pad11[3];
	hknpBodyId m_bodyId;     // 14
};

class hknpProjectileGun
{
public:
	void onContactImpulseEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
	uint8_t unk00[0x50];
	hkArray<hknpProjectile*> m_projectiles;  // 50
	hknpWorld* m_world;                      // 60
};

// src: PC_PDB_2019 0x141f8ccd0
void hknpProjectileGun::onContactImpulseEvent(const hknpEventHandlerInput&, const hknpEvent& event)
{
	const hknpBodyId bodyIdA = event.m_bodyIds[0];
	const hknpBodyId bodyIdB = event.m_bodyIds[1];
	for (int i = m_projectiles.m_size - 1; i >= 0; i--) {
		hknpProjectile* projectile = m_projectiles.m_data[i];
		const unsigned int id = projectile->m_bodyId.m_serialAndIndex;
		if (!(projectile->m_flags & 1) && (id == bodyIdA.m_serialAndIndex || id == bodyIdB.m_serialAndIndex))
			projectile->onHit(m_world, event);
	}
}
}   // namespace f4m_141f8ccd0

// @f4 0x141f8cd50
// hknpProjectileGun::clearProjectiles   hknpprojectilegun.cpp:165
namespace f4m_141f8cd60 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hknpWorld;

class hknpGunProjectile : public hkReferencedObject
{
public:
    void destroy(hknpWorld* world);
};

class hknpFirstPersonGun
{
public:
    virtual ~hknpFirstPersonGun();
    char pad[0x38];
};

class hknpProjectileGun : public hknpFirstPersonGun
{
public:
    void clearProjectiles();

    int m_maxProjectiles;
    float m_reloadTime;
    float m_reload;
    int pad4c;
    hknpGunProjectile** m_projectilesData;
    int m_projectilesSize;
    int m_projectilesCap;
    hknpWorld* m_npWorld;
};

// src: PC_PDB_2019 0x141f8cd60
void hknpProjectileGun::clearProjectiles()
{
    int n = m_projectilesSize;
    for (int i = 0; i < n; i++)
    {
        hknpGunProjectile* p = m_projectilesData[i];
        p->destroy(m_npWorld);
        p->removeReference();
    }
    m_projectilesSize = 0;
}
}   // namespace f4m_141f8cd60

// @f4 0x141f8cf90
// hknpProjectileGun::clearHitProjectiles   hknpprojectilegun.cpp:200
namespace f4m_141f8cfa0 {
// Clears bit 1 of the flags (+0x10) of every operator in the object's list (+0x50, count at +0x58).
void hknpProjectileGun_clearHitProjectiles(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        item[0x10] &= ~2;
    }
}
}   // namespace f4m_141f8cfa0

// @f4 0x141f8cfc0
// hknpProjectileGun::getFirstActiveProjectile   hknpprojectilegun.cpp:269
namespace f4m_141f8cfd0 {
// Returns the first operator in the object's list (+0x50, count at +0x58) that is not disabled (bit 0 of +0x10), or null.
char* hknpProjectileGun_getFirstActiveProjectile(const char* object)
{
    int64_t count = *reinterpret_cast<const int*>(object + 0x58);
    for (int64_t i = 0; i < count; ++i) {
        char* item = (*reinterpret_cast<char* const* const*>(object + 0x50))[i];
        if (!(item[0x10] & 1)) {
            return item;
        }
    }
    return 0;
}
}   // namespace f4m_141f8cfd0
