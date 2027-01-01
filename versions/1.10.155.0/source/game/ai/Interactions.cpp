#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>

// @f4 0x140e93860
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e93870 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e93870

// @f4 0x140e938b0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e938c0 {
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
}   // namespace f4m_140e938c0

// @f4 0x140e93900
// MountInteraction::MountInteraction   interactions.cpp:42
namespace f4m_140e93910 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142d43498[];
void RefrInteraction_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);

void* MountInteraction_ctor(Object* apArg1)
{
    StackObj20 tmp;
    RefrInteraction_ctor(apArg1);
    apArg1->m0 = DAT_142d43498;
    BSTArrayHeapAllocator_ctor(&apArg1->m20);
    Object2* sub = (Object2*)&apArg1->m20;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = DAT_142c4a948;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m10, &tmp, 8 - 6, 8);
    return apArg1;
}
}   // namespace f4m_140e93910

// @f4 0x140e93980
// MountInteraction::MountInteraction   interactions.cpp:47
namespace f4m_140e93990 {
// The vtable of MountInteraction.  src: symbol map
extern "C" char DAT_142d43498[];

// Constructs the base interaction from its two handles.  src: reasoned name
extern "C" void RefrInteraction_ctor_2(void* aSelf, void* aHandle, void* aOther);

// Constructs the array's allocator.  src: reasoned name
extern "C" void* BSTArrayHeapAllocator_ctor(void* aAllocator);

// Constructs the array's base.  src: reasoned name
extern "C" void* BSTArrayBase_ctor(void* aBase);

// Allocates the array's initial capacity.  src: reasoned name
extern "C" bool BSTArrayBase_InitialReserve(void* aBase, void* aFunctor, unsigned int aCount, unsigned int aItemSize);

// The interaction's element array.  src: reasoned name
struct ElementArray
{
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The interaction object.  src: reasoned name
struct MountInteraction
{
    void* m_pVtable;         // 0x00
    char pad008[0x18];
    ElementArray m_array;    // 0x20
};

// Constructs a mount interaction.
// src: reasoned name
void* MountInteraction_ctor_2(MountInteraction* self, void* aHandle, void* aOther)
{
    RefrInteraction_ctor_2(self, aHandle, aOther);
    self->m_pVtable = DAT_142d43498;

    ElementArray* array = &self->m_array;
    BSTArrayHeapAllocator_ctor(&array->alloc);
    BSTArrayBase_ctor(&array->base);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->alloc);
    BSTArrayBase_InitialReserve(&array->base, &functor, 2, 8);

    return self;
}
}   // namespace f4m_140e93990

// @f4 0x140e93a00
// MountInteraction::QInteractMethod   interactions.cpp:62
namespace f4m_140e93a10 {
class MountInteraction;

int MountInteraction_QInteractMethod(const MountInteraction*)
{
    return 0;
}
}   // namespace f4m_140e93a10

// @f4 0x140e93a10
// MountInteraction::CanInteractionTeleport   interactions.cpp:423
namespace f4m_140e93a20 {
class MountInteraction;

// src: RTTI (slot 4 of MountInteraction's vtable); the function's name is not known. It returns true.
bool MountInteraction_CanInteractionTeleport(MountInteraction* object)
{
    return true;
}
}   // namespace f4m_140e93a20

// @f4 0x140e93a20
// MountInteraction::QExpectedSitSleepState   interactions.cpp:66
namespace f4m_140e93a30 {
class MountInteraction;

unsigned int MountInteraction_QExpectedSitSleepState(const MountInteraction*)
{
    return 0x2u;
}
}   // namespace f4m_140e93a30

// @f4 0x140e93a30
// MountInteraction::GetTargetActorHandle   interactions.cpp:71
namespace f4m_140e93a40 {
struct Self140e93a40 {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned — copies the field at 0x14 through an out pointer
int* MountInteraction_GetTargetActorHandle(Self140e93a40* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace f4m_140e93a40

// @f4 0x140e93a40
// MountInteraction::CanBeginInteractionImpl   interactions.cpp:55
namespace f4m_140e93a50 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class MountHandleRefObject {
public:
    virtual ~MountHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (Actor, a TESObjectREFR: its BSHandleRefObject base at +0x20, flags at +0x43C; slot 192 used here)
class MountActor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool Slot192(int unk);  // slot 192

    uint8_t unk008[0x18];
    MountHandleRefObject handleRef;  // 20
    uint8_t unk030[0x43c - 0x30];
    uint32_t flags43C;               // 43C

    bool IsFlag2() const
    {
        return ((flags43C >> 1) & 1) != 0;
    }
};

// src: modding community (an NiPointer to the actor: releasing it drops the handle reference count)
struct MountActorPointer {
    MountActor* object;

    void Release()
    {
        if (object) {
            MountHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class MountInteraction;
bool RefrInteraction_GetTargetAsActor(MountInteraction* interaction, MountActorPointer& actor) throw();  // the interaction's actor

// src: RTTI (slot 8 of MountInteraction's vtable); the function's name is not known. True when the interaction has an
// actor whose flag bit 1 (+0x43C) is set and whose slot 192 (with 0) answers false.
bool MountInteraction_CanBeginInteractionImpl(MountInteraction* interaction, void* unused)
{
    MountActorPointer actor;
    actor.object = 0;
    bool result = RefrInteraction_GetTargetAsActor(interaction, actor) && actor.object->IsFlag2() && !actor.object->Slot192(0);
    actor.Release();
    return result;
}
}   // namespace f4m_140e93a50

// @f4 0x140e93e80
// MountInteraction::EndInteractionFinalizeImpl   interactions.cpp:158
namespace f4m_140e93e90 {
void MountInteraction_EndMountState();

void MountInteraction_EndInteractionFinalizeImpl(void)
{
    MountInteraction_EndMountState();
    return;
}
}   // namespace f4m_140e93e90

// @f4 0x140e93e90
// MountInteraction::SyncImpl   interactions.cpp:165
namespace f4m_140e93ea0 {
struct PackedReference
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long references;

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SceneObject
{
    void* vtable;
    void* owner;
    void* baseObject;
    void* state;
    PackedReference reference;
};

struct ScenePointer
{
    SceneObject* object;

    ScenePointer() : object(0) {}
    bool IsPresent() const { return object ? true : false; }

    void Release()
    {
        if (object)
            object->reference.Release();
    }
};

struct Request;
struct RequestPointer
{
    Request* request;
    explicit RequestPointer(Request* value);
    void Release(unsigned flags);
};

struct Request
{
    virtual void Destroy(unsigned flags);
    long references;
    uint32_t state;
    void* subject;

    unsigned MountInteraction_SyncImpl();
};

RequestPointer::RequestPointer(Request* value) : request(value)
{
    if (request)
        _InterlockedIncrement(&request->references);
}

void RequestPointer::Release(unsigned flags)
{
    Request* value = request;
    if (value && _InterlockedDecrement(&value->references) == 0)
        value->Destroy(flags);
}

struct RequestQueue;
extern RequestQueue* DAT_1458cee98;

void BSPointerHandleManagerInterface_GetSmartPointer(void** subject, ScenePointer* output);
bool RefrInteraction_GetTargetAsActor(Request* request, ScenePointer* output);
bool RefrInteraction_GetTargetHas3D(Request* request);
void ProcessLists_AddToSyncQueue(RequestQueue* queue, RequestPointer* request);
unsigned MountInteraction_SyncWithMount(Request* request, const ScenePointer* subject, const ScenePointer* target);

// src: PC_PDB_2019 0x140e93ea0
unsigned Request::MountInteraction_SyncImpl()
{
    unsigned result = 2;
    ScenePointer subjectReference;
    BSPointerHandleManagerInterface_GetSmartPointer(&subject, &subjectReference);
    ScenePointer targetReference;
    if (subjectReference.IsPresent())
    {
        if (RefrInteraction_GetTargetAsActor(this, &targetReference))
        {
            if (!RefrInteraction_GetTargetHas3D(this))
            {
                RequestPointer queued(this);
                ProcessLists_AddToSyncQueue(DAT_1458cee98, &queued);
                result = 1;
                queued.Release(result);
            }
            else
            {
                result = MountInteraction_SyncWithMount(this, &subjectReference, &targetReference);
            }
        }
        targetReference.Release();
        subjectReference.object->reference.Release();
    }
    return result;
}
}   // namespace f4m_140e93ea0

// @f4 0x140e94140
// MountInteraction::AssignInteractionImpl   interactions.cpp:222
namespace f4m_140e94150 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* self, void** out);
extern "C" void ExtraDataList_SetInteraction(void* self, void* arg);

struct Cls_140e94150 {
    uint8_t unk00[0x14];
    uint8_t unk14[0xec];
    void* unk100;
};

struct RefCounted_140e94150 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void MountInteraction_AssignInteractionImpl(Cls_140e94150* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(self->unk14, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        ExtraDataList_SetInteraction(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0x100), arg);
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x68 / 8])(ptr, 0x80000000U);
        RefCounted_140e94150* rc = reinterpret_cast<RefCounted_140e94150*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace f4m_140e94150

// @f4 0x140e946c0
// MountInteraction::BeginMountState   interactions.cpp:301
namespace f4m_140e946d0 {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData[0x18];
  ExtraDataList *spExtraList;
  bool IsAnOwner(const Actor *, bool, bool) const throw();
  TESForm *GetOwner() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class ExtraDataList {
public:
  bool GetOwnedNoCrime() const throw();
  TBO_InstanceData *GetInstanceData() const throw();
};
class MovementControl {
public:
  virtual ~MovementControl();
  virtual void SetSpeed(float) throw();
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void Initialize();
  virtual void Shutdown();
  virtual MovementControl *GetInterface(const void *);
  void SetControlsDriven() throw();
  void SetAIDriven() throw();
};
class Actor : public TESObjectREFR {
public:
  float GetLooking() const throw();
  void SetLooking(float) throw();
  void StealAlarm(TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *,
                  bool) throw();
  ActorHandle GetActorHandle() throw();
  bool QSupportsMountDirectControl() const throw();
};
extern MovementControllerNPC *const &Actor_QMovementControllerNPC(const Actor *) throw();
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[284];
    void (PlayerCharacter::*SetLastRiddenMount)(ActorHandle) throw();
    ActorHandle (PlayerCharacter::*QLastRiddenMount)() const throw();
  } *methods;
  ActorHandle Actor_GetActorHandle() throw();
};
extern PlayerCharacter *pPlayer;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float DAT_1437956a8;
extern const char IMovementSetPlayerControls_TypeString;
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager *DAT_1458d0888;
extern bool BGSDynamicPersistenceManager_DemoteReference(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *, bool) throw();
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager *, TESObjectREFR *,
                          PlayerCharacter *) throw();
class PlayerCamera {
public:
  char cameraState[0x64];
  ActorHandle hCameraTarget;
  void StartMountMode(const NiPointer<Actor> &) throw();
};
extern PlayerCamera *DAT_1458ceb28;
class RefrInteraction {
public:
  char syncState[0x10];
  ActorHandle hActor;
  bool GetTargetAsActor(NiPointer<Actor> &) const throw();
};
class MountInteraction : public RefrInteraction {
  void BeginMountState() throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
// src: PC_PDB_2019 0x140e946d0
void MountInteraction::BeginMountState() throw() {
  NiPointer<Actor> spactor;
  ActorHandles::GetSmartPointer(hActor, spactor);
  NiPointer<Actor> spmount;
  if (!spactor.ptr || !GetTargetAsActor(spmount))
    return;
  ExtraDataList *extra = spmount.ptr->spExtraList;
  TESForm *base = spmount.ptr->pObjectReference;
  BGSObjectInstance objInstance(base, extra->GetInstanceData());
  bool owned = spmount.ptr->IsAnOwner(spactor.ptr, true, false);
  if (!owned && !spmount.ptr->spExtraList->GetOwnedNoCrime()) {
    Actor *mount = spmount.ptr;
    spactor.ptr->StealAlarm(mount, &objInstance, 1, 0, mount->GetOwner(),
                            false);
  }
  if (spactor.ptr == TESObjectREFR_pPlayerRefr) {
    if (owned) {
      NiPointer<Actor> pprev(
          (pPlayer->*pPlayer->methods->QLastRiddenMount)());
      if (pprev.ptr != spmount.ptr) {
        if (pprev.ptr)
          BGSDynamicPersistenceManager_DemoteReference(DAT_1458d0888, pprev.ptr, pPlayer, false);
        BGSDynamicPersistenceManager_PromoteReference(DAT_1458d0888, spmount.ptr, pPlayer);
      }
      PlayerCharacter *player = pPlayer;
      (player->*player->methods->SetLastRiddenMount)(
          spmount.ptr->GetActorHandle());
    }
    PlayerCamera *camera = DAT_1458ceb28;
    if (pPlayer->Actor_GetActorHandle().value == camera->hCameraTarget.value)
      DAT_1458ceb28->StartMountMode(spmount);
    if (Actor_QMovementControllerNPC(spmount.ptr) &&
        spmount.ptr->QSupportsMountDirectControl()) {
      Actor_QMovementControllerNPC(spmount.ptr)->SetControlsDriven();
      MovementControl *control =
          Actor_QMovementControllerNPC(spmount.ptr)->GetInterface(&IMovementSetPlayerControls_TypeString);
      if (control)
        control->SetSpeed(DAT_1437956a8);
    }
  } else
    Actor_QMovementControllerNPC(spactor.ptr)->SetAIDriven();
  Actor *mount = spmount.ptr;
  mount->SetLooking(spactor.ptr->GetLooking());
}
}   // namespace f4m_140e946d0

// @f4 0x140e94b30
// <lambda_378f78f5e144204e06872b39f0d1c737>::operator()   aiprocess.h:1380
namespace f4m_140e94b40 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_378f78f5_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140e94b40

// @f4 0x140e94b60
// <lambda_087166ead61ac6c4630e3bcf3bc9491c>::operator()   aiprocess.h:1395
namespace f4m_140e94b70 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_087166ea_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140e94b70

// @f4 0x140e94b90
// <lambda_2b82992eb06588f71e74512583d07d0a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e94ba0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2b82992e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e94ba0

// @f4 0x140e94c10
// <lambda_1e21093cda96e2f6f2e1bca48cbde026>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e94c20 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1e21093c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e94c20

// @f4 0x140e94ca0
// <lambda_687f6c1d804659c7cfd6218e6b230130>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e94cb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_687f6c1d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e94cb0

// @f4 0x140e94cc0
// <lambda_687f6c1d804659c7cfd6218e6b230130>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e94cd0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_687f6c1d(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e94cd0

// @f4 0x140e94d10
// <lambda_01417fc1588a583d53225c6a1a04665f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e94d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e94d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e94d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e94d20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140e94d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_01417fc1_op_call(void* context, Entry140e94d20** item)
{
    EntryManager140e94d20* manager = DAT_1438ccfd0;
    Entry140e94d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e94d20

// @f4 0x140e94d60
// <lambda_01417fc1588a583d53225c6a1a04665f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e94d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_01417fc1(ManagedObject* const& object)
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
}   // namespace f4m_140e94d70

// @f4 0x140e94e00
// <lambda_fda10884a37b294180b43333b10fb583>::operator()   aiprocess.h:1441
namespace f4m_140e94e10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_fda10884_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e94e10

// @f4 0x140e94e40
// <lambda_aa9c08e9e04c674d28b3e785bfe599d1>::operator()   aiprocess.h:1453
namespace f4m_140e94e50 {
void BSTArray_Add_2(void* apArg1);

int lambda_aa9c08e9_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140e94e50

// @f4 0x140e94e80
// <lambda_6a542c0efd7af49453835ce653a7f555>::operator()   aiprocess.h:1441
namespace f4m_140e94e90 {
struct Form_140e94e90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e94e90
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140e94e90** form);

struct Functor_140e94e90
{
    const uint8_t* formType;
    Collector_140e94e90** collector;

    uint32_t operator()(Form_140e94e90** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_6a542c0e_op_call(Functor_140e94e90* self, Form_140e94e90** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e94e90

// @f4 0x140e94f30
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<BSTAnimationGraphDataChannel<Actor,int,ActorCopyGraphVariableChannel> *>   bstarray.inl:629
namespace f4m_140e94f40 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_3(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140e94f40

// @f4 0x140e94fa0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<BSTAnimationGraphDataChannel<Actor,float,ActorCopyGraphVariableChannel> *>   bstarray.inl:629
namespace f4m_140e94fb0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_4(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140e94fb0

// @f4 0x140e95090
// AutoRegisterCreator<MountInteraction,BSTCreateFactoryManager<enum RefrInteraction::INTERACT_METHOD,RefrInteraction,2> >::AutoRegisterCreator<MountInteraction,BSTCreateFactoryManager<enum RefrInteracti   bstcreatefactory.h:124
namespace f4m_140e950a0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d43588[];
extern const void* const DAT_142d435a8[];

struct FixedString140e950a0 {
    const char* data;
};

struct FactoryManager140e950a0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140e950a0* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString140e950a0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140e950a0 {
    const void* const* vftable;

    AutoRegisterCreator140e950a0* AutoRegisterCreator_ctor(const FixedString140e950a0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140e950a0* AutoRegisterCreator140e950a0::AutoRegisterCreator_ctor(const FixedString140e950a0& name)
{
    vftable = DAT_142d43588;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142d435a8;
    return this;
}
}   // namespace f4m_140e950a0

// @f4 0x140e950e0
// AutoRegisterFactory<BSTDerivedCreator<MountInteraction,RefrInteraction>,BSTCreateFactoryManager<enum RefrInteraction::INTERACT_METHOD,RefrInteraction,2> >::AutoRegisterFactory<BSTDerivedCreator<MountI   bstfactory.h:205
namespace f4m_140e950f0 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *DAT_142d43588;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor(RegisterObject *self, void *creator)
{
    self->vtable = &DAT_142d43588;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->unk008, creator, &registered);

    return self;
}
}   // namespace f4m_140e950f0

// @f4 0x140e95130
// BSTAnimationGraphDataChannel<Actor,int,ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel<Actor,int,ActorCopyGraphVariableChannel>   bsanimationgraphchannel.h:109
namespace f4m_140e95140 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const int& initial);
}   // namespace f4m_140e95140

// @f4 0x140e95190
// BSTAnimationGraphDataChannel<Actor,float,ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel<Actor,float,ActorCopyGraphVariableChannel>   bsanimationgraphchannel.h:109
namespace f4m_140e951a0 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorCopyGraphVariableChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    // Copies the name; the count is zeroed by the base.
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    // Zeroes the value before copying the initial one.
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140e951a0

// @f4 0x140e951f0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHe   bstarray.inl:56
namespace f4m_140e95200 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140e95200

// @f4 0x140e952c0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayH   bstarray.inl:155
namespace f4m_140e952d0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140e952d0 {
    virtual ~RefCountedItem_140e952d0();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140e952d0 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor(RefCountedItemArray_140e952d0* array)
{
    RefCountedItem_140e952d0** items = static_cast<RefCountedItem_140e952d0**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140e952d0* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140e952d0

// @f4 0x140e95350
// MountInteraction::~MountInteraction
namespace f4m_140e95360 {
// MountInteraction_dtor: runs BSTArray_dtor on its part at +0x20, then RefrInteraction_dtor on itself.
// src: reasoned (name unknown)
struct Inner_140e95360 {
    uint64_t unk00;  // 00

    void BSTArray_dtor();
};

struct Object_140e95360 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_140e95360 part;  // 20

    void RefrInteraction_dtor();
    void MountInteraction_dtor();
};

void Object_140e95360::MountInteraction_dtor()
{
    part.BSTArray_dtor();
    RefrInteraction_dtor();
}
}   // namespace f4m_140e95360

// @f4 0x140e95370
// AutoRegisterCreator<MountInteraction,BSTCreateFactoryManager<enum RefrInteraction::INTERACT_METHOD,RefrInteraction,2> >::`scalar deleting destructor'
namespace f4m_140e95380 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e95380

// @f4 0x140e953c0
// AutoRegisterFactory<BSTDerivedCreator<MountInteraction,RefrInteraction>,BSTCreateFactoryManager<enum RefrInteraction::INTERACT_METHOD,RefrInteraction,2> >::`scalar deleting destructor'
namespace f4m_140e953d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e953d0

// @f4 0x140e95410
// BSTAnimationGraphDataChannel<Actor,int,ActorCopyGraphVariableChannel>::`scalar deleting destructor'
namespace f4m_140e95420 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140e95420

// @f4 0x140e95480
// BSTAnimationGraphDataChannel<Actor,float,ActorCopyGraphVariableChannel>::`scalar deleting destructor'
namespace f4m_140e95490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d2d850[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTAnimationGraphDataChannel_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[0] = DAT_142d2d850;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140e95490

// @f4 0x140e954f0
// BSTDerivedCreator<MountInteraction,RefrInteraction>::`scalar deleting destructor'
namespace f4m_140e95500 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MountInteraction;

class RefrInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VRefrInteraction@@@@)
template <>
struct IBSTCreator<RefrInteraction> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMountInteraction@@VRefrInteraction@@@@)
template <>
struct BSTDerivedCreator<MountInteraction, RefrInteraction> : public IBSTCreator<RefrInteraction> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MountInteraction, RefrInteraction>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MountInteraction, RefrInteraction>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e95500

// @f4 0x140e95540
// MountInteraction::`scalar deleting destructor'
namespace f4m_140e95550 {
// MountInteraction_scalar_deleting_destructor: MountInteraction, virtual function slot 0 (deleting destructor): tears down
// the member at +0x20 and the base interaction, then returns the object to the small-block
// pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct MountInteractionData
{
    void BSTArray_dtor();
};

struct MountInteraction
{
    MountInteraction* MountInteraction_scalar_deleting_destructor(unsigned int a_flags);
    void RefrInteraction_dtor();

    unsigned char pad00[0x20];
    MountInteractionData data;
};

MountInteraction* MountInteraction::MountInteraction_scalar_deleting_destructor(unsigned int a_flags)
{
    data.BSTArray_dtor();
    RefrInteraction_dtor();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e95550

// @f4 0x140e955e0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140e955f0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140e955f0

// @f4 0x140e95620
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140e95630 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140e95630

// @f4 0x140e956a0
// BSTDerivedCreator<MountInteraction,RefrInteraction>::Create   bstcreatefactory.h:110
namespace f4m_140e956b0 {
class MemoryManager;
class MountInteraction;
class RefrInteraction;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MountInteraction* MountInteraction_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MountInteraction, RefrInteraction> {
public:
    virtual ~BSTDerivedCreator();
    virtual MountInteraction* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MountInteraction* BSTDerivedCreator<MountInteraction, RefrInteraction>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return MountInteraction_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140e956b0

// @f4 0x140e956f0
// BSTDerivedCreator<MountInteraction,RefrInteraction>::Destroy   bstcreatefactory.h:111
namespace f4m_140e95700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MountInteraction;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (.?AVRefrInteraction@@)
class RefrInteraction : public SyncQueueObj {
public:
    virtual ~RefrInteraction() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MountInteraction, RefrInteraction>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MountInteraction, RefrInteraction>* creator, RefrInteraction* object)
{
    delete object;
}
}   // namespace f4m_140e95700

// @f4 0x140e95710
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140e95720 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140e95720
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_140e95720* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140e95720

// @f4 0x140e95760
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140e95770 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_140e95770

// @f4 0x140e957a0
// BSTAnimationGraphDataChannel<Actor,int,ActorCopyGraphVariableChannel>::PollChannelUpdateImpl   bsanimationgraphchannel.h:119
namespace f4m_140e957b0 {
uint64_t ActorCopyGraphVariableChannel_op_call(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint32_t BSTAnimationGraphDataChannel_PollChannelUpdateImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    ActorCopyGraphVariableChannel_op_call((arg1 + 0x20), arg1 + 0x10, static_cast<uint32_t>(static_cast<uint8_t>(arg2)), value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
    return value3;
}
}   // namespace f4m_140e957b0

// @f4 0x140e957e0
// BSTAnimationGraphDataChannel<Actor,float,ActorCopyGraphVariableChannel>::PollChannelUpdateImpl   bsanimationgraphchannel.h:119
namespace f4m_140e957f0 {
extern "C" void ActorCopyGraphVariableChannel_op_call_2(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct FUN_140deed30_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_2(FUN_140deed30_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorCopyGraphVariableChannel_op_call_2(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace f4m_140e957f0

// @f4 0x140e95870
// BSTAnimationGraphDataChannel<Actor,int,ActorCopyGraphVariableChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140e95880 {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace f4m_140e95880

// @f4 0x140e95880
// BSTAnimationGraphDataChannel<Actor,float,ActorCopyGraphVariableChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140e95890 {
class Actor;

class ActorCopyGraphVariableChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_2(BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>* object)
{
}
}   // namespace f4m_140e95890

// @f4 0x142aa9830
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa9840 {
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
}   // namespace f4m_142aa9840

// @f4 0x142aa9860
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa9870 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa9870

// @f4 0x142aa9870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa9880 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa9880

// @f4 0x142aa9880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa9890 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa9890

// @f4 0x142aa9890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa98a0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa98a0

// @f4 0x142aa98a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa98b0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa98b0

// @f4 0x142aa98b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa98c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa98c0

// @f4 0x142aa98d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa98e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa98e0

// @f4 0x142aa98f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa9900 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa9900

// @f4 0x142aa9900
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa9910 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa9910

// @f4 0x142aa9990
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa99a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa99a0

// @f4 0x142aa99b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa99c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa99c0

// @f4 0x142aa99d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa99e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa99e0

// @f4 0x142aa99f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa9a00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa9a00

// @f4 0x142aa9a10
// `dynamic initializer for 'registerMountInteraction''   interactions.cpp:39
namespace f4m_142aa9a20 {
struct BSTScatterTable_142aa9a20 {
    uint8_t pad[0xd8];
    void* entries;
};

struct BSTFactoryManager_142aa9a20 {
    uint64_t pad;
    BSTScatterTable_142aa9a20 table;
};

struct NoOpPreviousValueFunctor_142aa9a20 {};

extern "C" {
    extern void* registerMountInteraction_f;

    extern const void* DAT_142d435a8[];
    void destroy_registerMountInteraction();
    int atexit(void (*func)(void));
    BSTFactoryManager_142aa9a20& BSTSingletonImplicit_QInstance();
    void BSCRC32_GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142aa9a20* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_142aa9a20& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142aa9a20* tbl);
}

static inline void InsertEntry_142aa9a20(BSTScatterTable_142aa9a20* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142aa9a20 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142aa9a20
int InitCreator_142aa9a20() {
    {
        uint32_t key = 0;
        void* creator = &registerMountInteraction_f;
        BSTFactoryManager_142aa9a20& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry_142aa9a20(&mgr.table, key, creator);
        registerMountInteraction_f = const_cast<void*>(static_cast<const void*>(DAT_142d435a8));
    }
    return atexit(destroy_registerMountInteraction);
}
}   // namespace f4m_142aa9a20

// @f4 0x142aa9ad0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa9ae0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7b94;
extern float DAT_145ac7b98;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7b94 = fBS2HkScaleSC_f;
	DAT_145ac7b98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa9ae0

// @f4 0x142aa9b00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa9b10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7b84;
extern float DAT_145ac7b88;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7b84 = fHk2BSScaleSC;
	DAT_145ac7b88 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa9b10

// @f4 0x142be0110
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be0120 {
// An object held by the handle table: the reference count sits just past its vtable pointer.
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// One slot of the handle table: the object pointer and the handle value.
struct HandleTableEntry
{
    BSHandleRefObject* object;  // 0x00
    uint64_t handleData;        // 0x08
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// Drops the table's reference to every object, last slot first, deleting those that reach zero.
// src: reasoned name (exit-time release of every reference held by the handle table)
void ReleaseHandleTableObjects()
{
    int slot = 0x1fffff;
    HandleTableEntry* entry = &DAT_1438cd038[0x200000];
    for (; slot >= 0; --slot)
    {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object)
        {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be0120

// @f4 0x142be0170
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be0180 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be0180

// @f4 0x142be0180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be0190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be0190

// @f4 0x142be0190
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be01a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be01a0

// @f4 0x142be01a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be01b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be01b0

// @f4 0x142be01f0
// `dynamic atexit destructor for 'registerMountInteraction''
namespace f4m_142be0200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d10d28;
extern void* registerMountInteraction_f;

void destroy_registerMountInteraction()
{
    registerMountInteraction_f = &DAT_142d10d28;
}
}   // namespace f4m_142be0200
