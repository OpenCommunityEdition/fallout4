#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141241b40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141241b50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141241b50

// @f4 0x141241b90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141241ba0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141241ba0

// @f4 0x141241be0
// AutoVanityState::~AutoVanityState   autovanitystate.cpp:42
namespace f4m_141241bf0 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void AutoVanityState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::AutoVanityState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_141241bf0

// @f4 0x141241c00
// AutoVanityState::Begin   autovanitystate.cpp:46
namespace f4m_141241c10 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class CameraTargetHandleRefObject {
public:
    virtual ~CameraTargetHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: vtable slot 199 gives a float; its BSHandleRefObject base at +0x20)
class CameraTargetReference {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual float v199();

    uint8_t unk08[0x18];
    CameraTargetHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, released by hand)
struct CameraTargetPointer {
    CameraTargetReference* object;

    void Release() throw()
    {
        if (object) {
            CameraTargetHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class PlayerCamera;
bool PlayerCamera_GetCameraTarget(PlayerCamera* camera, CameraTargetPointer* target) throw();  // the camera's target reference
class PlayerCharacter;
extern PlayerCharacter* pPlayer;                   // the player character (modding community: PlayerCharacter singleton)
void PlayerCharacter_Show1stPerson(PlayerCharacter* player, bool flag) throw();  // a player update
void SendHUDMessage_AutoVanityMode(bool flag) throw();                    // a global update

// src: RTTI (.?AVAutoVanityState@@, a TESCameraState); fields from this function
struct AutoVanityStateView {
    uint8_t unk00[0x18];
    PlayerCamera* camera;   // 18
    uint8_t unk20[8];
    float unk28;            // 28
};

// src: RTTI (slot 9 of AutoVanityState's vtable); the function's name is not known. When the camera has a target,
// updates the player, keeps the target's slot-199 value at +0x28 and runs SendHUDMessage_AutoVanityMode.
void AutoVanityState_Begin(AutoVanityStateView* state)
{
    CameraTargetPointer target;
    target.object = 0;
    if (PlayerCamera_GetCameraTarget(state->camera, &target)) {
        PlayerCharacter_Show1stPerson(pPlayer, false);
        state->unk28 = target.object->v199();
        SendHUDMessage_AutoVanityMode(true);
    }
    target.Release();
}
}   // namespace f4m_141241c10

// @f4 0x141241e30
// AutoVanityState::End   autovanitystate.cpp:67
namespace f4m_141241e40 {
extern void SendHUDMessage_AutoVanityMode(unsigned int value);
void AutoVanityState_End()
{
    SendHUDMessage_AutoVanityMode(0);
}
}   // namespace f4m_141241e40

// @f4 0x141241e40
// AutoVanityState::GetRotation   autovanitystate.cpp:113
namespace f4m_141241e50 {
// The auto-vanity camera's rotation: a quaternion from the angles 0, 0 and the value at +0x28.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiQuaternion.h
class NiQuaternion
{
public:
    void NiQuaternion_FromEulerAnglesXYZ(float, float, float);   // sets the quaternion from three angles

    float w;
    float x;
    float y;
    float z;
};

class TESCamera;

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (AutoVanityState)
class AutoVanityState : public TESCameraState
{
public:
    void AutoVanityState_GetRotation(NiQuaternion& rotation) const;   // AutoVanityState's GetRotation (src: CommonLibF4 TESCamera.h, slot 0C)

    unsigned char unknown020[0x8];
    float unknown028;   // 028
};

void AutoVanityState::AutoVanityState_GetRotation(NiQuaternion& rotation) const
{
    rotation.NiQuaternion_FromEulerAnglesXYZ(0.0f, 0.0f, unknown028);
}
}   // namespace f4m_141241e50

// @f4 0x141241e60
// AutoVanityState::GetTranslation   autovanitystate.cpp:120
namespace f4m_141241e70 {
extern "C" void NiQuaternion_ToRotation(void* self, void* out);
extern "C" void AutoVanityState_GetTranslation(void* self, void* arg, void* out);

struct VTable_141241e70 {
    uint64_t unk_field_1[12];
    void (*func60)(void* self, void* out);
};

struct Object_141241e70 {
    VTable_141241e70* vtable;
};

extern "C" void AutoVanityState_GetTranslation_2(Object_141241e70* self, void* arg)
{
    uint8_t buf20[0x10];
    uint8_t buf30[0x30];
    self->vtable->func60(self, buf20);
    NiQuaternion_ToRotation(buf20, buf30);
    AutoVanityState_GetTranslation(self, arg, buf30);
}
}   // namespace f4m_141241e70

// @f4 0x141241eb0
// AutoVanityState::GetTranslation   autovanitystate.cpp:135
namespace f4m_141241ec0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  void operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
};
class NiMatrix3 {
public:
  __m128 rows[3];
  NiPoint3 operator*(const NiPoint3 &p) const {
    NiPoint3 out = {p.x * rows[0].m128_f32[0] + p.y * rows[1].m128_f32[0] +
                        p.z * rows[2].m128_f32[0],
                    p.x * rows[0].m128_f32[1] + p.y * rows[1].m128_f32[1] +
                        p.z * rows[2].m128_f32[1],
                    p.x * rows[0].m128_f32[2] + p.y * rows[1].m128_f32[2] +
                        p.z * rows[2].m128_f32[2]};
    return out;
  }
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long references;
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void DeleteThis();
  long references;
  char nodeState[0xa0 - 12];
  NiPoint3 translation;
};
struct Actor;
struct ActorMethods {
  void *formMethods[139];
  CameraNode *(*getNode)(Actor *, bool);
};
struct Actor {
  ActorMethods *methods;
  char formState[0x18];
  HandleBase handle;
  float Actor_GetEyeLevel();
};
struct ActorPointer {
  Actor *actor;
  ActorPointer() : actor(0) {}
  Actor *operator->() const { return actor; }
  operator Actor *() const { return actor; }
  void release() {
    if (actor) {
      actor->handle.release();
    }
  }
};
struct PlayerCamera {
  bool PlayerCamera_GetCameraTarget(ActorPointer &);
  bool PlayerCamera_ApplyCameraCaster(const NiPoint3 &, NiPoint3 &, Actor *&, void *);
  void PlayerCamera_CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool);
};

extern Actor *TESObjectREFR_pPlayerRefr;
extern NiPoint3 NiPoint3_ZERO;
extern float DAT_143804620, DAT_143804638;
class AutoVanityState {
  char state[0x18];
  PlayerCamera *camera;

protected:
  void GetTranslation(NiPoint3 &, const NiMatrix3 &) const;
};
// src: PC_PDB_2019 0x141241ec0
void AutoVanityState::GetTranslation(NiPoint3 &arTranslation,
                                     const NiMatrix3 &arRotation) const {
  ActorPointer spTarget;
  if (camera->PlayerCamera_GetCameraTarget(spTarget)) {
    CameraNode *node = spTarget->methods->getNode(spTarget, false);
    if (node) {
      _InterlockedIncrement(&node->references);
      arTranslation = node->translation;
      arTranslation.z += spTarget->Actor_GetEyeLevel();
      NiPoint3 casterOrigin = {arTranslation.x, arTranslation.y,
                               arTranslation.z};
      NiPoint3 offset;
      offset = NiPoint3_ZERO;
      if (spTarget == TESObjectREFR_pPlayerRefr)
        offset.y -= DAT_143804620;
      else
        offset.y -= DAT_143804638;
      arTranslation += arRotation * offset;
      Actor *pcollideActor = 0;
      camera->PlayerCamera_ApplyCameraCaster(casterOrigin, arTranslation, pcollideActor, 0);
      camera->PlayerCamera_CollideAndFadeOutActor(arTranslation, pcollideActor, true);
      long count = _InterlockedDecrement(&node->references);
      if (!count)
        node->DeleteThis();
    }
  } else {
    arTranslation = NiPoint3_ZERO;
  }
  spTarget.release();
}
}   // namespace f4m_141241ec0

// @f4 0x141242130
// <lambda_b2de4287f89a40e7d8a29eb241ae7914>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141242140 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b2de4287_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242140

// @f4 0x1412421b0
// <lambda_081887cf117985bd70eca744724e8916>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412421c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_081887cf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412421c0

// @f4 0x141242240
// <lambda_1e63a5f8a393cb1dc51bbdb4de0c17cf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141242250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1e63a5f8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141242250

// @f4 0x141242260
// <lambda_1e63a5f8a393cb1dc51bbdb4de0c17cf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141242270 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_1e63a5f8(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141242270

// @f4 0x1412422b0
// <lambda_92ae5155d266028dbdcc0314b52249a0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412422c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92ae5155_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412422c0

// @f4 0x141242300
// <lambda_92ae5155d266028dbdcc0314b52249a0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141242310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_92ae5155(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141242310

// @f4 0x142ac2640
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac2650 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac2650

// @f4 0x142ac2670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac2680 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac2680

// @f4 0x142ac2680
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac2690 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac2690

// @f4 0x142ac2690
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac26a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac26a0

// @f4 0x142ac26a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac26b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac26b0

// @f4 0x142ac26b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac26c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac26c0

// @f4 0x142ac26d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac26e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac26e0

// @f4 0x142ac26f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac2700 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac2700

// @f4 0x142ac2770
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac2780 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac2780

// @f4 0x142ac2800
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac2810 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac2810

// @f4 0x142ac2820
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac2830 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac2830

// @f4 0x142ac2840
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac2850 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac2850

// @f4 0x142ac28d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac28e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adae94;
extern float DAT_145adae98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adae94 = fBS2HkScaleSC_f;
	DAT_145adae98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac28e0

// @f4 0x142ac2900
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac2910 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adae84;
extern float DAT_145adae88;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adae84 = fHk2BSScaleSC;
	DAT_145adae88 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac2910

// @f4 0x142bee440
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee450 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bee450() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bee450

// @f4 0x142bee4a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee4b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee4b0

// @f4 0x142bee4b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee4c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee4c0

// @f4 0x142bee4c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee4d0
