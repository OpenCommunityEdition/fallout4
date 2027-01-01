#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140e92b80
// HighActorCuller::HighActorCuller   highactorculler.cpp:32
namespace f4m_140e92b90 {
extern "C" void* DAT_142d43358;
extern "C" void* DAT_142cebd28;
extern "C" void NiCullingProcess_ctor(void* self, uint32_t value);

struct HighActorCuller_140e92b90 {
    void* vtable;
    uint32_t unk08;
    uint32_t pad0c;
    void* vtable10;
    uint8_t unk18[0x118];
    void* unk130;
    void* unk138;
    void* unk140;
};

extern "C" HighActorCuller_140e92b90* HighActorCuller_ctor(HighActorCuller_140e92b90* self)
{
    self->vtable = &DAT_142d43358;
    self->unk08 = 0;
    NiCullingProcess_ctor(&self->vtable10, 0);
    self->vtable10 = &DAT_142cebd28;
    self->unk130 = nullptr;
    self->unk138 = nullptr;
    self->unk140 = nullptr;
    return self;
}
}   // namespace f4m_140e92b90

// @f4 0x140e92f60
// HighActorCuller::Operate   highactorculler.cpp:73
namespace f4m_140e92f70 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int iRadius;
  };
};
class BSFadeNode;
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[6];
    BSFadeNode *(*IsFadeNode)(NiAVObject *);
  } *methods;
  char sceneState[168];
  NiBound m_kWorldBound;
  char objectState[72];
  unsigned __int64 m_uFlags;
  bool HasFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
};
class BSFadeNode : public NiAVObject {
public:
  char nodeState[144];
  float fCurrentFade;
};
class BSMultiBoundSphere {
public:
  struct Methods {
    void *multiboundMethods[48];
    void (*SetCenter)(BSMultiBoundSphere *, const NiPoint3 &);
  } *methods;
  char shapeState[16];
  NiPoint3 Center;
  float Radius;
};
class NiCamera {
public:
  char cameraState[160];
  NiPoint3 worldTranslate;
};
class NiCullingProcess {
public:
  struct Methods {
    void *cullMethods[25];
    void (*Process)(NiCullingProcess *, NiAVObject *);
  } *methods;
  char processState[16];
  const NiCamera *m_pkCamera;
};
class BSFadeNodeCuller : public NiCullingProcess {
  char cullerState[256];
};
class BSMultiBound;
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x484];
  unsigned nVisFlags : 4;
};
extern NiAVObject *TESObjectREFR_Get3D(const TESObjectREFR *);
extern bool BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3 &, NiCullingProcess &, BSMultiBound *);
class HighActorCuller {
  char operatorState[8];
  BSFadeNodeCuller Culler;
  class BSMultiBoundNode *spMBNode;
  BSMultiBound *spMB;
  BSMultiBoundSphere *spMBSphere;

public:
  virtual void Operate(Actor *apMob);
};

// src: PC_PDB_2019 0x140e92f70
void HighActorCuller::Operate(Actor *apMob) {
  NiAVObject *obj = TESObjectREFR_Get3D(apMob);
  unsigned flags = 0;
  if (obj) {
    BSFadeNode *fade;
    if (obj->HasFlag(14) && (fade = obj->methods->IsFadeNode(obj)) != 0) {
      flags = 2;
      Culler.methods->Process(&Culler, obj);
      if (!(fade->fCurrentFade < 0.00001f))
        flags |= 4;
      if (!fade->HasFlag(39) && (flags & 4)) {
        flags |= 1;
        NiBound kbound = fade->m_kWorldBound;
        spMBSphere->methods->SetCenter(spMBSphere, kbound.center);
        const NiCamera *camera = Culler.m_pkCamera;
        BSMultiBound *bound = spMB;
        spMBSphere->Radius = kbound.radius;
        if (!BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders(camera->worldTranslate, Culler, bound)) {
          if (!fade->HasFlag(11))
            fade->m_uFlags |= 1ULL << 39;
          flags &= ~2u;
        }
      }
    } else
      obj->m_uFlags |= 1ULL << 39;
  }
  apMob->nVisFlags = flags;
}
}   // namespace f4m_140e92f70

// @f4 0x140e930f0
// HighActorCuller::Run   highactorculler.cpp:137
namespace f4m_140e93100 {
extern "C" void HighActorCuller_Init(void* self);
extern "C" void NiCullingProcess_SetFrustum(void* self, void* other);
extern "C" void ProcessLists_IterateMobs(void* self, void* obj);
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTScatterTableBase_ForEachImpl(void* self, void** out);
extern "C" void BSReadWriteLock_UnlockRead(void* self);
extern "C" void* DAT_1458cee98;
extern "C" void* pLoadedReferenceCollection;

struct Cls_140e93100 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    void* unk28;
    uint8_t unk30[0x110];
    void* unk140;
};

extern "C" void HighActorCuller_Run(Cls_140e93100* self, uint8_t* arg)
{
    if (self->unk140 == nullptr) {
        HighActorCuller_Init(self);
    } else {
        self->unk28 = arg;
        NiCullingProcess_SetFrustum(&self->unk10, arg + 0x160);
    }
    ProcessLists_IterateMobs(DAT_1458cee98, self);
    void* obj = self;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(pLoadedReferenceCollection) + 0xe0;
    BSReadWriteLock_LockForRead(rbx);
    void* out = &obj;
    BSTScatterTableBase_ForEachImpl(rbx + 0x10, &out);
    if (rbx != nullptr) {
        BSReadWriteLock_UnlockRead(rbx);
    }
}
}   // namespace f4m_140e93100

// @f4 0x140e93190
// <lambda_524687b9aa734e7f432a23fc04a3a3a8>::operator()   highactorculler.cpp:158
namespace f4m_140e931a0 {
extern "C" bool TESObjectREFR_GetEditorDead(void* self);

struct Cls_140e931a0 {
    void* unk00;
};

extern "C" int lambda_524687b9_op_call(Cls_140e931a0* self, void* obj)
{
    void* target = nullptr;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1a) == 0x41) {
        target = obj;
    }
    if (TESObjectREFR_GetEditorDead(target)) {
        void* v = self->unk00;
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(v, target);
    }
    return 1;
}
}   // namespace f4m_140e931a0

// @f4 0x140e93620
// LoadedReferenceMap::ForEachRef<<lambda_524687b9aa734e7f432a23fc04a3a3a8> >   bgsloadedreferencecollection.h:59
namespace f4m_140e93630 {
class LockedKeyCollection;
class KeyTable140e93630;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable140e93630* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140e93630(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable140e93630* table = reinterpret_cast<KeyTable140e93630*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_140e93630

// @f4 0x140e93700
// HighActorCuller::`scalar deleting destructor'
namespace f4m_140e93710 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class HighActorCuller;

void HighActorCuller_dtor(HighActorCuller* object);  // HighActorCuller's destructor

// src: RTTI (slot 0 of HighActorCuller's vtable, .?AVHighActorCuller@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HighActorCuller* object, unsigned int flags)
{
    HighActorCuller_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e93710

// @f4 0x142aa96e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa96f0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa96f0

// @f4 0x142aa96f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa9700 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa9700

// @f4 0x142be00f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be0100 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be0100

// @f4 0x142be0100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be0110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be0110
