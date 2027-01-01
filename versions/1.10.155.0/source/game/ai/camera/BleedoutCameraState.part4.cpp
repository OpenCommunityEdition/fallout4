#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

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
