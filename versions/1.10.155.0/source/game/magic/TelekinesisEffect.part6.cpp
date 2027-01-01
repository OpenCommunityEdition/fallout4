#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140c89160
// <lambda_7a00565e8e31c0a622001fb3ba0320d7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c89170 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7a00565e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c89170

// @f4 0x140c89260
// <lambda_71b333517ed2569176fbc418d8b7c479>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c89270 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_71b33351_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c89270

// @f4 0x140c892f0
// <lambda_8a65ab00ca03a77666d8dffab30b2ebb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c89300 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8a65ab00_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c89300

// @f4 0x140c89310
// <lambda_8a65ab00ca03a77666d8dffab30b2ebb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c89320 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8a65ab00(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c89320

// @f4 0x140c89410
// <lambda_dee8ad7b27850aa8f10110c9e9ed6568>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c89420 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c89420 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c89420 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c89420* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140c89420* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_dee8ad7b_op_call(void* context, Entry140c89420** item)
{
    EntryManager140c89420* manager = DAT_1458cd0a0;
    Entry140c89420* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c89420

// @f4 0x140c89500
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::ForEach<<lambda_0804e018db01211287b2a60eebab23ea> >   bstarray.h:712
namespace f4m_140c89510 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_0804e018_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_0804e018_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c89510

// @f4 0x140c896e0
// TelekinesisEffect::TelekinesisEffect   telekinesiseffect.cpp:93
namespace f4m_140c896f0 {
extern "C" void ActiveEffect_ctor(void* self);
extern "C" void* DAT_142d339a8;

struct TelekinesisEffect_140c896f0 {
    void* vtable;
    uint8_t unk08[0x90];
    uint64_t unk98;
    uint64_t unka0;
    uint16_t unka8;
};

extern "C" TelekinesisEffect_140c896f0* TelekinesisEffect_ctor(TelekinesisEffect_140c896f0* self)
{
    ActiveEffect_ctor(self);
    self->vtable = &DAT_142d339a8;
    self->unk98 = 0;
    self->unka0 = 0;
    self->unka8 = 0;
    return self;
}
}   // namespace f4m_140c896f0

// @f4 0x140c897a0
// TelekinesisEffect::RemoveSpringFunctor::operator()   telekinesiseffect.cpp:364
namespace f4m_140c897b0 {
// src: PC_PDB_2019 0x140c897b0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class bhkWorld;
class BGSSoundDescriptorForm;

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBody
{
public:
    char pad00[0x90];
};

class hknpWorld
{
public:
    const hknpBody& getBody(int aiBodyId)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& rBody = m_bodies[aiBodyId];
        m_threadSafetyCheck.releaseReadAccess();
        return rBody;
    }

    char pad00[0x20];
    hknpBody* m_bodies;                          // +0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // +0x690
};

class bhkWorld
{
public:
    char pad00[0x60];
    hknpWorld* pWorld;   // +0x60
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    float GetMass() const;
    bool SetLinearVelocity(const hkVector4f& arVelocity);
    bool SetAngularVelocity(const hkVector4f& arVelocity);
    bool ApplyLinearImpulse(const hkVector4f& arImpulse);
};

class NiMatrix3
{
public:
    void FromEulerAnglesZXY(float afZ, float afX, float afY);
    float entry[3][4];
};

class BSSoundHandle
{
public:
    unsigned int uiID;
    bool bAssumeSuccess;
    unsigned short usState;
};

class Actor
{
public:
    BSSoundHandle PlayASound(const BGSSoundDescriptorForm& arSound, bool abFlag);
};

class PlayerCharacter : public Actor
{
public:
    char pad00[0xb8];
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    TESObjectCELL* pParentCell;   // +0xb8
    NiPoint3 kAngle;              // +0xc0
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace TESHavokUtilities
{
    void SetTelekinesisObject(bhkNPCollisionObject* apObject, float afValue);
    void PushTemporaryMass(bhkNPCollisionObject* apObject, float afMass);
}

class BGSDefaultObjectManager
{
public:
    char pad00[0x730];
    BGSSoundDescriptorForm* pTelekinesisReleaseSound;   // +0x730
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class hknpBSMouseSpringAction
{
public:
    char pad00[0x18];
    int iBodyId;   // +0x18
};

extern "C" PlayerCharacter* pPlayer;
extern "C" const float DAT_14372da48;
extern "C" const float DAT_14372da30;
extern "C" float bhkCharacterController_fMinHurtfulMass;
extern "C" const float DAT_14372d8c8;
extern "C" const float DAT_14372da00;
extern "C" const float fBS2HkScaleSC_f;

__forceinline void SetHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector(0) = arPoint.x * fBS2HkScaleSC_f;
    arVector(1) = arPoint.y * fBS2HkScaleSC_f;
    arVector(2) = arPoint.z * fBS2HkScaleSC_f;
    arVector(3) = 0.0f;
}

class TelekinesisEffect
{
public:
    class RemoveSpringFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const;
        TelekinesisEffect& rEffect;
    };

    char pad00[0x84];
    unsigned int uiFlags;    // +0x84
    char pad88[0x9c - 0x88];
    float fForce;            // +0x9c
    char padA0[0xa8 - 0xa0];
    bool bThrow;             // +0xa8
};

BSContainer::ForEachResult TelekinesisEffect::RemoveSpringFunctor::operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const
{
    if (arSpringAction->iBodyId != 0x7fffffff) {
        hknpWorld* pWorld = pPlayer->GetParentCell()->GetbhkWorld()->pWorld;
        bhkNPCollisionObject* pObject = bhkNPCollisionObject::Getbhk(pWorld->getBody(arSpringAction->iBodyId));
        if (pObject) {
            float fValue = static_cast<bool>((rEffect.uiFlags >> 12) & 1) ? DAT_14372da48 : DAT_14372da30;
            BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x18, pPlayer, &fValue);
            TESHavokUtilities::SetTelekinesisObject(pObject, fValue);
            if (rEffect.bThrow) {
                const float fMinMass = bhkCharacterController_fMinHurtfulMass;
                if (!(pObject->GetMass() >= fMinMass))
                    TESHavokUtilities::PushTemporaryMass(pObject, bhkCharacterController_fMinHurtfulMass);
                NiMatrix3 kRotation;
                kRotation.FromEulerAnglesZXY(pPlayer->kAngle.z, pPlayer->kAngle.x, pPlayer->kAngle.y);
                const float fScale = DAT_14372d8c8 + rEffect.fForce;
                float afDir[3];
                for (int i = 0; i < 3; ++i)
                    afDir[i] = kRotation.entry[1][i] * fScale;
                if (static_cast<bool>((rEffect.uiFlags >> 12) & 1)) {
                    for (int i = 0; i < 3; ++i)
                        afDir[i] *= DAT_14372da00;
                }
                hkVector4f kImpulse;
                for (int i = 0; i < 3; ++i)
                    kImpulse(i) = afDir[i] * fBS2HkScaleSC_f;
                kImpulse(3) = 0.0f;
                kImpulse.mul(hkSimdFloat32(pObject->GetMass()));
                pObject->SetLinearVelocity(hkVector4f::getZero());
                pObject->SetAngularVelocity(hkVector4f::getZero());
                pObject->ApplyLinearImpulse(kImpulse);
                BGSSoundDescriptorForm* pSound = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pTelekinesisReleaseSound;
                if (pSound)
                    pPlayer->PlayASound(*pSound, true);
            }
            else
                pObject->SetLinearVelocity(hkVector4f::getZero());
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c897b0

// @f4 0x140c89a10
// TelekinesisEffect::`scalar deleting destructor'
namespace f4m_140c89a20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TelekinesisEffect;

void ActiveEffect_dtor(TelekinesisEffect* object);  // TelekinesisEffect's destructor

// src: RTTI (slot 0 of TelekinesisEffect's vtable, .?AVTelekinesisEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TelekinesisEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c89a20

// @f4 0x140c8a210
// TelekinesisEffect::Finish   telekinesiseffect.cpp:261
namespace f4m_140c8a220 {
void TelekinesisEffect_RemoveSpring();

void TelekinesisEffect_Finish(void)
{
    TelekinesisEffect_RemoveSpring();
    return;
}
}   // namespace f4m_140c8a220

// @f4 0x140c8a240
// TelekinesisEffect::GetNoRecastString   telekinesiseffect.cpp:468
namespace f4m_140c8a250 {
extern void* DAT_14372da78;

void* TelekinesisEffect_GetNoRecastString()
{
    return DAT_14372da78;
}
}   // namespace f4m_140c8a250

// @f4 0x140c8a360
// TelekinesisEffect::RemoveSpring   telekinesiseffect.cpp:430
namespace f4m_140c8a370 {
extern void* __restrict pPlayer;
uint64_t TelekinesisEffect_RemoveSpringFunctor_op_call(int64_t * a1, int64_t * __restrict a2) throw();
void PlayerCharacter_DestroyMouseSprings(void*) throw();
struct Spring;

struct SpringArray
{
    Spring** __restrict data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size; // +0x10
    bool empty() const { return !size; }
    Spring** begin() const { return empty() ? 0 : data; }
    Spring** end() const { return empty() ? 0 : data + size; }
};

struct Manager
{
    uint8_t pad0[2872];
    SpringArray springs; // +0xb38
    __forceinline Manager(const Manager& rhs_) { springs = (&rhs_.springs)[0]; memcpy(pad0, (&rhs_.pad0)[0], sizeof(pad0)); }
    Manager() {}
};

static __forceinline void Help_1(Spring**& end, Manager*& manager)
{
    end = (&manager->springs)[0].end();
}

inline char Cond_1(int64_t& self, Spring** current)
{
    return (uint32_t)TelekinesisEffect_RemoveSpringFunctor_op_call((int64_t*)&self, (((int64_t*)current))) != 1;
}
__forceinline bool Cond_2(Spring** current, Spring** end)
{
    return current != end;
}

void TelekinesisEffect_RemoveSpring(uint64_t a1)
{
    {
        
        Spring** end;
        int64_t self = a1;
        union { Manager* manager; unsigned char pad_1[4]; }; manager = (Manager*)pPlayer;
        
        
        
        
        Spring** current = (&manager->springs)[0].begin();
        
        
        Help_1(end, manager);
        
        if (current != end)
        {
            do
            {
                if (Cond_1(self, current))
                    break;
                ++current;
            } while (current != end);
        }
    }
    return PlayerCharacter_DestroyMouseSprings(pPlayer);
}
}   // namespace f4m_140c8a370

// @f4 0x140c8a3f0
// TelekinesisEffect::Start   telekinesiseffect.cpp:152
namespace f4m_140c8a400 {
class TelekinesisSource;
class PlayerCharacter;
extern TelekinesisSource* DAT_1458e2b30;     // the source the handle comes from
extern PlayerCharacter* pPlayer;       // the player character (modding community: PlayerCharacter singleton)

// src: reasoned layout from this function: the object BSTSingletonImplicit_QInstance gives (a pointer at +0x728)
struct TelekinesisState {
    uint8_t unk000[0x728];
    void* unk728;   // 728
};

// src: RTTI (.?AVTelekinesisEffect@@, an ActiveEffect); fields from this function
struct TelekinesisEffectView {
    uint8_t unk00[0xa0];
    uint32_t handle;   // A0
    uint8_t unkA4[5];
    bool unkA9;        // A9
};

uint32_t* ViewCasterBase_QTelekinesisPickRef(TelekinesisSource* source, uint32_t* handle);                          // gives a handle
bool TelekinesisEffect_CreateSpring(TelekinesisEffectView* effect);                                            // a state test
TelekinesisState* BSTSingletonImplicit_QInstance();                                                           // the state object
void Actor_PlayASound(PlayerCharacter* player, uint32_t* handle, void* value, bool flag);       // hands it to the player
void ActiveEffect_Dispel(TelekinesisEffectView* effect, uint32_t value);                           // an effect update

// src: RTTI (slot 22 of TelekinesisEffect's vtable); the function's name is not known. Takes a handle from
// DAT_1458e2b30 into +0xA0; when the test passes, hands the state's +0x728 value to the player and clears +0xA9,
// otherwise updates the effect.
void TelekinesisEffect_Start(TelekinesisEffectView* effect)
{
    {
        uint32_t handle;
        effect->handle = *ViewCasterBase_QTelekinesisPickRef(DAT_1458e2b30, &handle);
        if (TelekinesisEffect_CreateSpring(effect)) {
            TelekinesisState* state = BSTSingletonImplicit_QInstance();
            if (state->unk728) {
                Actor_PlayASound(pPlayer, &handle, state->unk728, true);
            }
            effect->unkA9 = false;
            return;
        }
    }
    ActiveEffect_Dispel(effect, 0);
}
}   // namespace f4m_140c8a400

// @f4 0x142a99250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a99260 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a99260

// @f4 0x142a99260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a99270 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a99270

// @f4 0x142a99270
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a99280 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a99280

// @f4 0x142a992d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a992e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a992e0

// @f4 0x142a99350
// `anonymous namespace'::`dynamic initializer for 'telekinesisRegistrar''   telekinesiseffect.cpp:485
namespace f4m_142a99360 {
extern unsigned char DAT_145a6afe0[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), void (*)(), int64_t);
void TelekinesisEffect_CheckCastFunction();
void TelekinesisEffect_Instantiate();

void init_telekinesisRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6afe0, 20, TelekinesisEffect_Instantiate, TelekinesisEffect_CheckCastFunction, 0);
}
}   // namespace f4m_142a99360

// @f4 0x142a99390
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a993a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6b004;
extern float DAT_145a6b008;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6b004 = fBS2HkScaleSC_f;
	DAT_145a6b008 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a993a0

// @f4 0x142a993c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a993d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6aff4;
extern float DAT_145a6aff8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6aff4 = fHk2BSScaleSC;
	DAT_145a6aff8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a993d0

// @f4 0x142bd6440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd6450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd6450

// @f4 0x142bd6450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd6460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd6460

// @f4 0x142bd6460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd6470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd6470
