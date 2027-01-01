#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140e92ae0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e92af0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e92af0

// @f4 0x140e92b30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e92b40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e92b40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e92b40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e92b40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140e92b40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140e92b40** item)
{
    EntryManager140e92b40* manager = DAT_1458cd0a0;
    Entry140e92b40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e92b40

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

// @f4 0x140e931f0
// <lambda_0cd467fd0bafe950e71a145ff321c111>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e93200 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0cd467fd_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e93200

// @f4 0x140e93270
// <lambda_c3833a5c47a54603f78132bf6c63f438>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e93280 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c3833a5c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e93280

// @f4 0x140e93300
// <lambda_70cb4b05e2cb86c9a4ad723b49c514d4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e93310 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_70cb4b05_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140e93310

// @f4 0x140e93320
// <lambda_70cb4b05e2cb86c9a4ad723b49c514d4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e93330 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_70cb4b05(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e93330

// @f4 0x140e93370
// <lambda_c8332158423b9a13fe0e8781407c35ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e93380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c8332158_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e93380

// @f4 0x140e933c0
// <lambda_c8332158423b9a13fe0e8781407c35ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e933d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c8332158(ManagedObject* const& object)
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
}   // namespace f4m_140e933d0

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

// @f4 0x140e93690
// NiPointer<BSMultiBoundSphere>::operator=   nismartpointer.h:155
namespace f4m_140e936a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e936a0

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

// @f4 0x142aa9670
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa9680 {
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
}   // namespace f4m_142aa9680

// @f4 0x142aa96a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa96b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa96b0

// @f4 0x142aa96b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa96c0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa96c0

// @f4 0x142aa96c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa96d0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa96d0

// @f4 0x142aa96d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa96e0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa96e0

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

// @f4 0x142aa9700
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa9710 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa9710

// @f4 0x142aa9720
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa9730 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa9730

// @f4 0x142aa9740
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa9750 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa9750

// @f4 0x142aa9750
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa9760 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa9760

// @f4 0x142aa9770
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa9780 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa9780

// @f4 0x142aa9790
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa97a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa97a0

// @f4 0x142aa97b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa97c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa97c0

// @f4 0x142aa97d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa97e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7b44;
extern float DAT_145ac7b48;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7b44 = fBS2HkScaleSC_f;
	DAT_145ac7b48 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa97e0

// @f4 0x142aa9800
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa9810 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7b34;
extern float DAT_145ac7b38;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7b34 = fHk2BSScaleSC;
	DAT_145ac7b38 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa9810

// @f4 0x142be0060
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be0070 {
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
void DestroyNiPtrArray_142be0070() {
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
}   // namespace f4m_142be0070

// @f4 0x142be00c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be00d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be00d0

// @f4 0x142be00d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be00e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be00e0

// @f4 0x142be00e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be00f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be00f0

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
