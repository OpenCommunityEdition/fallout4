#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1412423d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412423e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412423e0

// @f4 0x141242420
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141242430 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141242430 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141242430 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141242430* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141242430* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry141242430** item)
{
    EntryManager141242430* manager = DAT_1458cd0a0;
    Entry141242430* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141242430

// @f4 0x141242470
// BleedoutCameraState::Begin   bleedoutcamerastate.cpp:35
namespace f4m_141242480 {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiQuaternion {
  float w, x, y, z;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
};
class NiAVObject : public NiRefObject {};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->references);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSSoundHandle {
public:
  bool Play() throw();
  unsigned int uiID;
  bool bAssumeSuccess;
  int eState;
};
class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
};
class BSAudioManager {
public:
  void GetSoundHandleByName(BSSoundHandle &arHandle, const char *apSoundName, float afDistance,
                            unsigned int auiUsageFlags,
                            BSISoundDescriptor::ExtraResolutionData *apData) throw();
};
extern BSAudioManager *BSAudioManager_QInstance() throw();
extern const char *DAT_1438046a0;

class Actor {};
class PlayerCharacter : public Actor {
public:
  void Show1stPerson(bool abFirstPerson) throw();
};
extern PlayerCharacter *pPlayer;

namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = 0 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst,
                          bool abTarget) throw();
}

class HUDModeType;
namespace HUDMode {
const HUDModeType &QVATSPlayback() throw();
}
extern void SendHUDMessage_PushHudMode(const HUDModeType &arHUDMode) throw();

class VATS {
public:
  void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult) throw();
};
extern VATS *DAT_1458e2a30;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax) throw();
}
extern float DEG_45_f;

struct TESCameraState {
  virtual ~TESCameraState();
  virtual void Begin();
  char inputAndRefs[16];
  void *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0x140 - 0x54];
};
struct BleedoutCameraState : ThirdPersonState {
  NiMatrix3 RotationMtx;
  float fZoom, fPitch, fYaw, fRandHeading;
  NiPointer<NiAVObject> spAnimatedBone;
  BSSoundHandle ActiveSound;
  bool bUseCurrentHeading;
  void Begin();
};

// src: PC_PDB_2019 0x141242480
void BleedoutCameraState::Begin() {
  RotationMtx = NiMatrix3_IDENTITY;
  unsigned int uiRand = BSRandom::UnsignedInt(0xffffffff);
  fRandHeading = (float)uiRand * DEG_45_f * 3.0518509e-05f;
  SendHUDMessage_PushHudMode(HUDMode::QVATSPlayback());
  DAT_1458e2a30->SetMagicTimeSlowdown(0.8f, 0.8f);
  BSAudioManager_QInstance()->GetSoundHandleByName(ActiveSound, DAT_1438046a0, 0.0f, 0x802, 0);
  ActiveSound.Play();
  pPlayer->Show1stPerson(false);
  BGSBodyPartDefs::LIMB_ENUM part = BGSBodyPartDefs::LIMB_NONE;
  spAnimatedBone = ActorUtils::GetBodyPart3D(*pPlayer, part, false, false);
}
}   // namespace f4m_141242480

// @f4 0x141242640
// BleedoutCameraState::End   bleedoutcamerastate.cpp:60
namespace f4m_141242650 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_141242650
{
    virtual ~NiRefObject_141242650();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* DAT_1458e2a30; // the player camera

void  VATS_SetMagicTimeSlowdown(void* camera, float x, float y);
void  BSSoundHandle_Stop(void* effect);
void* HUDMode_QVATSPlayback();
void  SendHUDMessage_PopHudMode(void* camera);

// src: RTTI
class BleedoutCameraState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void End(); // slot 10

    uint8_t                unk008[0x178];
    NiRefObject_141242650* target; // 0x180
    uint8_t                effect[0x10]; // 0x188
};

// Virtual slot 10: drops the target, resets the camera offset, stops the effect and resets the camera.
void BleedoutCameraState::End()
{
    NiRefObject_141242650* old = target;
    if (old)
    {
        target = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
        {
            old->DeleteThis();
        }
    }
    if (DAT_1458e2a30)
    {
        VATS_SetMagicTimeSlowdown(DAT_1458e2a30, 0.0f, 0.0f);
    }
    BSSoundHandle_Stop(effect);
    SendHUDMessage_PopHudMode(HUDMode_QVATSPlayback());
}
}   // namespace f4m_141242650

// @f4 0x1412426b0
// BleedoutCameraState::Update   bleedoutcamerastate.cpp:80
namespace f4m_1412426c0 {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  bool equals(const NiPoint4 &rhs) const {
    int mask =
        _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    enum { allTrue = 0x80, allFalse = 0x20 };
    unsigned result = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (result & allTrue) != 0;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  bool operator==(const NiMatrix3 &other) const {
    return row[0].equals(other.row[0]) && row[1].equals(other.row[1]) &&
           row[2].equals(other.row[2]);
  }
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiQuaternion {
  float w, x, y, z;
  void NiQuaternion_FromEulerAnglesXYZ(float pitch, float roll, float yaw);
  void NiQuaternion_ToRotation(NiMatrix3 &rotation) const;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&references);
    if (!uRefs)
      DeleteThis();
  }
};
struct BSHandleRefObject : NiRefObject {
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct Actor {
  struct Methods {
    void *preceding[199];
    float (*GetHeading)(const Actor *);
  } *methods;
  char objectHeader[24];
  BSHandleRefObject handle;
  void release() { handle.release(); }
};
struct NiUpdateData {
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiNode : NiRefObject {
  char sceneData[0x20];
  NiTransform local;
  void NiAVObject_Update(NiUpdateData &);
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  void release() {
    if (ptr) {
      ptr->release();
      ptr = 0;
    }
  }
};
struct PlayerCamera {
  bool PlayerCamera_GetCameraTarget(NiPointer<Actor> &);
  bool TESCamera_GetCameraRoot(NiPointer<NiNode> &);
};
struct TESCameraState;
template <class T> class BSTSmartPointer;
struct TESCameraState {
  virtual void Update(BSTSmartPointer<TESCameraState> &);
  char inputAndRefs[16];
  PlayerCamera *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0xe4];
};
struct BleedoutCameraState : ThirdPersonState {

  NiMatrix3 cameraRotation;
  float distance, pitch, headingOffset, startHeading;
  NiNode *targetNode;
  char blendState[8];
  bool useActor;
  void Update(BSTSmartPointer<TESCameraState> &);
  bool BleedoutCameraState_UpdateTranslation(NiPoint3 &position, const NiMatrix3 &rotation);
};
// src: RTTI BleedoutCameraState, TESCameraState virtual Update.
void BleedoutCameraState::Update(BSTSmartPointer<TESCameraState> &) {
  bool found = false;
  for (unsigned i = 0; !found && i < 4; ++i) {
    if (i || cameraRotation == NiMatrix3_IDENTITY) {
      NiQuaternion q;
      if (!useActor) {
        q.NiQuaternion_FromEulerAnglesXYZ(pitch, 0.0f, startHeading + 90.0f * i);
      } else {
        NiPointer<Actor> actor;
        float actorHeading = camera->PlayerCamera_GetCameraTarget(actor)
                                 ? actor->methods->GetHeading(actor.ptr)
                                 : 0.0f;
        q.NiQuaternion_FromEulerAnglesXYZ(pitch, 0.0f, actorHeading + headingOffset);
        actor.release();
      }
      q.NiQuaternion_ToRotation(cameraRotation);
    }
    found = BleedoutCameraState_UpdateTranslation(position, cameraRotation);
  }
  if (found) {
    NiPointer<NiNode> node;
    if (camera->TESCamera_GetCameraRoot(node)) {
      node->local.rotate = cameraRotation;
      node->local.translate = position;
      NiUpdateData update;
      node->NiAVObject_Update(update);
    }
    node.release();
  }
}
}   // namespace f4m_1412426c0

// @f4 0x141242b10
// BleedoutCameraState::UpdateRotation   bleedoutcamerastate.cpp:119
namespace f4m_141242b20 {
class NiQuaternion {
public:
    void FromEulerAnglesXYZ(float x, float y, float z);
};

class Actor;

struct ActorVtable141242b20 {
    void* unused[0x638 / 8];
    float (__fastcall* getAngle)(Actor* self);
};

class Actor {
public:
    ActorVtable141242b20* vtable;
};

struct RefVtable141242b20 {
    void* unused;
    void (__fastcall* destroy)(void* self);
};

struct RefCount141242b20 {
    RefVtable141242b20* vtable;
    long count;
};

template <class T> class NiPointer {
public:
    T* ptr;
};

class PlayerCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& target) const;
};

class BleedoutCameraState {
public:
    void UpdateRotation(NiQuaternion& out, float angle) const;
};

namespace {

inline void releaseActor141242b20(NiPointer<Actor>& p)
{
    Actor* actor = p.ptr;
    if (!actor)
        return;
    RefCount141242b20* rc = (RefCount141242b20*)((char*)actor + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->count, -1L);
    if (((prev - 1) & 0x3ff) == 0)
        rc->vtable->destroy(rc);
}

}

// src: PC_PDB_2019 0x141242b20
void BleedoutCameraState::UpdateRotation(NiQuaternion& out, float angle) const
{
    const char* self = (const char*)this;
    if (!*(const bool*)(self + 0x190))
    {
        float a = angle + *(const float*)(self + 0x17c);
        out.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
    }
    else
    {
        PlayerCamera* cam = *(PlayerCamera**)(self + 0x18);
        NiPointer<Actor> target;
        target.ptr = 0;
        float y = cam->GetCameraTarget(target) ? target.ptr->vtable->getAngle(target.ptr) : 0.0f;
        float a = y + *(const float*)(self + 0x178);
        out.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
        releaseActor141242b20(target);
    }
}
}   // namespace f4m_141242b20

// @f4 0x141242d40
// <lambda_c62d77311399b354d9c8f0c562d508c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141242d50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c62d7731_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242d50

// @f4 0x141242dc0
// <lambda_8d940afefa47de4d8a328e47e59a9225>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141242dd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8d940afe_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242dd0

// @f4 0x141242e50
// <lambda_bc19f360476392919ead25ba38b0d14e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141242e60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bc19f360_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141242e60

// @f4 0x141242e70
// <lambda_bc19f360476392919ead25ba38b0d14e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141242e80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_bc19f360(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141242e80

// @f4 0x141242ec0
// <lambda_59ffb4d4bcb008064cf6b854ab424193>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141242ed0 {
extern unsigned __int64 DAT_1438ccfd0;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_2(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_59ffb4d4bcb008064cf6b854ab424193>::operator()
char lambda_59ffb4d4_op_call(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = DAT_1438ccfd0;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        BSResource_EntryDBBase_ForceLoadEntry_2((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace f4m_141242ed0

// @f4 0x141242f10
// <lambda_59ffb4d4bcb008064cf6b854ab424193>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141242f20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_59ffb4d4(ManagedObject* const& object)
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
}   // namespace f4m_141242f20

// @f4 0x142ac2930
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac2940 {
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
}   // namespace f4m_142ac2940

// @f4 0x142ac2960
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac2970 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac2970

// @f4 0x142ac2970
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac2980 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac2980

// @f4 0x142ac2980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac2990 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac2990

// @f4 0x142ac2990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac29a0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac29a0

// @f4 0x142ac29a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac29b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac29b0

// @f4 0x142ac29c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac29d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac29d0

// @f4 0x142ac29e0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142ac29f0 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142ac29f0

// @f4 0x142ac2a00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac2a10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac2a10

// @f4 0x142ac2a10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac2a20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac2a20

// @f4 0x142ac2a30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac2a40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac2a40

// @f4 0x142ac2a50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac2a60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac2a60

// @f4 0x142ac2a70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac2a80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac2a80

// @f4 0x142ac2af0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac2b00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adaee4;
extern float DAT_145adaee8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adaee4 = fBS2HkScaleSC_f;
	DAT_145adaee8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac2b00

// @f4 0x142ac2b20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac2b30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adaed4;
extern float DAT_145adaed8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adaed4 = fHk2BSScaleSC;
	DAT_145adaed8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac2b30

// @f4 0x142bee590
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee5a0 {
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
void DestroyNiPtrArray_142bee5a0() {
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
}   // namespace f4m_142bee5a0

// @f4 0x142bee5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee600

// @f4 0x142bee600
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee610

// @f4 0x142bee610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee620
