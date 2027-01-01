#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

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
