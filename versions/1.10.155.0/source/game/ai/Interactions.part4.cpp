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
