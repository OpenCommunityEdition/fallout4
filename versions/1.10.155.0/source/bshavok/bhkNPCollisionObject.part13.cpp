#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141d7f250
// bhkNPCollisionObject::IsbhkNPCollisionObject   bhknpcollisionobject.cpp:1078
namespace f4m_141d7f260 {
class bhkNPCollisionObject;

bhkNPCollisionObject* bhkNPCollisionObject_IsbhkNPCollisionObject(bhkNPCollisionObject* self)
{
    return self;
}
}   // namespace f4m_141d7f260

// @f4 0x141d7f260
// bhkNPCollisionObject::Getbhk   bhknpcollisionobject.cpp:632
namespace f4m_141d7f270 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* bhkNPCollisionObject_Getbhk(Obj* self) { return self->m_value; }
}   // namespace f4m_141d7f270

// @f4 0x141d7f270
// bhkNPCollisionObject::Getbhk   bhknpcollisionobject.cpp:648
namespace f4m_141d7f280 {
class bhkNPCollisionObject;
struct hknpBodyId { unsigned int value; };
class hknpThreadSafetyCheck { public: void acquireReadAccess(); void releaseReadAccess(); };
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct hknpBody {  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; bhkNPCollisionObject* userData; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.value)]; } };
class hknpBSWorld:public hknpWorld {};
class bhkNPCollisionObject { public: static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld,const hknpBodyId& aBodyId); };
// src: PC_PDB_2019 0x141d7f280
bhkNPCollisionObject* bhkNPCollisionObject::Getbhk(const hknpBSWorld* apWorld,const hknpBodyId& aBodyId) {
 if(!apWorld || aBodyId.value==0x7fffffff) return 0; return apWorld->getBody(aBodyId).userData;
}
}   // namespace f4m_141d7f280

// @f4 0x141d7f2e0
// bhkNPCollisionObject::Getbhk   bhknpcollisionobject.cpp:640
namespace f4m_141d7f2f0 {
struct EntryLock;

void hknpThreadSafetyCheck_acquireReadAccess(EntryLock* lock) throw();
void hknpThreadSafetyCheck_releaseReadAccess(EntryLock* lock) throw();

// Holds the lock for the lifetime of the object.
struct EntryLocker
{
    EntryLock* lock;

    explicit EntryLocker(EntryLock* held) : lock(held) { hknpThreadSafetyCheck_acquireReadAccess(lock); }
    ~EntryLocker() { hknpThreadSafetyCheck_releaseReadAccess(lock); }
};

// One 0x90-byte entry; only its value at 0x88 is read here.
struct Entry
{
    uint8_t pad00[0x88];
    void* value;  // 0x88
};

struct EntryLock
{
    uint8_t lockData[0x8];
};

// Entry table guarded by its lock at 0x690.
struct EntryTable
{
    uint8_t pad000[0x20];
    Entry* entries;  // 0x20
    uint8_t pad028[0x668];
    EntryLock lock;  // 0x690
};

struct TableOwner
{
    uint8_t pad00[0x60];
    EntryTable* table;  // 0x60
};

// Returns the value of the entry the handle names, or null for a missing owner, table or invalid handle.
void* bhkNPCollisionObject_Getbhk_2(TableOwner* owner, const int* handle)
{
    if (owner)
    {
        EntryTable* table = owner->table;
        if (table)
        {
            int index = *handle;
            if (index != 0x7fffffff)
            {
                Entry* entry;
                {
                    EntryLocker locker(&table->lock);
                    entry = &table->entries[index];
                }
                return entry->value;
            }
        }
    }
    return 0;
}
}   // namespace f4m_141d7f2f0

// @f4 0x141d7f360
// bhkNPCollisionObject::GetbhkNPCollisionObject   bhknpcollisionobject.cpp:655
namespace f4m_141d7f370 {
struct FUN_141d7f370_Object
{
    uint8_t unk00[0x100];
    void* unk_100;
};

struct FUN_141d7f370_Target
{
    void* vtable;
    uint8_t unk08[0xc8];
    void* func;
};

extern "C" int32_t bhkNPCollisionObject_GetbhkNPCollisionObject(FUN_141d7f370_Object* self)
{
    if (self != nullptr)
    {
        void* target = self->unk_100;
        if (target != nullptr)
        {
            FUN_141d7f370_Target* targetObj = (FUN_141d7f370_Target*)target;
            void** vtable = (void**)targetObj->vtable;
            typedef int32_t (*VFn)(void*);
            return ((VFn*)vtable)[0xc8 / 8](targetObj);
        }
    }

    return 0;
}
}   // namespace f4m_141d7f370

// @f4 0x141d7f390
// bhkNPCollisionObject::CreateInstance   bhknpcollisionobject.cpp:600
namespace f4m_141d7f3a0 {
struct __declspec(align(16)) Transform_141d7f3a0 { __m128 r0; __m128 r1; __m128 r2; union { __m128 r3; __m128i r3i; }; };

struct Body_141d7f3a0 { char pad[0x70]; __m128 r0; __m128 r1; __m128 r2; __m128 r3; };
struct Result_141d7f3a0 { char pad[0x88]; void* owner; };

extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;
extern __declspec(align(16)) const __m128 vBS2HkScaleSC;
extern __declspec(align(16)) const __m128i DirectX_g_XMIdentityR3;
extern __declspec(align(16)) const __m128 DAT_143828620;
extern __declspec(align(16)) const __m128 DAT_143828630;
extern __declspec(align(16)) const __m128 DAT_143828640;

void hkRotationf_renormalize(Transform_141d7f3a0* t);
bool bhkPhysicsSystem_HasInstanceInWorld(void* p);
void bhkPhysicsSystem_CreateInstance(void* p, void* arg, const Transform_141d7f3a0* t);
Result_141d7f3a0* bhkNPCollisionObject_AccessBody(void* self);

class Object_141d7f3a0
{
public:
    char pad00[0x10];
    Body_141d7f3a0* body;   // 0x10
    void* handle;           // 0x18 (unused)
    void* shape;            // 0x20
    void bhkNPCollisionObject_CreateInstance(void* arg);
};

void Object_141d7f3a0::bhkNPCollisionObject_CreateInstance(void* arg)
{
    if (shape) {
        if (!bhkPhysicsSystem_HasInstanceInWorld(shape)) {
            Transform_141d7f3a0 t;
            Body_141d7f3a0* b = body;
            if (b) {
                t.r0 = _mm_and_ps(b->r0, DirectX_g_XMMask3);
                t.r1 = _mm_and_ps(b->r1, DirectX_g_XMMask3);
                t.r2 = _mm_and_ps(b->r2, DirectX_g_XMMask3);
                t.r3i = _mm_or_si128(_mm_castps_si128(_mm_mul_ps(b->r3, vBS2HkScaleSC)), DirectX_g_XMIdentityR3);
                hkRotationf_renormalize(&t);
            } else {
                t.r0 = DAT_143828620;
                t.r1 = DAT_143828630;
                t.r2 = DAT_143828640;
                t.r3 = _mm_setzero_ps();
            }
            bhkPhysicsSystem_CreateInstance(shape, arg, &t);
        }
        bhkNPCollisionObject_AccessBody(this)->owner = this;
    }
}
}   // namespace f4m_141d7f3a0

// @f4 0x141d7f480
// bhkNPCollisionObject::hktoNiTransform   bhknpcollisionobject.cpp:49
namespace f4m_141d7f490 {
// Does nothing (an empty override or callback).
void bhkNPCollisionObject_hktoNiTransform()
{
}
}   // namespace f4m_141d7f490

// @f4 0x141d7f490
// bhkNPCollisionObject::NitohkTransform   bhknpcollisionobject.cpp:50
namespace f4m_141d7f4a0 {
// Does nothing (an empty override or callback).
void bhkNPCollisionObject_NitohkTransform()
{
}
}   // namespace f4m_141d7f4a0

// @f4 0x141d7f4a0
// bhkNPCollisionObject::ClearVelocities   bhknpcollisionobject.cpp:51
namespace f4m_141d7f4b0 {
// Does nothing (an empty override or callback).
void bhkNPCollisionObject_ClearVelocities()
{
}
}   // namespace f4m_141d7f4b0

// @f4 0x141d7f4b0
// bhkNPCollisionObject::AddToWorld   bhknpcollisionobject.cpp:492
namespace f4m_141d7f4c0 {
// src: PDB 1.10.155 bhkNPCollisionObject::AddToWorld

struct bhkPhysicsSystem {
    char pad[0x18];
    void* spSystemInstance;
};

struct hknpBSWorld;

struct bhkWorld {
    char pad[0x60];
    hknpBSWorld* spWorldNP;
};

struct __declspec(align(16)) hkVector4f {
    union {
        float v[4];
        __m128 m_quad;
        __m128i m_quad_i;
    };
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct __declspec(align(16)) hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpBodyId {
    uint32_t m_value;
};

struct hknpBody {
    char pad[0x88];
    uint64_t m_userData;
};

struct hknpBSWorld {
    char pad0[0x20];
    hknpBody* m_bodies;
    char pad1[0x690 - 0x28];
    char m_threadSafetyCheck;
};

struct bhkNPCollisionObject {
    void** __vftable;
    char pad_08[8];
    __m128* m_pkSceneObject;
    char pad_18[8];
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;

    void AddToWorld(bhkWorld* arWorld);
};

extern const __m128i DirectX_g_XMIdentityR3;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
extern const __m128 vBS2HkScaleSC;

bool bhkWorld_IsBodyAdded(bhkWorld* world, uint32_t bodyId);
void hknpThreadSafetyCheck_acquireWriteAccess(void* threadSafetyCheck);
void hknpThreadSafetyCheck_releaseWriteAccess(void* threadSafetyCheck);
void bhkPhysicsSystem_GetBodyId(bhkPhysicsSystem* system, hknpBodyId* bodyId, uint32_t bodyIdx);
void* bhkPhysicsSystem_getWorld(bhkPhysicsSystem* system);
void bhkPhysicsSystem_AddToWorld(bhkPhysicsSystem* system);
void bhkPhysicsSystem_ChangeWorld(bhkPhysicsSystem* system, bhkWorld* world, hkTransformf* transform);

void bhkNPCollisionObject::AddToWorld(bhkWorld* arWorld) {
    bhkPhysicsSystem* system = this->spSystem;
    hknpBSWorld* worldNP = arWorld->spWorldNP;

    if (system != nullptr && this->uiSystemBodyIdx != 0xFFFFFFFF) {
        if (system->spSystemInstance == nullptr) {
            ((void (__fastcall *)(bhkNPCollisionObject*))this->__vftable[45])(this);
        }
        if (bhkPhysicsSystem_getWorld(this->spSystem) != nullptr &&
            bhkPhysicsSystem_getWorld(this->spSystem) != worldNP) {
            hkTransformf initTransf;
            __m128* sceneObj = this->m_pkSceneObject;
            if (sceneObj != nullptr) {
                initTransf.m_rotation.m_col0.m_quad = _mm_and_ps(sceneObj[7], DirectX_g_XMMask3);
                initTransf.m_rotation.m_col1.m_quad = _mm_and_ps(sceneObj[8], DirectX_g_XMMask3);
                initTransf.m_rotation.m_col2.m_quad = _mm_and_ps(sceneObj[9], DirectX_g_XMMask3);
                _mm_store_si128((__m128i*)&initTransf.m_translation, _mm_or_si128(
                    _mm_castps_si128(_mm_mul_ps(sceneObj[10], vBS2HkScaleSC)),
                    DirectX_g_XMIdentityR3));
            } else {
                initTransf.m_rotation.m_col0.m_quad = DAT_143828620;
                initTransf.m_rotation.m_col1.m_quad = DAT_143828630;
                initTransf.m_rotation.m_col2.m_quad = DAT_143828640;
                initTransf.m_translation.m_quad = _mm_setzero_ps();
            }
            bhkPhysicsSystem_ChangeWorld(this->spSystem, arWorld, &initTransf);
        }
        if (worldNP != nullptr) {
            hknpBodyId bodyId;
            bhkPhysicsSystem_GetBodyId(this->spSystem, &bodyId, this->uiSystemBodyIdx);
            if (!bhkWorld_IsBodyAdded(arWorld, bodyId.m_value)) {
                bhkPhysicsSystem_AddToWorld(this->spSystem);
            }
            int64_t bodyIdx = (int32_t)bodyId.m_value;
            hknpThreadSafetyCheck_acquireWriteAccess(&worldNP->m_threadSafetyCheck);
            hknpBody* body = &worldNP->m_bodies[bodyIdx];
            hknpThreadSafetyCheck_releaseWriteAccess(&worldNP->m_threadSafetyCheck);
            body->m_userData = (uint64_t)this;
        }
    }
}
}   // namespace f4m_141d7f4c0

// @f4 0x141d7f630
// bhkNPCollisionObject::RemoveFromWorld   bhknpcollisionobject.cpp:524
namespace f4m_141d7f640 {
struct Part;
void bhkPhysicsSystem_RemoveFromWorld(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    void bhkNPCollisionObject_RemoveFromWorld();
};

// Hands the part on when there is one.
void Owner::bhkNPCollisionObject_RemoveFromWorld()
{
    if (part)
        bhkPhysicsSystem_RemoveFromWorld(part);
}
}   // namespace f4m_141d7f640

// @f4 0x141d7f650
// bhkNPCollisionObject::GetBody   bhknpcollisionobject.cpp:532
namespace f4m_141d7f660 {
// src: PC_PDB_2019 0x141d7f660 (bhkNPCollisionObject::GetBody, BSHavok/bhkNPCollisionObject.cpp)
// The physics body of a collision object: its system's body id, looked up in the world's body array under the
// world's read access check; null without a world or with an invalid id.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    enum { INVALID_VALUE = 0x7fffffff };

    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != INVALID_VALUE; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: PC_PDB_2019 (hknpBody, 0x90 bytes; no field is read here)
class hknpBody
{
    char m_data[0x90];
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[(int)aBodyId.m_serialAndIndex];
    }

    char m_pad[0x20];
    const hknpBody* m_bodies;                           // 0x020, hkArray<hknpBody> data
    char m_pad2[0x668];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;

    char m_pad[0x20];
    bhkPhysicsSystem* spSystem;         // 0x20, NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;       // 0x28
};

const hknpBody* bhkNPCollisionObject::GetBody() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID_VALUE);
    if (spSystem->getWorld() && bodyId.isValid())
        return &spSystem->getWorld()->getBody(bodyId);
    return 0;
}
}   // namespace f4m_141d7f660

// @f4 0x141d7f700
// bhkNPCollisionObject::AccessBody   bhknpcollisionobject.cpp:550
namespace f4m_141d7f710 {
// src: PC_PDB_2019 0x141d7f660 (bhkNPCollisionObject::AccessBody, BSHavok/bhkNPCollisionObject.cpp)
// The physics body of a collision object: its system's body id, looked up in the world's body array under the
// world's read access check; null without a world or with an invalid id.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    enum { INVALID_VALUE = 0x7fffffff };

    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != INVALID_VALUE; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: PC_PDB_2019 (hknpBody, 0x90 bytes; no field is read here)
class hknpBody
{
    char m_data[0x90];
};

// src: Havok (scoped read access on a thread safety check)
class hknpWriteAccessScope
{
public:
    hknpWriteAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireWriteAccess(); }
    ~hknpWriteAccessScope() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    hknpBody& getBody(hknpBodyId aBodyId)
    {
        hknpWriteAccessScope scope(m_threadSafetyCheck);
        return const_cast<hknpBody&>(m_bodies[(int)aBodyId.m_serialAndIndex]);
    }

    char m_pad[0x20];
    const hknpBody* m_bodies;                           // 0x020, hkArray<hknpBody> data
    char m_pad2[0x668];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    hknpBody* AccessBody() const;

    char m_pad[0x20];
    bhkPhysicsSystem* spSystem;         // 0x20, NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;       // 0x28
};

hknpBody* bhkNPCollisionObject::AccessBody() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(hknpBodyId::INVALID_VALUE);
    if (spSystem->getWorld() && bodyId.isValid())
        return &spSystem->accessWorld()->getBody(bodyId);
    return 0;
}
}   // namespace f4m_141d7f710

// @f4 0x141d7f7b0
// bhkNPCollisionObject::GetBodyId   bhknpcollisionobject.cpp:544
namespace f4m_141d7f7c0 {
struct IndexedSource_141d7f7c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
    uint32_t sourceKey;
};

uint32_t* bhkPhysicsSystem_GetBodyId(void* source, uint32_t* outValue, uint32_t key);

uint32_t* bhkNPCollisionObject_GetBodyId(IndexedSource_141d7f7c0* self, uint32_t* result)
{
    uint32_t localValue;
    uint32_t* found;

    if (self->source != 0)
    {
        found = bhkPhysicsSystem_GetBodyId(self->source, &localValue, self->sourceKey);
    }
    else
    {
        localValue = 0x7fffffff;
        found = &localValue;
    }

    *result = *found;
    return result;
}
}   // namespace f4m_141d7f7c0

// @f4 0x141d7f800
// bhkNPCollisionObject::GetShape   bhknpcollisionobject.cpp:978
namespace f4m_141d7f810 {
extern "C" void* bhkPhysicsSystem_getWorld(void* self);
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" void* bhkPhysicsSystem_GetBodyCinfo(void* self, uint32_t index);

struct Cls_141d7f810 {
    uint8_t unk00[0x20];
    void* ptr20;
    uint32_t unk28;
};

extern "C" void* bhkNPCollisionObject_GetShape(Cls_141d7f810* self)
{
    void* result = bhkPhysicsSystem_getWorld(self->ptr20);
    if (result != nullptr) {
        void* p = bhkNPCollisionObject_GetBody(self);
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x48);
    }
    void* p = bhkPhysicsSystem_GetBodyCinfo(self->ptr20, self->unk28);
    return *reinterpret_cast<void**>(p);
}
}   // namespace f4m_141d7f810

// @f4 0x141d7f850
// bhkNPCollisionObject::GetWorld   bhknpcollisionobject.cpp:1003
namespace f4m_141d7f860 {
struct Part;
int bhkPhysicsSystem_getWorld(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    int bhkNPCollisionObject_GetWorld();
};

// Hands the part on when there is one.
int Owner::bhkNPCollisionObject_GetWorld()
{
    if (part)
        return bhkPhysicsSystem_getWorld(part);
    return 0;
}
}   // namespace f4m_141d7f860

// @f4 0x141d7f870
// bhkNPCollisionObject::AccessWorld   bhknpcollisionobject.cpp:1010
namespace f4m_141d7f880 {
struct Part;
int bhkPhysicsSystem_accessWorld(Part* part);

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    int bhkNPCollisionObject_AccessWorld();
};

// Hands the part on when there is one.
int Owner::bhkNPCollisionObject_AccessWorld()
{
    if (part)
        return bhkPhysicsSystem_accessWorld(part);
    return 0;
}
}   // namespace f4m_141d7f880

// @f4 0x141d7f890
// bhkNPCollisionObject::GetLinearVelocity   bhknpcollisionobject.cpp:662
namespace f4m_141d7f8a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

struct Object2
{
    int m0;
};

struct Object3
{
    __m128 m0;
};

struct Object4
{
    __m128 m0;
};

Object3* hknpWorld_getBodyLinearVelocity(void*, int);
Object2* bhkPhysicsSystem_GetBodyId(void*, void*, int);
void* bhkPhysicsSystem_getWorld(void*);

bool bhkNPCollisionObject_GetLinearVelocity(Object* apArg1, Object4* apArg2)
{
    int tmp;
    void* result = bhkPhysicsSystem_getWorld(apArg1->m20);
    if (result != 0)
    {
        Object2* value4;
        if (apArg1->m20 != 0)
        {
            Object2* result2 = (Object2*)(bhkPhysicsSystem_GetBodyId(apArg1->m20, &tmp, apArg1->m28));
            value4 = result2;
        }
        else
        {
            tmp = 0x7fffffff;
            value4 = (Object2*)&tmp;
        }
        int value5 = value4->m0;
        void* result3 = bhkPhysicsSystem_getWorld(apArg1->m20);
        Object3* result4 = (Object3*)(hknpWorld_getBodyLinearVelocity(result3, value5));
        apArg2->m0 = result4->m0;
        return true;
    }
    return false;
}
}   // namespace f4m_141d7f8a0

// @f4 0x141d7f920
// bhkNPCollisionObject::SetLinearVelocity   bhknpcollisionobject.cpp:674
namespace f4m_141d7f930 {
// Returns the current object, or NULL when the context has none.  src: reasoned name
extern "C" void* bhkPhysicsSystem_getWorld(void* context);

// Writes the context's current limit into the supplied slot and returns that slot.  src: reasoned name
extern "C" int* bhkPhysicsSystem_GetBodyId(void* context, int* value, uint32_t flags);

// Returns the object associated with the context.  src: reasoned name
extern "C" void* bhkPhysicsSystem_accessWorld(void* context);

// Applies the limit and callback to the object.  src: reasoned name
extern "C" void hknpBSWorld_setBodyLinearVelocity(void* object, int value, void* callback);

// The context: the object at 0x20 and a flag at 0x28.  src: reasoned name
struct LookupContext {
    char pad00[0x20];
    void* object;     // 0x20
    uint32_t flags;   // 0x28
};

// Applies the context's limit to its object when the context is available.  src: reasoned name
bool ApplyContextLimit(LookupContext* self, void* callback)
{
    if (bhkPhysicsSystem_getWorld(self->object) != NULL)
    {
        int value;
        int* valuePtr;
        if (self->object != NULL)
        {
            valuePtr = bhkPhysicsSystem_GetBodyId(self->object, &value, self->flags);
        }
        else
        {
            value = 0x7fffffff;
            valuePtr = &value;
        }

        int limit = *valuePtr;
        void* object = bhkPhysicsSystem_accessWorld(self->object);
        hknpBSWorld_setBodyLinearVelocity(object, limit, callback);
        return true;
    }

    return false;
}
}   // namespace f4m_141d7f930

// @f4 0x141d7f9b0
// bhkNPCollisionObject::GetAngularVelocity   bhknpcollisionobject.cpp:686
namespace f4m_141d7f9c0 {
// The number of a body in a physics world; 0x7FFFFFFF means no body.
struct BodyId {
    BodyId() {}
    explicit BodyId(uint32_t number) : value(number) {}

    uint32_t value;
};

struct PhysicsWorld {
    void hknpWorld_getBodyAngularVelocity(BodyId body, void* argument);
};

struct PhysicsSystem {
    PhysicsWorld* bhkPhysicsSystem_getWorld();
    BodyId bhkPhysicsSystem_GetBodyId(uint32_t index);
};

struct BodyHolder {
    bool bhkNPCollisionObject_GetAngularVelocity(void* argument);

    // The id of the held body, or the invalid id when there is no system.
    BodyId GetBodyId() const { return system ? system->bhkPhysicsSystem_GetBodyId(bodyIndex) : BodyId(0x7FFFFFFF); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PhysicsSystem* system;
    uint32_t bodyIndex;
};

// Applies the argument to the held body in its world. Returns false when the system is not in a world.
bool BodyHolder::bhkNPCollisionObject_GetAngularVelocity(void* argument)
{
    if (system->bhkPhysicsSystem_getWorld()) {
        BodyId body = GetBodyId();
        system->bhkPhysicsSystem_getWorld()->hknpWorld_getBodyAngularVelocity(body, argument);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7f9c0

// @f4 0x141d7fa40
// bhkNPCollisionObject::SetAngularVelocity   bhknpcollisionobject.cpp:698
namespace f4m_141d7fa50 {
extern void* bhkPhysicsSystem_getWorld(void* object);
extern int* bhkPhysicsSystem_GetBodyId(void* object, int* result, int index);
extern void* bhkPhysicsSystem_accessWorld(void* object);
extern void hknpBSWorld_setBodyAngularVelocity(void* world, int bodyId, const void* velocity);

struct RigidBodyOwner {
    uint8_t pad00[0x20];
    void* body;     // +0x20
    int bodyIndex;  // +0x28
};

bool bhkNPCollisionObject_SetAngularVelocity(RigidBodyOwner* self, const void* velocity)
{
    if (bhkPhysicsSystem_getWorld(self->body))
    {
        int fallback;
        int* id;
        if (self->body)
            id = bhkPhysicsSystem_GetBodyId(self->body, &fallback, self->bodyIndex);
        else {
            fallback = 0x7fffffff;
            id = &fallback;
        }
        int bodyId = *id;

        hknpBSWorld_setBodyAngularVelocity(bhkPhysicsSystem_accessWorld(self->body), bodyId, velocity);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fa50

// @f4 0x141d7fad0
// bhkNPCollisionObject::GetVelocity   bhknpcollisionobject.cpp:711
namespace f4m_141d7fae0 {
// bhkNPCollisionObject_GetVelocity: when the node resolves to a target, dispatches to it with the node's id (or
// the invalid id 0x7FFFFFFF without a node) and the two arguments.

struct DispatchID
{
    DispatchID() {}
    explicit DispatchID(unsigned int a_value) : value(a_value) {}

    unsigned int value;
};

struct DispatchTarget
{
    void hknpWorld_getBodyVelocity(unsigned int a_id, void* a_arg1, void* a_arg2);
};

struct DispatchNode
{
    DispatchTarget* bhkPhysicsSystem_getWorld();
    DispatchID bhkPhysicsSystem_GetBodyId(unsigned int a_index);
};

DispatchTarget* bhkPhysicsSystem_getWorld(DispatchNode* a_node);

struct NodeDispatcher
{
    bool bhkNPCollisionObject_GetVelocity(void* a_arg1, void* a_arg2);

    unsigned char pad00[0x20];
    DispatchNode* node;
    unsigned int index;
};

bool NodeDispatcher::bhkNPCollisionObject_GetVelocity(void* a_arg1, void* a_arg2)
{
    if (bhkPhysicsSystem_getWorld(node)) {
        DispatchID id = node ? node->bhkPhysicsSystem_GetBodyId(index) : DispatchID(0x7fffffff);
        bhkPhysicsSystem_getWorld(node)->hknpWorld_getBodyVelocity(id.value, a_arg1, a_arg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fae0

// @f4 0x141d7fb70
// bhkNPCollisionObject::SetVelocity   bhknpcollisionobject.cpp:724
namespace f4m_141d7fb80 {
struct ObjectID
{
    uint32_t value;

    ObjectID() : value(0x7FFFFFFF) {}
    ObjectID(const ObjectID& other) : value(other.value) {}
};

struct Inner
{
    ObjectID bhkPhysicsSystem_GetBodyId(uint32_t key);
};

struct Target;

void* bhkPhysicsSystem_getWorld(Inner* inner);
Target* bhkPhysicsSystem_accessWorld(Inner* inner);
void hknpBSWorld_setBodyVelocity(Target* target, uint32_t id, void* arg1, void* arg2);

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner* inner;  // 20
    uint32_t key;  // 28
};

bool bhkNPCollisionObject_SetVelocity(Owner* self, void* arg1, void* arg2)
{
    if (bhkPhysicsSystem_getWorld(self->inner))
    {
        uint32_t id = (self->inner ? self->inner->bhkPhysicsSystem_GetBodyId(self->key) : ObjectID()).value;
        hknpBSWorld_setBodyVelocity(bhkPhysicsSystem_accessWorld(self->inner), id, arg1, arg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fb80

// @f4 0x141d7fc10
// bhkNPCollisionObject::GetPreviousLinearVelocity   bhknpcollisionobject.cpp:736
namespace f4m_141d7fc20 {
struct hknpBodyId
{
    int m_serialAndIndex;

    hknpBodyId()
        : m_serialAndIndex(0x7fffffff)
    {
    }
};

struct hknpMotionId
{
    int m_value;
};

struct hknpThreadSafetyCheck
{
    void hknpThreadSafetyCheck_acquireReadAccess() const throw();
    void hknpThreadSafetyCheck_releaseReadAccess() const throw();

    uint64_t unk00;
    uint64_t unk08;
};

struct hknpReadLock
{
    hknpThreadSafetyCheck* m_check;
    hknpReadLock(const hknpThreadSafetyCheck* check) : m_check(const_cast<hknpThreadSafetyCheck*>(check))
    {
        m_check->hknpThreadSafetyCheck_acquireReadAccess();
    }
    ~hknpReadLock()
    {
        m_check->hknpThreadSafetyCheck_releaseReadAccess();
    }
};

struct hknpBody
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    hknpMotionId m_motionId;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct hknpMotion
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hkVector4f m_previousLinearVelocity;
    uint64_t unk70;
    uint64_t unk78;
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId aId) const
    {
        hknpReadLock lock(&m_threadSafetyCheck);
        return m_bodies[aId.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId aMotionId) const
    {
        hknpReadLock lock(&m_threadSafetyCheck);
        return m_motions[aMotionId.m_value];
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hknpBody* m_bodies;
    uint64_t unk28[23];
    hknpMotion* m_motions;
    uint64_t unke8[181];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* bhkPhysicsSystem_getWorld() const;
    hknpBodyId bhkPhysicsSystem_GetBodyId(unsigned int auiIndex) const;
};

class bhkNPCollisionObject
{
public:
    bool bhkNPCollisionObject_GetPreviousLinearVelocity(hkVector4f& arLinVel) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

bool bhkNPCollisionObject::bhkNPCollisionObject_GetPreviousLinearVelocity(hkVector4f& arLinVel) const
{
    if (spSystem->bhkPhysicsSystem_getWorld())
    {
        hknpBodyId bodyId = spSystem ? spSystem->bhkPhysicsSystem_GetBodyId(uiSystemBodyIdx) : hknpBodyId();
        const hknpBody& body = spSystem->bhkPhysicsSystem_getWorld()->getBody(bodyId);
        const hknpMotion& motion = spSystem->bhkPhysicsSystem_getWorld()->getMotion(body.m_motionId);
        arLinVel = motion.m_previousLinearVelocity;
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fc20

// @f4 0x141d7fd00
// bhkNPCollisionObject::GetPreviousAngularVelocity   bhknpcollisionobject.cpp:749
namespace f4m_141d7fd10 {
class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

struct hknpBodyId
{
    hknpBodyId() {}
    hknpBodyId(int value) : m_value(value) {}

    int m_value;
};

struct hknpMotionId
{
    int m_value;
};

struct hknpBody
{
    uint8_t unk00[0x68];
    hknpMotionId m_motionId;
    uint8_t unk6C[0x24];
};

struct hknpMotion
{
    uint8_t unk00[0x70];
    hkVector4f m_previousStepAngularVelocity;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBSWorld
{
public:
    const hknpBody& GetBody(hknpBodyId id) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[id.m_value];
    }

    const hknpMotion& GetMotion(hknpMotionId id) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_motions[id.m_value];
    }

    uint8_t unk00[0x20];
    hknpBody* m_bodies;
    uint8_t unk28[0xb8];
    hknpMotion* m_motions;
    uint8_t unkE8[0x5a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class bhkNPCollisionObjectBase
{
public:
    const void* const* vtable;
    uint32_t refCount;
    void* sceneObject;
    uint64_t unk18;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const { return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff); }

    bool GetPreviousAngularVelocity(hkVector4f& arAngVel) const;

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d7fd10
bool bhkNPCollisionObject::GetPreviousAngularVelocity(hkVector4f& arAngVel) const
{
    if (spSystem->getWorld())
    {
        const hknpBody& body = spSystem->getWorld()->GetBody(GetBodyId());
        const hknpMotion& motion = spSystem->getWorld()->GetMotion(body.m_motionId);
        arAngVel = motion.m_previousStepAngularVelocity;
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fd10

// @f4 0x141d7fdf0
// bhkNPCollisionObject::ApplyLinearImpulse   bhknpcollisionobject.cpp:786
namespace f4m_141d7fe00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

struct Object2
{
    int m0;
};

void hknpBSWorld_applyBodyLinearImpulse(void*, int, void*);
Object2* bhkPhysicsSystem_GetBodyId(void*, void*, int);
void* bhkPhysicsSystem_accessWorld(void*);
void* bhkPhysicsSystem_getWorld(void*);

bool bhkNPCollisionObject_ApplyLinearImpulse(Object* apArg1, void* apArg2)
{
    int tmp;
    void* result = bhkPhysicsSystem_getWorld(apArg1->m20);
    if (result != 0)
    {
        Object2* value4;
        if (apArg1->m20 != 0)
        {
            Object2* result2 = (Object2*)(bhkPhysicsSystem_GetBodyId(apArg1->m20, &tmp, apArg1->m28));
            value4 = result2;
        }
        else
        {
            tmp = 0x7fffffff;
            value4 = (Object2*)&tmp;
        }
        int value5 = value4->m0;
        void* result3 = bhkPhysicsSystem_accessWorld(apArg1->m20);
        hknpBSWorld_applyBodyLinearImpulse(result3, value5, apArg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fe00

// @f4 0x141d7fe80
// bhkNPCollisionObject::ApplyAngularImpulse   bhknpcollisionobject.cpp:798
namespace f4m_141d7fe90 {
class NiAVObject;
class NiCollisionObject : public NiObject {
protected:
    NiAVObject* m_pkSceneObject;
};
template <class T, class Owner> class NiTFlags {
    T m_value;
};
class bhkNPCollisionObjectBase : public NiCollisionObject {
protected:
    NiTFlags<unsigned short, bhkNPCollisionObjectBase> flags;
};
template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() : hkHandle(InvalidValue) {}
};

class hknpWorld {};
class hknpBSWorld : public hknpWorld {
public:
    // Applies the world's angular impulse, then defers activation for a pending body.
    void hknpBSWorld_applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& impulse);
};
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    bool ApplyAngularImpulse(const hkVector4f& impulse);
    hknpBodyId GetBodyId() const
    {
        return system ? system->GetBodyId(bodyIndex) : hknpBodyId();
    }
private:
    NiPointer<bhkPhysicsSystem> system;
    unsigned int bodyIndex;
};

// src: PC_PDB_2019 0x141d7fe90
bool bhkNPCollisionObject::ApplyAngularImpulse(const hkVector4f& impulse)
{
    if (system->getWorld()) {
        system->accessWorld()->hknpBSWorld_applyBodyAngularImpulse(GetBodyId(), impulse);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7fe90

// @f4 0x141d7ff10
// bhkNPCollisionObject::ApplyPointImpulseAt   bhknpcollisionobject.cpp:811
namespace f4m_141d7ff20 {
struct ObjectID_141d7ff20
{
    uint32_t value;

    ObjectID_141d7ff20() : value(0x7FFFFFFF) {}
    ObjectID_141d7ff20(const ObjectID_141d7ff20& other) : value(other.value) {}
};

struct Inner
{
    ObjectID_141d7ff20 bhkPhysicsSystem_GetBodyId(uint32_t key);
};

struct Target;

void* bhkPhysicsSystem_getWorld(Inner* inner);
Target* bhkPhysicsSystem_accessWorld(Inner* inner);
void hknpBSWorld_applyBodyImpulseAt(Target* target, uint32_t id, void* arg1, void* arg2);

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner* inner;  // 20
    uint32_t key;  // 28
};

bool bhkNPCollisionObject_ApplyPointImpulseAt(Owner* self, void* arg1, void* arg2)
{
    if (bhkPhysicsSystem_getWorld(self->inner))
    {
        uint32_t id = (self->inner ? self->inner->bhkPhysicsSystem_GetBodyId(self->key) : ObjectID_141d7ff20()).value;
        hknpBSWorld_applyBodyImpulseAt(bhkPhysicsSystem_accessWorld(self->inner), id, arg1, arg2);
        return true;
    }
    return false;
}
}   // namespace f4m_141d7ff20

// @f4 0x141d80340
// bhkNPCollisionObject::SetTransform   bhknpcollisionobject.cpp:774
namespace f4m_141d80350 {
struct hknpBodyId { hknpBodyId() : value(0x7fffffff) {} uint32_t value; };
struct hknpActivationBehavior { enum Enum { KEEP_ACTIVATION = 0, ACTIVATE = 1 }; };
class hkTransformf { public: char pad[64]; };

class hknpBSWorld
{
public:
    void setBodyTransform(hknpBodyId id, const hkTransformf& t, hknpActivationBehavior::Enum b);
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int idx) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    char pad00[0x20];
    bhkPhysicsSystem* spSystem;   // 0x20
    unsigned int uiSystemBodyIdx; // 0x28

    bool SetTransform(const hkTransformf& arTransf);
};

// src: PC_PDB_2019 0x141d80350
bool bhkNPCollisionObject::SetTransform(const hkTransformf& arTransf)
{
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
        spSystem->accessWorld()->setBodyTransform(id, arTransf, hknpActivationBehavior::ACTIVATE);
        return true;
    }
    return false;
}
}   // namespace f4m_141d80350

// @f4 0x141d803d0
// bhkNPCollisionObject::GetMass   bhknpcollisionobject.cpp:938
namespace f4m_141d803e0 {
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int v) : m_value(v) {}
    bool operator==(const hknpBodyId& o) const { return m_value == o.m_value; }
    unsigned int m_value;
};

class hknpThreadSafetyCheck
{
public:
    class ReadAccess
    {
    public:
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    private:
        ReadAccess& operator=(const ReadAccess&);
    };

    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    uint32_t unk2C[21];

    hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkSimdFloat32 getMass() const
    {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};

struct hknpMotionId
{
    int m_value;
};

class hknpBody
{
public:
    uint64_t unk00[13];
    hknpMotionId m_motionId;
};

class hknpBSWorld
{
public:
    const hknpMotion& getMotion(hknpMotionId id) const
    {
        hknpThreadSafetyCheck::ReadAccess check(m_threadSafetyCheck);
        return m_motions[id.m_value];
    }

    uint64_t unk00[28];
    hknpMotion* m_motions;
    uint64_t unkE8[181];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const;
};

class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    float GetMassFromSystemData() const;
    float GetMass() const;

    const bhkPhysicsSystem* GetSystem() const { return spSystem; }

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }

    uint64_t unk00[4];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d803e0
float bhkNPCollisionObject::GetMass() const
{
    float mass = 0.0f;
    if (spSystem->getWorld())
    {
        const hknpMotion& motion = GetSystem()->getWorld()->getMotion(GetBody()->m_motionId);
        if (motion.m_firstAttachedBodyId == GetBodyId())
        {
            mass = motion.getMass().getReal();
        }
    }
    else
    {
        mass = GetMassFromSystemData();
    }
    return mass;
}
}   // namespace f4m_141d803e0

// @f4 0x141d804d0
// bhkNPCollisionObject::SetMass   bhknpcollisionobject.cpp:965
namespace f4m_141d804e0 {
struct hknpMotionId {
    uint32_t m_value;
};

class hknpBody {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    hknpMotionId m_motionId;
};

class hknpMotion {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    hkHalf m_inverseInertiaAndMass[4];
};

class hknpBSWorld {
public:
    hknpMotion& accessMotion(hknpMotionId aId);
};

class bhkPhysicsSystem {
public:
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class bhkNPCollisionObjectBase {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    NiPointer<bhkPhysicsSystem> spSystem;
    uint32_t uiSystemBodyIdx;

    const hknpBody* GetBody() const;
    bool SetMass(float afMass);
};

// src: PC_PDB_2019 0x141d804e0
bool bhkNPCollisionObject::SetMass(float afMass) {
    if (spSystem->getWorld()) {
        float fInvMass = afMass > 0.0f ? (1.0f / afMass) : 0.0f;
        hkSimdFloat32 invMass;
        invMass.m_real = _mm_set1_ps(fInvMass);
        hknpMotion& rMotion = spSystem->accessWorld()->accessMotion(GetBody()->m_motionId);

        hkVector4f invInertia;
        invInertia.load<4>(rMotion.m_inverseInertiaAndMass);
        hkSimdFloat32 oldInvMass = invInertia.getComponent<3>();
        hkSimdFloat32 scale;
        scale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(oldInvMass);
        scale.mul(invMass);
        invInertia.mul(scale);
        invInertia.setComponent<3>(invMass);
        invInertia.store<4, HK_IO_NATIVE_ALIGNED, HK_ROUND_NEAREST>(rMotion.m_inverseInertiaAndMass);
        return true;
    }
    return false;
}
}   // namespace f4m_141d804e0

// @f4 0x141d80630
// bhkNPCollisionObject::GetCollisionFilterInfo   bhknpcollisionobject.cpp:565
namespace f4m_141d80640 {
// src: PC_PDB_2019 0x141d80640
// BSHavok/bhkNPCollisionObject.cpp: the filter comes from the live body when the system is in a world,
// otherwise from the system's body construction info.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(uint32_t aValue) : m_serialAndIndex(aValue) {}
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    char m_pad[0x44];
    uint32_t m_collisionFilterInfo;     // 0x44
    char m_pad2[0x48];
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: Havok (hknpBodyCinfo, reduced)
struct hknpBodyCinfo
{
    char m_pad[0x14];
    uint32_t m_collisionFilterInfo;     // 0x14
};

// src: PC_PDB_2019 (bhkPhysicsSystem, reduced)
class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    const hknpBSWorld* getWorld() const;
    const hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(unsigned int auiIndex) const;
};

// src: Gamebryo (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced)
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;

    char m_pad[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

CFilter bhkNPCollisionObject::GetCollisionFilterInfo() const
{
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    if (spSystem)
    {
        if (bodyId.isValid() && spSystem->getWorld())
        {
            return CFilter(spSystem->getWorld()->getBody(bodyId).m_collisionFilterInfo);
        }
        return CFilter(spSystem->bhkPhysicsSystem_GetBodyCinfo(uiSystemBodyIdx)->m_collisionFilterInfo);
    }
    return CFilter(0xffffffff);
}
}   // namespace f4m_141d80640

// @f4 0x141d80730
// bhkNPCollisionObject::SetCollisionFilterInfo   bhknpcollisionobject.cpp:583
namespace f4m_141d80740 {
class NiAVObject;
class NiCollisionObject : public NiObject {
protected:
    NiAVObject* m_pkSceneObject;
};
template <class T, class Owner> class NiTFlags {
    T m_value;
};
class bhkNPCollisionObjectBase : public NiCollisionObject {
protected:
    NiTFlags<unsigned short, bhkNPCollisionObjectBase> flags;
};
template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    hknpBodyId() : hkHandle(InvalidValue) {}
};

class CFilter {
public:
    unsigned int uiFilter;
};
class hknpWorld {
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES };
};
class hknpBSWorld : public hknpWorld {
public:
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, hkUint32 info, RebuildCachesMode mode);
};
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    virtual bool SetCollisionFilterInfo(CFilter filter);
    hknpBodyId GetBodyId() const
    {
        return system ? system->GetBodyId(bodyIndex) : hknpBodyId();
    }
private:
    NiPointer<bhkPhysicsSystem> system;
    unsigned int bodyIndex;
};

// src: PC_PDB_2019 0x141d80740
bool bhkNPCollisionObject::SetCollisionFilterInfo(CFilter filter)
{
    const hknpBodyId bodyId = GetBodyId();
    if (!bodyId.isValid() || !system->getWorld())
        return false;
    system->accessWorld()->setBodyCollisionFilterInfo(bodyId, filter.uiFilter, hknpWorld::REBUILD_COLLISION_CACHES);
    return true;
}
}   // namespace f4m_141d80740

// @f4 0x141d80860
// bhkNPCollisionObject::IsTrigger   bhknpcollisionobject.cpp:871
namespace f4m_141d80870 {
struct Item_141d80870
{
    char pad00[0x70];
    uint16_t index;             // 0x70
};

struct Row_141d80870
{
    char pad00[0x10];
    uint8_t flag;               // 0x10
    char pad11[0x3f];
};

struct Table_141d80870
{
    char pad00[0x28];
    Row_141d80870* rows;        // 0x28
};

struct Context_141d80870
{
    char pad00[0x5c8];
    Table_141d80870* table;     // 0x5c8
    char pad5d0[0xc0];
    char lock[1];               // 0x690
};

struct Info_141d80870
{
    char pad00[0x12];
    uint16_t id;                // 0x12
};

class Owner_141d80870
{
public:
    bool bhkNPCollisionObject_IsTrigger();

    char pad00[0x20];
    void* source;               // 0x20
    uint32_t key;               // 0x28
};

Context_141d80870* bhkPhysicsSystem_getWorld(void* source) throw();
Info_141d80870* bhkPhysicsSystem_GetBodyCinfo(void* source, uint32_t key) throw();
Row_141d80870* bhkPhysicsSystem_GetMaterialCinfo(void* source, uint32_t id) throw();
void hknpThreadSafetyCheck_acquireReadAccess(void* lock) throw();
void hknpThreadSafetyCheck_releaseReadAccess(void* lock) throw();
Item_141d80870* bhkNPCollisionObject_GetBody(Owner_141d80870* owner) throw();

struct AutoLock_141d80870
{
    explicit AutoLock_141d80870(void* l) throw() : lock(l) { hknpThreadSafetyCheck_acquireReadAccess(lock); }
    ~AutoLock_141d80870() throw() { hknpThreadSafetyCheck_releaseReadAccess(lock); }
    void* lock;
};
bool Owner_141d80870::bhkNPCollisionObject_IsTrigger()
{
    bool result;
    if (bhkPhysicsSystem_getWorld(source))
    {
        Context_141d80870* context = bhkPhysicsSystem_getWorld(source);
        Table_141d80870* table;
        {
            AutoLock_141d80870 guard(context->lock);
            table = context->table;
        }
        result = table->rows[bhkNPCollisionObject_GetBody(this)->index].flag != 0;
    }
    else
    {
        Info_141d80870* info = bhkPhysicsSystem_GetBodyCinfo(source, key);
        result = bhkPhysicsSystem_GetMaterialCinfo(source, info->id)->flag != 0;
    }
    return result;
}
}   // namespace f4m_141d80870

// @f4 0x141d80910
// bhkNPCollisionObject::IsBodyConstrainedToWorld   bhknpcollisionobject.cpp:884
namespace f4m_141d80920 {
struct IdEntry {
    char pad00[8];
    uint32_t id;
    uint32_t refCount;
};

struct IdEntryList;

uint32_t bhkPhysicsSystem_GetNumConstraintCinfo(IdEntryList* list);
IdEntry* bhkPhysicsSystem_GetConstraintCinfo(IdEntryList* list, uint32_t index);

struct IdEntryOwner {
    char pad00[0x20];
    IdEntryList* entries;
    uint32_t id;
};

// src: reasoned name (true when the list holds an entry with this owner's id and no references)
bool IdEntryOwner_HasFreeEntry(IdEntryOwner* owner)
{
    bool found = false;
    if (owner->entries) {
        uint32_t count = bhkPhysicsSystem_GetNumConstraintCinfo(owner->entries);
        for (uint32_t i = 0; i < count && !found; ++i) {
            IdEntry* entry = bhkPhysicsSystem_GetConstraintCinfo(owner->entries, i);
            if (entry->refCount == 0 && entry->id == owner->id) {
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_141d80920

// @f4 0x141d809b0
// bhkNPCollisionObject::IsBodyConstrained   bhknpcollisionobject.cpp:1146
namespace f4m_141d809c0 {
struct Item {
    void** obj;
};

uint32_t bhkPhysicsSystem_GetNumConstraintCinfo(void* a);
uint8_t* bhkPhysicsSystem_GetConstraintCinfo(void* a, uint32_t i);

struct Holder {
    uint8_t pad0[0x20];
    void* list;
    uint32_t key;
};

struct Entry {
    void** obj;
    uint32_t a;
    uint32_t b;
};

bool bhkNPCollisionObject_IsBodyConstrained(Holder* h)
{
    if (h->list)
    {
        uint32_t n = bhkPhysicsSystem_GetNumConstraintCinfo(h->list);
        uint32_t i = 0;
        if (n != 0)
        {
            do
            {
                Entry* e = (Entry*)bhkPhysicsSystem_GetConstraintCinfo(h->list, i);
                uint32_t k = h->key;
                if (e->a == k || e->b == k)
                {
                    typedef int (*Fn)(void*);
                    void** vt = (void**)*e->obj;
                    if (((Fn)vt[4])(e->obj) != 11)
                        return true;
                }
                i++;
            } while (i < n);
        }
    }
    return false;
}
}   // namespace f4m_141d809c0

// @f4 0x141d80a40
// bhkNPCollisionObject::IsBodyConstrainedChild   bhknpcollisionobject.cpp:1130
namespace f4m_141d80a50 {
// The container that is scanned.  src: reasoned name
struct EntryContainer;

// One entry of the container; the value compared below sits at +0x08.
// src: reasoned name
struct ContainerEntry {
    char pad00[8];
    uint32_t value;  // +0x08
};

// The object holding the container and the value it looks for.  src: reasoned name
struct EntryHolder {
    char pad00[0x20];
    EntryContainer* container;  // +0x20
    uint32_t wanted;            // +0x28
};

extern "C" uint32_t bhkPhysicsSystem_GetNumConstraintCinfo(EntryContainer* container);
extern "C" ContainerEntry* bhkPhysicsSystem_GetConstraintCinfo(EntryContainer* container, uint32_t index);

// Tells whether the container holds an entry whose value matches the holder's.
// src: reasoned name
bool HasWantedEntry(EntryHolder* self)
{
    bool found = false;

    if (self->container != NULL) {
        uint32_t count = bhkPhysicsSystem_GetNumConstraintCinfo(self->container);

        for (uint32_t index = 0; index < count && !found; ++index) {
            ContainerEntry* entry = bhkPhysicsSystem_GetConstraintCinfo(self->container, index);
            if (entry->value == self->wanted)
                found = true;
        }
    }

    return found;
}
}   // namespace f4m_141d80a50

// @f4 0x141d80ad0
// bhkNPCollisionObject::IsCompoundBody   bhknpcollisionobject.cpp:901
namespace f4m_141d80ae0 {
class hknpBSWorld;

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x60];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
};

struct hknpMotionId
{
    unsigned int m_value;
    bool isValid() const { return m_value != 0x7fffffff; }
    bool operator==(hknpMotionId r) const { return m_value == r.m_value; }
};
struct hknpBodyCinfo
{
    unsigned char pad00[0xc];
    hknpMotionId m_motionId;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    
};

const hknpBodyCinfo* bhkPhysicsSystem_GetBodyCinfo(const bhkPhysicsSystem* apSystem, unsigned int auiIndex);
unsigned int bhkPhysicsSystem_GetNumBodies(const bhkPhysicsSystem* apSystem);

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;

    const hknpBody* GetBody() const;
    bool IsCompoundBody() const;
};

// src: PC_PDB_2019 0x141d80ae0
bool bhkNPCollisionObject::IsCompoundBody() const
{
    bool bResult = false;
    if (spSystem)
    {
        if (spSystem->getWorld() && GetBody())
        {
            const hknpBody* pBody = GetBody();
            bResult = pBody->m_nextAttachedBodyId.m_serialAndIndex != pBody->m_id.m_serialAndIndex
                && pBody->m_nextAttachedBodyId.m_serialAndIndex != 0x7fffffff;
        }
        else
        {
            hknpMotionId motionId = bhkPhysicsSystem_GetBodyCinfo(spSystem, uiSystemBodyIdx)->m_motionId;
            if (motionId.isValid())
            {
                unsigned int uiCount = bhkPhysicsSystem_GetNumBodies(spSystem);
                for (unsigned int i = 0; i < uiCount && !bResult; ++i)
                {
                    if (i != uiSystemBodyIdx)
                        bResult = bhkPhysicsSystem_GetBodyCinfo(spSystem, i)->m_motionId == motionId;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141d80ae0

// @f4 0x141d80be0
// bhkNPCollisionObject::IsBodyFirstAttachedToMotion   bhknpcollisionobject.cpp:929
namespace f4m_141d80bf0 {
struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    explicit hknpBodyId(uint32_t aVal) : m_serialAndIndex(aVal) {}

    bool operator==(const hknpBodyId& aOther) const
    {
        return m_serialAndIndex == aOther.m_serialAndIndex;
    }

    uint32_t m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadAccess
{
    hknpReadAccess(hknpThreadSafetyCheck& aCheck) : m_check(aCheck)
    {
        m_check.acquireReadAccess();
    }
    ~hknpReadAccess()
    {
        m_check.releaseReadAccess();
    }
    hknpThreadSafetyCheck& m_check;
};

class hknpMotion
{
public:
    uint8_t pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;
    uint8_t pad2C[0x54];
};

struct hknpMotionId
{
    int32_t m_value;
};

class hknpBody
{
public:
    uint8_t pad00[0x68];
    hknpMotionId m_motionId;
};

class hknpBSWorld
{
public:
    uint8_t pad00[0xe0];
    hknpMotion* m_motions;
    uint8_t padE8[0x5a8];
    mutable hknpThreadSafetyCheck m_safetyCheck;
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(uint32_t auiBodyIdx) const;
};

class bhkNPCollisionObjectBase
{
public:
    uint8_t pad00[0x20];
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    const hknpBody* GetBody() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    bool IsBodyFirstAttachedToMotion() const;

    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80bf0
bool bhkNPCollisionObject::IsBodyFirstAttachedToMotion() const
{
    bool bResult = false;
    if (spSystem && spSystem->getWorld() && GetBody())
    {
        hknpBodyId bodyId = GetBodyId();
        const bhkPhysicsSystem* pSystem = spSystem;
        hknpMotionId motionId = GetBody()->m_motionId;
        const hknpBSWorld* pWorld = pSystem->getWorld();
        const hknpMotion* pMotion;
        {
            hknpReadAccess guard(pWorld->m_safetyCheck);
            pMotion = &pWorld->m_motions[motionId.m_value];
        }
        bResult = (pMotion->m_firstAttachedBodyId == bodyId);
    }
    return bResult;
}
}   // namespace f4m_141d80bf0

// @f4 0x141d80cc0
// bhkNPCollisionObject::IsBodyStaticOrKeyframed   bhknpcollisionobject.cpp:1017
namespace f4m_141d80cd0 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyStaticOrKeyframed() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80cd0
bool bhkNPCollisionObject::IsBodyStaticOrKeyframed() const
{
    bool bResult = true;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_flags & 5) != 0;
    }
    return bResult;
}
}   // namespace f4m_141d80cd0

// @f4 0x141d80d60
// bhkNPCollisionObject::IsBodyStatic   bhknpcollisionobject.cpp:1027
namespace f4m_141d80d70 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check
struct ReadAccessScope_141d80d70
{
    explicit ReadAccessScope_141d80d70(hknpThreadSafetyCheck& arCheck) throw() : check(arCheck) { check.acquireReadAccess(); }
    ~ReadAccessScope_141d80d70() throw() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    int value() const { return (int)m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

struct hknpBody
{
    bool isStatic() const { return m_flags & 1 ? true : false; }

    char pad00[0x40];
    unsigned int m_flags;               // 0x40
    char pad44[0x4c];
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessScope_141d80d70 scope(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    char pad00[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyStatic() const;

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

// src: PC_PDB_2019 0x141d80d70
bool bhkNPCollisionObject::IsBodyStatic() const
{
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
        return spSystem->getWorld()->getBody(id).isStatic();
    }
    return true;
}
}   // namespace f4m_141d80d70

// @f4 0x141d80e00
// bhkNPCollisionObject::IsBodyKeyframed   bhknpcollisionobject.cpp:1037
namespace f4m_141d80e10 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyKeyframed() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80e10
bool bhkNPCollisionObject::IsBodyKeyframed() const
{
    bool bResult = true;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_flags & 4) != 0;
    }
    return bResult;
}
}   // namespace f4m_141d80e10

// @f4 0x141d80ea0
// bhkNPCollisionObject::IsActive   bhknpcollisionobject.cpp:1048
namespace f4m_141d80eb0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check
struct ReadAccessScope_141d80d70
{
    explicit ReadAccessScope_141d80d70(hknpThreadSafetyCheck& arCheck) throw() : check(arCheck) { check.acquireReadAccess(); }
    ~ReadAccessScope_141d80d70() throw() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    int value() const { return (int)m_serialAndIndex; }
    unsigned int m_serialAndIndex;
};

struct hknpBody
{
    bool isActive() const { return (m_flags >> 3) & 1; }

    char pad00[0x40];
    unsigned int m_flags;               // 0x40
    char pad44[0x4c];
};

class hknpBSWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessScope_141d80d70 scope(m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    char pad00[0x20];
    hknpBody* m_bodies;                         // 0x20
    char pad28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    bool IsActive() const;

    char pad00[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;           // 0x28
};

// src: PC_PDB_2019 0x141d80eb0
bool bhkNPCollisionObject::IsActive() const
{
    bool bActive = false;
    if (spSystem->getWorld())
    {
        hknpBodyId id = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
        bActive = spSystem->getWorld()->getBody(id).isActive();
    }
    return bActive;
}
}   // namespace f4m_141d80eb0

// @f4 0x141d80f40
// bhkNPCollisionObject::IsAddedToWorld   bhknpcollisionobject.cpp:1058
namespace f4m_141d80f50 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned int unk68;
    unsigned int m_broadPhaseId;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsAddedToWorld() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80f50
bool bhkNPCollisionObject::IsAddedToWorld() const
{
    bool bResult = false;
    if (spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        bResult = (body.m_broadPhaseId + 1 != 0);
    }
    return bResult;
}
}   // namespace f4m_141d80f50

// @f4 0x141d80fe0
// bhkNPCollisionObject::IsPendingAddToWorld   bhknpcollisionobject.cpp:1069
namespace f4m_141d80ff0 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    int m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    Block64 blk5c0;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int auiIdx) const;
    const hknpBSWorld* getWorld() const;
};

class bhkNPCollisionObject
{
public:
    bool IsPendingAddToWorld() const;

    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80ff0
bool bhkNPCollisionObject::IsPendingAddToWorld() const
{
    if (spSystem && spSystem->getWorld())
    {
        hknpBodyId bodyId = GetBodyId();
        const hknpBody& body = spSystem->getWorld()->getBody(bodyId);
        if ((body.m_flags & 0x40000) != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_141d80ff0
