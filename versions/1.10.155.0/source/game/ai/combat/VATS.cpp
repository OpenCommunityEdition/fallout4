#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "Setting.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <atomic>
#include "BSSimpleList.h"
#include <xmmintrin.h>

// @f4 0x140fdf750
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fdf760 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fdf760

// @f4 0x140fdf7a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fdf7b0 {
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
}   // namespace f4m_140fdf7b0

// @f4 0x140fdf890
// VATSCommand::VATSCommand   vats.cpp:3119
namespace f4m_140fdf8a0 {
struct RefObj_fdf8a0 {
    void* vtbl;
    long refCount;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* p = rhs.m_pObject;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        m_pObject = p;
    }
};

extern "C" void HitData_ctor(void* dst, const void* src);

struct SubObj20 {
    uint8_t unk00[0xE0];
    SubObj20(const SubObj20& rhs) {
        HitData_ctor(this, &rhs);
    }
};

class VATSCommand {
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    NiPointer<RefObj_fdf8a0> unk10;
    uint64_t unk18;
    SubObj20 unk20;
    uint64_t unk100;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11C;
    uint8_t unk120;
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t b2 : 1;
    uint8_t b3 : 1;
    uint8_t b4 : 1;
    uint8_t b5 : 1;
    uint8_t b6 : 1;
    uint8_t b7 : 1;
    uint8_t c0 : 1;
    uint8_t c1 : 1;
    uint8_t c2 : 1;
    uint8_t c3 : 1;
    uint8_t c4 : 1;
    uint8_t c5 : 1;

    VATSCommand(const VATSCommand& rhs);
};

VATSCommand::VATSCommand(const VATSCommand& rhs)
    : unk00(0)
    , unk04(rhs.unk04)
    , unk08(rhs.unk08)
    , unk0C(rhs.unk0C)
    , unk10(rhs.unk10)
    , unk20(rhs.unk20)
    , unk100(rhs.unk100)
    , unk108(rhs.unk108)
    , unk10C(rhs.unk10C)
    , unk110(rhs.unk110)
    , unk114(rhs.unk114)
    , unk118(rhs.unk118)
    , unk11C(rhs.unk11C)
    , unk120(rhs.unk120)
    , b0(rhs.b0)
    , b1(rhs.b1)
    , b2(rhs.b2)
    , b3(rhs.b3)
    , b4(rhs.b4)
    , b5(rhs.b5)
    , b6(rhs.b6)
    , b7(rhs.b7)
    , c0(rhs.c0)
    , c1(rhs.c1)
    , c2(rhs.c2)
    , c3(rhs.c3)
    , c4(rhs.c4)
    , c5(rhs.c5) {
}
}   // namespace f4m_140fdf8a0

// @f4 0x140fdfa80
// VATSCommand::~VATSCommand   vats.cpp:3124
namespace f4m_140fdfa90 {
extern "C" void HitData_dtor(void* self);

struct RefCounted_140fdfa90 {
    void* vtable;
    long refCount;
};

struct Object_140fdfa90 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_140fdfa90* unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void VATSCommand_dtor(Object_140fdfa90* self)
{
    HitData_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted_140fdfa90* ref = self->unk10;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(RefCounted_140fdfa90*)>(vtable[1])(ref);
        }
    }
}
}   // namespace f4m_140fdfa90

// @f4 0x140fdfb30
// VATS::VATS   vats.cpp:1618
namespace f4m_140fdfb40 {
class VATS;
extern VATS *DAT_1458e2a30;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T, class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > {
  BSTSingletonSDM() { DAT_1458e2a30 = static_cast<T *>(this); }
};
template <class T> struct BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const T &aEvent, BSTEventSource<T> *apSource) = 0;
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
struct TESDeathEvent;
class Projectile;
class TESIdleForm;
class BSLight;
class TESObjectREFR;
class Actor;
class VATSCameraContext;
extern VATSCameraContext VATSUtils_CameraContext;

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
};
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class VATSCommand {
public:
  VATSCommand() throw();
  static void *operator new(unsigned __int64 aSize) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Allocate(aSize, 0, false);
  }
  long uiRefCount;
  char commandData[0x130 - 4];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(T *apPointer) throw() : pPointer(apPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  T *pPointer;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : pObject(0) {}
  T *pObject;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
template <class T> class BSTArray {
public:
  BSTArray() throw() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
};

struct SpinLockMember {
  volatile BSSpinLock lock;
  SpinLockMember() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};

namespace SettingHandlerMap {
void InstallSettingHandler(Setting *pSetting, void (*apFn)(const Setting &)) throw();
}
extern SettingT<INISettingCollection> bVATSCriticalDeathPlayback;
extern void VATSUtils_OnINIChange(const Setting &arSetting);

class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer<VATS> >,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  enum VATS_MODE_ENUM { VATS_MODE_NONE = 0 };
  VATS();
  virtual ~VATS();
  virtual unsigned ProcessEvent(const WeaponFiredEvent &aEvent, BSTEventSource<WeaponFiredEvent> *apSource);
  virtual unsigned ProcessEvent(const ProjectileBeginUpdateEvent &aEvent,
                                BSTEventSource<ProjectileBeginUpdateEvent> *apSource);
  virtual unsigned ProcessEvent(const TESHitEvent &aEvent, BSTEventSource<TESHitEvent> *apSource);
  virtual unsigned ProcessEvent(const TESDeathEvent &aEvent, BSTEventSource<TESDeathEvent> *apSource);

  BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;
  VATS_MODE_ENUM eMode;
  VATSCameraContext &rCameraContext;
  float fCastingAfterKillDelay;
  NiPointer<Projectile> spFirstProjectile;
  NiPointer<Projectile> spLastProjectile;
  float fFakeShotCounter;
  TESIdleForm *pMeleeAttack;
  NiPointer<BSLight> spVATSLight;
  int iKillCount;
  float fMagicTimeSlowdown;
  float fPlayerMagicTimeSlowdown;
  NiPointer<TESObjectREFR> spVATSTarget;
  NiPointer<Actor> spVATSAttacker;
  NiPointer<Actor> spStranger;
  NiPointer<Projectile> spPredictionProjectile;
  BSTSmartPointer<VATSCommand> spReloadCommand;
  BSTSmartPointer<VATSCommand> spSightedCommand;
  float fVATSPlaybackTimer;
  float fVATSCommandTimer;
  bool bProjectileNearTarget;
  bool bApplyCritical;
  bool bFirstAttackExecuted;
  bool bFirstAttackFired;
  bool bReadyForShutdown;
  bool bWantsStranger;
  SpinLockMember kSpinLock;
};

// src: PC_PDB_2019 0x140fdfb40
VATS::VATS()
    : eMode(VATS_MODE_NONE), rCameraContext(VATSUtils_CameraContext), fCastingAfterKillDelay(0), fFakeShotCounter(0),
      pMeleeAttack(0), iKillCount(0), fMagicTimeSlowdown(0), fPlayerMagicTimeSlowdown(0),
      spReloadCommand(new VATSCommand), spSightedCommand(new VATSCommand), fVATSPlaybackTimer(0),
      fVATSCommandTimer(0), bProjectileNearTarget(false), bApplyCritical(false), bFirstAttackExecuted(false),
      bFirstAttackFired(false), bReadyForShutdown(false), bWantsStranger(false) {
  SettingHandlerMap::InstallSettingHandler(&bVATSCriticalDeathPlayback, VATSUtils_OnINIChange);
}
}   // namespace f4m_140fdfb40

// @f4 0x140fdfcf0
// VATS::~VATS   vats.cpp:1624
namespace f4m_140fdfd00 {
extern "C" {
extern const unsigned char DAT_142cfa948[];
extern const unsigned char DAT_142d11070[];
extern const unsigned char DAT_142d58b28[];
extern const unsigned char DAT_142d58b40[];
extern const unsigned char DAT_142d58b58[];
extern const unsigned char DAT_142d58b70[];
extern const unsigned char DAT_142d58b88[];
extern const unsigned char DAT_142d58ba0[];
extern unsigned char bVATSCriticalDeathPlayback_f[];
extern unsigned __int64 DAT_1458e2a30;

void BSTSmartPointerIntrusiveRefCount_Release(void* p);
void VATS_ClearCommandList(void* self);
void VATSCameraContext_ClearContext(void* ctx);
void BSTArray_DestructItems(void* array, unsigned int start, unsigned int count);
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_Deallocate(void* p);
void BSTArrayHeapAllocator_dtor(void* p);
void SettingHandlerMap_UninstallSettingHandler(void* setting, void* callback);
void VATSUtils_OnINIChange();
}

struct HandleSubObject {
    void* vtable;            // +0
    volatile long refCount;  // +8
};

struct RefCountedObject {
    void* vtable;            // +0
    volatile long refCount;  // +8
};

struct VATSObject {
    void* weaponFiredVtable;          // 0x00
    void* projectileBeginVtable;      // 0x08
    void* hitVtable;                  // 0x10
    void* deathVtable;                // 0x18
    char pad20[8];                    // 0x20
    void* commandsData;               // 0x28
    unsigned int commandsCapacity;    // 0x30
    char pad34[4];                    // 0x34
    unsigned int commandsSize;        // 0x38
    char pad3c[0x0c];                 // 0x3c
    void* cameraContext;              // 0x48
    char pad50[8];                    // 0x50
    void* firstProjectile;            // 0x58
    void* lastProjectile;             // 0x60
    char pad68[0x10];                 // 0x68
    void* vatsLight;                  // 0x78
    char pad80[0x10];                 // 0x80
    void* vatsTarget;                 // 0x90
    void* vatsAttacker;               // 0x98
    void* stranger;                   // 0xa0
    void* predictionProjectile;       // 0xa8
    void* reloadCommand;              // 0xb0
    void* sightedCommand;             // 0xb8
};

// src: PC_PDB_2019 0x140fdfd00 - real name VATS::~VATS
void VATS_dtor(VATSObject* self)
{
    // Install this class's event-sink vtables.
    self->weaponFiredVtable = (void*)&DAT_142d58b58;
    self->projectileBeginVtable = (void*)&DAT_142d58b70;
    self->hitVtable = (void*)&DAT_142d58b88;
    self->deathVtable = (void*)&DAT_142d58ba0;

    SettingHandlerMap_UninstallSettingHandler((void*)&bVATSCriticalDeathPlayback_f, (void*)&VATSUtils_OnINIChange);
    VATS_ClearCommandList(self);
    VATSCameraContext_ClearContext(self->cameraContext);

    BSTSmartPointerIntrusiveRefCount_Release(self->sightedCommand);
    BSTSmartPointerIntrusiveRefCount_Release(self->reloadCommand);

    // Release the prediction projectile.
    if (self->predictionProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->predictionProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the stranger.
    if (self->stranger != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->stranger + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the attacker.
    if (self->vatsAttacker != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->vatsAttacker + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the target.
    if (self->vatsTarget != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->vatsTarget + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the VATS light.
    if (self->vatsLight != nullptr)
    {
        RefCountedObject* light = (RefCountedObject*)self->vatsLight;
        uint32_t newRefCount = _InterlockedDecrement(&light->refCount);
        if (newRefCount == 0)
            ((void (**)(RefCountedObject*))light->vtable)[1](light);
    }

    // Release the last projectile.
    if (self->lastProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->lastProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the first projectile.
    if (self->firstProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->firstProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Destroy the command array.
    if (self->commandsData != nullptr)
    {
        BSTArray_DestructItems(&self->commandsData, 0, self->commandsSize);
        BSTArrayHeapAllocator_Deallocate(&self->commandsData);
        self->commandsSize = 0;
    }
    BSTArrayBase_dtor(&self->commandsSize);
    BSTArrayHeapAllocator_dtor(&self->commandsData);

    // Restore the base event-sink vtables.
    self->deathVtable = (void*)&DAT_142d58b40;
    self->hitVtable = (void*)&DAT_142d11070;
    self->projectileBeginVtable = (void*)&DAT_142d58b28;
    self->weaponFiredVtable = (void*)&DAT_142cfa948;

    DAT_1458e2a30 = 0;
}
}   // namespace f4m_140fdfd00

// @f4 0x140fdfee0
// VATS::InitializeCommand   vats.cpp:3540
namespace f4m_140fdfef0 {
extern void* pPlayer;
extern uint32_t BGSEquipIndex_DEFAULT;

class Shared_140fdfef0
{
public:
    virtual void* Delete(uint32_t flags);
    long refCount;      // 0x08
};

struct Form_140fdfef0
{
    char pad00[0x2cf];
    char category;      // 0x2cf
};

struct Lookup_140fdfef0
{
    Form_140fdfef0* form;
    Shared_140fdfef0* ref;

    ~Lookup_140fdfef0() throw()
    {
        Shared_140fdfef0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->Delete(1);
    }
};

void Actor_GetCurrentWeapon(void* table, Lookup_140fdfef0* out, uint32_t key) throw();
int MapCategoryToGroup(int category) throw();

struct Entry_140fdfef0
{
    char pad00[4];
    int group;              // 0x04
    uint32_t id;            // 0x08
    char pad0c[0x114];
    uint8_t flags120;       // 0x120
    uint8_t flags121;       // 0x121

    void VATS_InitializeCommand(const uint32_t* id, int category);
};

void Entry_140fdfef0::VATS_InitializeCommand(const uint32_t* idPtr, int category)
{
    Form_140fdfef0* form;
    {
        Lookup_140fdfef0 lookup;
        Actor_GetCurrentWeapon(pPlayer, &lookup, BGSEquipIndex_DEFAULT);
        form = lookup.form;
    }
    if (category == 12)
        category = MapCategoryToGroup(form ? form->category : 12);
    group = category;
    id = *idPtr;
    uint8_t* f = &flags121;
    *f &= 0xef;
    flags120 = 1;
}
}   // namespace f4m_140fdfef0

// @f4 0x140fe02f0
// VATS::IsValidForCritical   vats.cpp:4442
namespace f4m_140fe0300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x119];
    unsigned char m122; // +0x122
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
unsigned char ActionPoints_IsAttackAction(int);

unsigned char VATS_IsValidForCritical(Object* apArg1)
{
    Object2* tmp;
    void* value2;
    void* value;
    Object4* sub;
    long result;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->m8, &tmp);
    Object3* value3;
    unsigned char value4;
    if (tmp != 0)
    {
        value = tmp;
        if (!((((tmp->vf192(0) == 0 && ActionPoints_IsAttackAction(apArg1->m4) != 0) && (apArg1->m122 & 2) == 0) && (apArg1->m122 & 1) == 0) && (apArg1->m122 & 4) == 0))
        {
            value2 = value;
            goto L_64;
        }
        value3 = (Object3*)value;
        value4 = 1;
    }
    else
    {
        value2 = tmp;
        L_64: ;
        value3 = (Object3*)value2;
        value4 = 0;
    }
    if (value3 != 0)
    {
        sub = (Object4*)&value3->m20;
        result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    return value4;
}
}   // namespace f4m_140fe0300

// @f4 0x140fe04c0
// VATS::SetupSightedCommand   vats.cpp:4478
namespace f4m_140fe04d0 {
// src: PC_PDB_2019 0x140fe04d0

struct RefCounted_140fe04d0
{
	virtual void vf00(unsigned int flags);
	virtual void vf08();
	long refCount;  // 08
};

struct BSUntypedPointerHandle_140fe04d0
{
	unsigned int value;
};

struct BSPointerHandle_140fe04d0
{
	BSUntypedPointerHandle_140fe04d0 handle;
	BSPointerHandle_140fe04d0(const BSPointerHandle_140fe04d0& o) : handle(o.handle) {}
};

struct NiPointer_140fe04d0
{
	RefCounted_140fe04d0* object;

	NiPointer_140fe04d0& operator=(const NiPointer_140fe04d0& o)
	{
		RefCounted_140fe04d0* old = object;
		RefCounted_140fe04d0* n = o.object;
		if (old != n) {
			if (n)
				_InterlockedIncrement(&n->refCount);
			object = n;
			if (old) {
				if (_InterlockedDecrement(&old->refCount) == 0)
					old->vf08();
			}
		}
		return *this;
	}
};

struct VATSCommand_140fe04d0
{
	unsigned int unk00;
	unsigned int type;  // 04
	unsigned int target;  // 08
	unsigned int unk0c;
	NiPointer_140fe04d0 aim;  // 10
	unsigned int unk18;
	unsigned int unk1c;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2c;
	unsigned int unk30;
	unsigned int unk34;
	unsigned int unk38;
	unsigned int unk3c;
	unsigned int unk40;
	unsigned int unk44;
	unsigned int unk48;
	unsigned int unk4c;
	unsigned int unk50;
	unsigned int unk54;
	unsigned int unk58;
	unsigned int unk5c;
	unsigned int unk60;
	unsigned int unk64;
	unsigned int unk68;
	unsigned int unk6c;
	unsigned int unk70;
	unsigned int unk74;
	unsigned int unk78;
	unsigned int unk7c;
	unsigned int unk80;
	unsigned int unk84;
	unsigned int unk88;
	unsigned int unk8c;
	unsigned int unk90;
	unsigned int unk94;
	unsigned int unk98;
	unsigned int unk9c;
	unsigned int unka0;
	unsigned int unka4;
	unsigned int unka8;
	unsigned int unkac;
	unsigned int unkb0;
	unsigned int unkb4;
	unsigned int unkb8;
	unsigned int unkbc;
	unsigned int unkc0;
	unsigned int unkc4;
	unsigned int unkc8;
	unsigned int unkcc;
	unsigned int unkd0;
	unsigned int unkd4;
	unsigned int unkd8;
	unsigned int unkdc;
	unsigned int unke0;
	unsigned int unke4;
	unsigned int unke8;
	unsigned int unkec;
	unsigned int unkf0;
	unsigned int unkf4;
	unsigned int unkf8;
	unsigned int unkfc;
	unsigned int unk100;
	unsigned int unk104;
	unsigned int unk108;
	float unk10c;
	unsigned int unk110;
	unsigned int unk114;
	unsigned int unk118;
	unsigned int unk11c;
	unsigned char unk120;
	unsigned char unk121;

	void SetTarget(const BSPointerHandle_140fe04d0& h) { target = h.handle.value; }
};

struct SmartPointerCommand_140fe04d0
{
	VATSCommand_140fe04d0* object;
};

class BGSEquipIndex
{
public:
	unsigned int index;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
	T* object;
	RefCounted_140fe04d0* instanceData;
};

class Actor
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const;
};

extern Actor* pPlayer;
extern unsigned int BGSEquipIndex_DEFAULT;
extern float DAT_1437b32d0;

struct VATS_140fe04d0
{
	static void VATS_SetupSightedCommand(const SmartPointerCommand_140fe04d0& aspSightCommand, BSPointerHandle_140fe04d0 ahTarget, const NiPointer_140fe04d0& aspAimObj);
};

void VATS_140fe04d0::VATS_SetupSightedCommand(const SmartPointerCommand_140fe04d0& aspSightCommand, BSPointerHandle_140fe04d0 ahTarget, const NiPointer_140fe04d0& aspAimObj)
{
	BSPointerHandle_140fe04d0 target(ahTarget);
	VATSCommand_140fe04d0* cmd = aspSightCommand.object;
	BGSEquipIndex equip = { BGSEquipIndex_DEFAULT };
	BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(equip);
	RefCounted_140fe04d0* instance = weapon.instanceData;
	if (instance) {
		if (_InterlockedDecrement(&instance->refCount) == 0)
			instance->vf00(1);
	}
	cmd->type = 0xb;
	cmd->SetTarget(target);
	unsigned char& flags = cmd->unk121;
	flags &= 0xef;
	cmd->unk120 = 1;
	aspSightCommand.object->unk121 |= 8;
	aspSightCommand.object->unk10c = DAT_1437b32d0;
	aspSightCommand.object->aim = aspAimObj;
}
}   // namespace f4m_140fe04d0

// @f4 0x140fe05a0
// VATS::SetupReloadCommand   vats.cpp:4490
namespace f4m_140fe05b0 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { iHandle = arOther.iHandle; return *this; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& arOther) { H::operator=(arOther); return *this; }
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* pObject)
	{
		T* pOld = m_pObject;
		if (pOld != pObject)
		{
			if (pObject)
				pObject->IncRefCount();
			m_pObject = pObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

	T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if (_InterlockedDecrement((long*)&m_uiRefCount) == 0)
			DeleteThis();
	}
};

class TBO_InstanceData
{
public:
	virtual void Release(uint32_t auiFlags);
	uint32_t uiRefCount;
};

class TESForm;
class TESObjectWEAP;

class BGSObjectInstance
{
public:
	BGSObjectInstance(const BGSObjectInstance& a);
	~BGSObjectInstance()
	{
		TBO_InstanceData* p = pInstanceData;
		if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
			p->Release(1);
	}

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

template <class T, class R>
class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class Actor
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter;


extern Actor* pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class ActionPoints
{
public:
	enum Action
	{
		RELOAD = 5
	};
	static float GetActionPoints(Action aeAction, bool abA, bool abB);
};

class VATSCommand
{
public:
	uint32_t uiRefCount;
	uint32_t eType;
	BSPointerHandle<TESObjectREFR> hTarget;
	NiPointer<NiAVObject> spAimObj;
	char pad18[0x108 - 0x18];
	float fAPCost;
	char pad10c[0x120 - 0x10c];
	void SetupReload(BSPointerHandle<TESObjectREFR> ahTarget)
	{
		{
			BGSObjectInstanceT<TESObjectWEAP> kWeapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
		}
		eType = ActionPoints::RELOAD;
		hTarget = ahTarget;
		ucFlags &= ~0x10;
		bReady = true;
	}
	bool bReady;
	uint8_t ucFlags;
};

class VATS
{
public:
	static void SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspReloadCommand, BSPointerHandle<TESObjectREFR> ahTarget, const NiPointer<NiAVObject>& aspAimObj);
};

// src: PC_PDB_2019 0x140fe05b0
void VATS::SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspReloadCommand, BSPointerHandle<TESObjectREFR> ahTarget, const NiPointer<NiAVObject>& aspAimObj)
{
	aspReloadCommand->SetupReload(ahTarget);
	aspReloadCommand->fAPCost = ActionPoints::GetActionPoints(ActionPoints::RELOAD, true, false);
	aspReloadCommand->ucFlags |= 8;
	aspReloadCommand->spAimObj = aspAimObj;
}
}   // namespace f4m_140fe05b0

// @f4 0x140fe0680
// VATS::InitVATSActor   vats.cpp:4535
namespace f4m_140fe0690 {
class TESObjectREFR;

extern void* DAT_1459dc520;

struct ObjectRefPointer
{
    TESObjectREFR* object;

    ObjectRefPointer& NiPointer_op_assign(TESObjectREFR* ref);
};

struct RefTracker
{
    uint8_t unk00[0xa0];
    ObjectRefPointer ref;

    void VATS_InitVATSActor(TESObjectREFR* candidate);
};

// Takes the candidate reference when none is held yet and its field at +0xe0 is the expected one.
void RefTracker::VATS_InitVATSActor(TESObjectREFR* candidate)
{
    if (!ref.object && candidate && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(candidate) + 0xe0) == DAT_1459dc520)
        ref.NiPointer_op_assign(candidate);
}
}   // namespace f4m_140fe0690

// @f4 0x140fe06b0
// VATS::ClearVATSActors   vats.cpp:4548
namespace f4m_140fe06c0 {
class TESForm
{
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    inline NiPointer() : m_pObject(0) {}

    inline NiPointer<T>& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

class VATS
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    NiPointer<TESObjectREFR> spVATSTarget;   // 0x90
    NiPointer<Actor> spVATSAttacker;         // 0x98
    NiPointer<Actor> spStranger;             // 0xa0

    void ClearVATSActors();
};

// src: PC_PDB_2019 0x140fe06c0
void VATS::ClearVATSActors()
{
    spStranger = 0;
    spVATSAttacker = 0;
    spVATSTarget = 0;
}
}   // namespace f4m_140fe06c0

// @f4 0x140fe0d20
// VATS::GetPlayerDamageTakenMult   vats.cpp:4391
namespace f4m_140fe0d30 {
extern "C" void* DAT_1458d0898;
extern "C" float DAT_143726bd0;
extern "C" float DAT_143726be8;
extern "C" float DAT_142c48d60;
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" bool UI_GetMenuOpen(void* a, void* b);

struct Cls_140fe0d30 {
    uint8_t unk00[0x40];
    uint32_t f40;
};

extern "C" float VATS_GetPlayerDamageTakenMult(Cls_140fe0d30* self)
{
    if (self->f40 != 0) {
        return DAT_143726bd0;
    }
    void* rbx = DAT_1458d0898;
    void* rax = InterfaceStrings_QVATSMenu();
    if (UI_GetMenuOpen(rbx, rax)) {
        return DAT_143726be8;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140fe0d30

// @f4 0x140fe0d80
// VATS::GetTargetLimb   vats.cpp:4397
namespace f4m_140fe0d90 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct QueuedRequest140fe0d90 {
    volatile long refCount; // 00
    uint32_t unk04;         // 04
    uint32_t unk08;         // 08
    uint32_t id;            // 0C
};

void BSTSmartPointerIntrusiveRefCount_Release(QueuedRequest140fe0d90* request) throw(); // drops one reference

class QueuedRequestPtr140fe0d90 {
public:
    QueuedRequestPtr140fe0d90() : ptr(0) {}
    ~QueuedRequestPtr140fe0d90() { BSTSmartPointerIntrusiveRefCount_Release(ptr); }
    QueuedRequestPtr140fe0d90& operator=(QueuedRequest140fe0d90* object)
    {
        QueuedRequest140fe0d90* old = ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        BSTSmartPointerIntrusiveRefCount_Release(old);
        return *this;
    }

    QueuedRequest140fe0d90* ptr;
};

class RequestQueue140fe0d90 {
public:
    uint32_t GetFrontRequestId();

    uint8_t unk00[0x28];
    QueuedRequest140fe0d90** requests; // 28
    uint8_t unk30[8];
    uint32_t requestCount;             // 38
    uint8_t unk3C[0xd0 - 0x3c];
    BSSpinLock lock;                   // D0
};

// src: reasoned name (id of the first queued request, or -1 when the queue is empty)
uint32_t RequestQueue140fe0d90::GetFrontRequestId()
{
    QueuedRequestPtr140fe0d90 front;
    bool found;
    {
        BSAutoLock guard(&lock);
        if (requestCount != 0 && requests[0])
            front = requests[0];
        found = front.ptr != 0;
    }
    return found ? front.ptr->id : 0xffffffff;
}
}   // namespace f4m_140fe0d90

// @f4 0x140fe10b0
// VATS::SetForce1stPerson   vats.cpp:4514
namespace f4m_140fe10c0 {
// VATS_SetForce1stPerson: set a byte on the sub-object pointed to by field 0x48.
// src: reasoned â€” chained pointer load then byte store (Q4).
void VATS_SetForce1stPerson(void* self, unsigned char v) {
    void* inner = *(void**)((char*)self + 0x48);
    *(unsigned char*)((char*)inner + 0x6d) = v;
}
}   // namespace f4m_140fe10c0

// @f4 0x140fe2060
// VATS::QueueAction   vats.cpp:1807
namespace f4m_140fe2070 {
// addr: 0x140fe2070
// src: PC_PDB_2019 0x140fe2070
// src: reasoned from disassembly

struct Action_140fe2070 {
    long m_uiRefCount;
};

struct ActionArray_140fe2070 : public BSTArrayHeapAllocator {
    BSTArrayBase base;
};

class VATS_140fe2070 {
public:
    void VATS_QueueAction(Action_140fe2070* arCommand);

    char pad0[0x28];
    ActionArray_140fe2070 kActions;
};

void VATS_140fe2070::VATS_QueueAction(Action_140fe2070* arCommand)
{
    ActionArray_140fe2070* pArray = &kActions;
    uint32_t uiCapacity = pArray->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(pArray);
    uint32_t uiIndex = pArray->base.AddUninitialized(kFunctor, uiCapacity, 8);
    if (uiIndex != 0xFFFFFFFF) {
        Action_140fe2070** ppSlot = static_cast<Action_140fe2070**>(pArray->data) + uiIndex;
        if (ppSlot) {
            *ppSlot = arCommand;
            if (arCommand)
                _InterlockedIncrement(&arCommand->m_uiRefCount);
        }
    }
}
}   // namespace f4m_140fe2070

// @f4 0x140fe2280
// VATS::GetCurrentAction   vats.cpp:1815
namespace f4m_140fe2290 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Ref_140fe2290 {
    volatile long refCount;
};

struct Inner_140fe2290 {
    Ref_140fe2290* ptr0;
};

struct Obj_140fe2290 {
    uint8_t unk00[0x28];
    Inner_140fe2290* ptr28;
    uint8_t unk30[8];
    uint32_t count38;
    uint8_t unk3c[0x94];
    BSSpinLock lock;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release(Ref_140fe2290* p);

bool VATS_GetCurrentAction(Obj_140fe2290* self, Ref_140fe2290** out) {
    LockGuard guard(&self->lock);
    if (*out) {
        Ref_140fe2290* old = *out;
        *out = 0;
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }
    if (self->count38) {
        Ref_140fe2290* p = self->ptr28->ptr0;
        Ref_140fe2290* cur = *out;
        if (p != cur) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            *out = p;
            BSTSmartPointerIntrusiveRefCount_Release(cur);
        }
    }
    return *out != 0;
}
}   // namespace f4m_140fe2290

// @f4 0x140fe3750
// VATS::SetFirstProjectile   vats.cpp:2510
namespace f4m_140fe3760 {
class NiAVObject;
class VATSCommand;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class ProjectileBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D();
    uint8_t pad08[0x18];
};

class Projectile : public ProjectileBase, public NiRefObject {
public:
    uint8_t pad30[0x260 - 0x30];
    uint32_t uiFlags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class Actor {
public:
    uint8_t pad00[0x130];
    uint32_t uiFlags130;
};

class BGSCameraShot {
public:
    void SetCameraLocation(NiAVObject* apObject);
    void SetCameraTarget(NiAVObject* apObject);
    uint8_t pad00[0x60];
    int iField60;
    int iLocationMode;
    int iTargetMode;
    uint8_t pad6c[0x88 - 0x6c];
    float fField88;
};

enum ATTACK_STATE_ENUM { ATTACK_STATE_0 };

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(const VATSCommand& arCommand, ATTACK_STATE_ENUM aeState,
        const NiPointer<Projectile>& aspFirst, const NiPointer<Projectile>& aspLast);
    uint8_t pad00[0x18];
    BGSCameraShot* pShot;
    int iField20[4];
    int iField30;
    uint8_t pad34[0x4c - 0x34];
    float fField4c;
    uint8_t pad50[0x68 - 0x50];
    bool bField68;
    uint8_t pad69[2];
    bool bField6b;
};

struct VATSCommandArray : BSTArrayHeapAllocator, BSTArrayBase {};

class VATS {
public:
    void SetFirstProjectile(const NiPointer<Projectile>& aspProjectile);

    uint8_t pad00[0x28];
    VATSCommandArray CommandsA;
    uint8_t pad40[0x48 - 0x40];
    VATSCameraContext* rCameraContext;
    uint8_t pad50[0x58 - 0x50];
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    uint8_t pad68[0x98 - 0x68];
    NiPointer<Actor> spVATSAttacker;
    uint8_t pada0[0xc8 - 0xa0];
    bool bProjectileNearTarget;
};

// src: PC_PDB_2019 0x140fe3760
void VATS::SetFirstProjectile(const NiPointer<Projectile>& aspProjectile)
{
    if (aspProjectile.m_pObject && (aspProjectile.m_pObject->uiFlags & 1))
        return;

    Projectile* pOld = spFirstProjectile.m_pObject;
    uint64_t ullFlags = 0;
    if (pOld)
        ullFlags = pOld->uiFlags;
    if (pOld && ((uint8_t)(ullFlags >> 31) & 1)) {
        BGSCameraShot* pShot = rCameraContext->pShot;
        if (pShot && !(0.0f >= pShot->fField88))
            bProjectileNearTarget = true;
    }

    Projectile* pNew = aspProjectile.m_pObject;
    if (pOld != pNew) {
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        spFirstProjectile.m_pObject = pNew;
        if (pOld) {
            NiRefObject* pRef = pOld;
            if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                pRef->DeleteThis();
        }
    }

    if (rCameraContext->pShot) {
        if (rCameraContext->pShot->iLocationMode == 1) {
            if (aspProjectile.m_pObject)
                rCameraContext->pShot->SetCameraLocation(aspProjectile.m_pObject->Get3D());
            else
                rCameraContext->pShot->SetCameraLocation(0);
        }
        BGSCameraShot* pShot = rCameraContext->pShot;
        if (pShot->iTargetMode == 1) {
            if (aspProjectile.m_pObject)
                rCameraContext->pShot->SetCameraTarget(aspProjectile.m_pObject->Get3D());
            else
                pShot->SetCameraTarget(0);
        }
    if (CommandsA.size && spVATSAttacker.m_pObject) {
        VATSCommand* const* pCommands = (VATSCommand* const*)CommandsA.data;
        rCameraContext->UpdateCurrentCameraAction(**pCommands,
            (ATTACK_STATE_ENUM)((spVATSAttacker.m_pObject->uiFlags130 >> 25) & 7),
            spFirstProjectile, spLastProjectile);
    }

    if (aspProjectile.m_pObject) {
        VATSCameraContext* pContext = rCameraContext;
        if (pContext->iField30 > pContext->pShot->iField60) {
            if (0.0f >= pContext->fField4c || pContext->bField6b)
                pContext->bField68 = true;
        }
    }
    }
}
}   // namespace f4m_140fe3760

// @f4 0x140fe38e0
// VATS::SetLastProjectile   vats.cpp:2550
namespace f4m_140fe38f0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x60.
struct ReferenceHolder180 {
    char unk000[0x60];
    HandleTargetReference* reference;  // 60
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void VATS_SetLastProjectile(ReferenceHolder180* holder, HandleTargetReference* const* source)
{
    HandleTargetReference* object = *source;
    HandleTargetReference* old = holder->reference;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        holder->reference = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fe38f0

// @f4 0x140fe3930
// VATS::UpdateFollowCameraLocation   vats.cpp:2557
namespace f4m_140fe3940 {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}

    float x;
    float y;
    float z;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSCameraShot {
public:
    void Update(float afTime, NiPoint3 aTargetLocation);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    int iUnknown60;
    int iUnknown64;
    int iUnknown68;
    unsigned int uiUnknown6C;
};

class PlayerCamera {
public:
    void UpdateCamera();
};

class VATSCameraContext {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    BGSCameraShot* pShotUnknown18;
};

class Projectile;

// PlayerCamera singleton instance (pinstanceS).
extern PlayerCamera* DAT_1458ceb28;
// NiPoint3 global, initialized data: { FLT_MAX, FLT_MAX, FLT_MAX }.
extern NiPoint3 NiPoint3_INFINITY_POINT3;

class VATS {
public:
    virtual void VirtualSlot00();

    void UpdateFollowCameraLocation(Projectile* apProjectile);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    int eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    void* pMeleeAttack;
    void* spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    void* spVATSTarget;
    void* spVATSAttacker;
    void* spStranger;
    void* spPredictionProjectile;
    void* spReloadCommand;
    void* spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
};

// src: PC_PDB_2019 0x140fe3940
void VATS::UpdateFollowCameraLocation(Projectile* apProjectile) {
    BGSCameraShot* pShot = rCameraContext.pShotUnknown18;
    if (pShot && pShot->iUnknown64 == 1 && (pShot->uiUnknown6C & 1)) {
        const NiPointer<Projectile>& spProjectile = spFirstProjectile ? spFirstProjectile : spLastProjectile;
        if (spProjectile && spProjectile == apProjectile) {
            pShot->Update(fVATSPlaybackTimer, NiPoint3_INFINITY_POINT3);
            DAT_1458ceb28->UpdateCamera();
        }
    }
}
}   // namespace f4m_140fe3940

// @f4 0x140fe39d0
// VATS::SetForceCameraPath   vats.cpp:1802
namespace f4m_140fe39e0 {
// VATS_SetForceCameraPath: set qword at the object pointed to by field 0x48.
// src: reasoned â€” chained pointer load then qword store (Q4).
void VATS_SetForceCameraPath(void* self, long long v) {
    void* inner = *(void**)((char*)self + 0x48);
    *(long long*)inner = v;
}
}   // namespace f4m_140fe39e0

// @f4 0x140fe3d90
// VATS::GetUpdateMult   vats.cpp:2683
namespace f4m_140fe3da0 {
// A form with its type byte at 0x1a (0x41 = actor).
struct Form_140fe3da0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

extern Form_140fe3da0* TESObjectREFR_pPlayerRefr; // the player

struct Object_140fe3da0;
void VATS_GetPlayerUpdateMult(Object_140fe3da0* object, Form_140fe3da0* form);
void VATS_GetTargetUpdateMult(Object_140fe3da0* object, Form_140fe3da0* form);

struct Object_140fe3da0
{
    void VATS_GetUpdateMult(Form_140fe3da0* form);

    uint8_t         unk00[0xa0];
    Form_140fe3da0* target; // 0xa0
};

// Takes the first path for the player or this object's target actor, the second for everything else.
void Object_140fe3da0::VATS_GetUpdateMult(Form_140fe3da0* form)
{
    if (form)
    {
        Form_140fe3da0* actor = form->formType == 0x41 ? form : NULL;
        if (actor && (actor == TESObjectREFR_pPlayerRefr || (target && actor == target)))
        {
            VATS_GetPlayerUpdateMult(this, form);
            return;
        }
    }
    VATS_GetTargetUpdateMult(this, form);
}
}   // namespace f4m_140fe3da0

// @f4 0x140fe3dd0
// VATS::ClearCommandList   vats.cpp:2918
namespace f4m_140fe3de0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Holds the spin lock for its scope.
struct BSAutoLock_140fe3de0
{
    explicit BSAutoLock_140fe3de0(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_140fe3de0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Item_140fe3de0
{
    volatile long refCount;     // 0x00
};

void BSTSmartPointerIntrusiveRefCount_Release(Item_140fe3de0* item) throw();      // releases a reference

struct ItemPtr_140fe3de0
{
    ItemPtr_140fe3de0() throw() : ptr(0) {}
    ~ItemPtr_140fe3de0() throw() { BSTSmartPointerIntrusiveRefCount_Release(ptr); }

    void Set(Item_140fe3de0* item) throw()
    {
        Item_140fe3de0* old = ptr;
        ptr = item;
        if (item)
            _InterlockedIncrement(&item->refCount);
        BSTSmartPointerIntrusiveRefCount_Release(old);
    }

    Item_140fe3de0* ptr;
};

class NiRefObject_140fe3de0
{
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Holder_140fe3de0
{
    char pad00[0x10];
    NiRefObject_140fe3de0* object;  // 0x10

    void Clear() throw()
    {
        NiRefObject_140fe3de0* o = object;
        if (o)
        {
            object = 0;
            if (AtomicDecrement(&o->refCount) == 0)
                o->DeleteThis();
        }
    }
};

struct ItemArray_140fe3de0
{
    Item_140fe3de0** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void Clear() throw();
};

void VATSUtils_StopCommandAction(Item_140fe3de0* item, void* target) throw();
void BSTArray_DestructItems(ItemArray_140fe3de0* array, uint32_t first, uint32_t count) throw();

inline void ItemArray_140fe3de0::Clear() throw()
{
    if (data)
    {
        BSTArray_DestructItems(this, 0, size);
        size = 0;
    }
}

struct Queue_140fe3de0
{
    char pad00[0x28];
    ItemArray_140fe3de0 items;      // 0x28
    char pad40[0x30];
    void* pending;                  // 0x70
    char pad78[0x20];
    void* target;                   // 0x98
    char pada0[0x10];
    Holder_140fe3de0* holderB;      // 0xb0
    Holder_140fe3de0* holderA;      // 0xb8
    char padc0[0x10];
    BSSpinLock lock;                // 0xd0

    void VATS_ClearCommandList();
};

void Queue_140fe3de0::VATS_ClearCommandList()
{
    ItemPtr_140fe3de0 first;
    bool hasFirst;
    {
        BSAutoLock_140fe3de0 guard(&lock);
        if (items.size != 0)
        {
            Item_140fe3de0* item = items.data[0];
            if (item)
                first.Set(item);
        }
        hasFirst = first.ptr != 0;
    }
    if (hasFirst && target)
        VATSUtils_StopCommandAction(first.ptr, target);
    if (pending)
        pending = 0;
    if (holderA)
        holderA->Clear();
    if (holderB)
        holderB->Clear();
    items.Clear();
}
}   // namespace f4m_140fe3de0

// @f4 0x140fe3f70
// VATS::GetCurrentCamera   vats.cpp:1797
namespace f4m_140fe3f80 {
struct Inner140fe3f80 {
    void* f00;
    void* f08;
    void* f10;
    void* value;
};

struct Self140fe3f80 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40;
    Inner140fe3f80* inner;
};

// src: reasoned — returns a pointer held by a sub-object
void* VATS_GetCurrentCamera(Self140fe3f80* self)
{
    return self->inner->value;
}
}   // namespace f4m_140fe3f80

// @f4 0x140fe3f80
// VATS::GetCurrentCameraTimer   vats.cpp:1798
namespace f4m_140fe3f90 {
struct Inner_140fe3f90
{
    uint8_t unk00[0x48];
    float value; // 0x48
};

struct Object_140fe3f90
{
    float VATS_GetCurrentCameraTimer() const;

    uint8_t unk00[0x48];
    Inner_140fe3f90* inner; // 0x48
};

// Returns the inner object's value.
float Object_140fe3f90::VATS_GetCurrentCameraTimer() const
{
    return inner->value;
}
}   // namespace f4m_140fe3f90

// @f4 0x140fe3f90
// VATS::GetCurrentCameraMinTimer   vats.cpp:1799
namespace f4m_140fe3fa0 {
struct Inner_140fe3fa0
{
    uint8_t unk00[0x4C];
    float value; // 0x4C
};

struct Object_140fe3fa0
{
    float VATS_GetCurrentCameraMinTimer() const;

    uint8_t unk00[0x48];
    Inner_140fe3fa0* inner; // 0x48
};

// Returns the inner object's value.
float Object_140fe3fa0::VATS_GetCurrentCameraMinTimer() const
{
    return inner->value;
}
}   // namespace f4m_140fe3fa0

// @f4 0x140fe4070
// VATS::ApplyCritical   vats.cpp:4126
namespace f4m_140fe4080 {
// State carried by an entry in the pending queue; the flag byte records which
// reasons keep the entry from being consumed.
struct PendingEntry {
    uint64_t i_000; uint64_t i_008; uint64_t i_010; uint64_t i_018;
    uint64_t i_020; uint64_t i_028; uint64_t i_030; uint64_t i_038;
    uint64_t i_040; uint64_t i_048; uint64_t i_050; uint64_t i_058;
    uint64_t i_060; uint64_t i_068; uint64_t i_070; uint64_t i_078;
    uint64_t i_080; uint64_t i_088; uint64_t i_090; uint64_t i_098;
    uint64_t i_0a0; uint64_t i_0a8; uint64_t i_0b0; uint64_t i_0b8;
    uint64_t i_0c0; uint64_t i_0c8; uint64_t i_0d0; uint64_t i_0d8;
    uint64_t i_0e0; uint64_t i_0e8; uint64_t i_0f0; uint64_t i_0f8;
    uint64_t i_100; uint64_t i_108; uint64_t i_110; uint64_t i_118;
    uint8_t i_120;
    uint8_t i_121;
    uint8_t flags;
};

// Owner of the pending queue.  The queue is a run of entry pointers with a
// separate count; the trailing flag is set once an entry has been consumed.
struct QueueOwner {
    PendingEntry** begin() const { return count == 0 ? nullptr : entries; }
    PendingEntry** end() const { return count == 0 ? nullptr : entries + count; }
    bool isConsumed() const { return consumed; }
    uint64_t q_000; uint64_t q_008; uint64_t q_010; uint64_t q_018; uint64_t q_020;
    PendingEntry** entries;
    uint64_t q_030;
    uint32_t count;
    uint32_t r_03c;
    uint64_t r_040; uint64_t r_048; uint64_t r_050; uint64_t r_058;
    uint64_t r_060; uint64_t r_068; uint64_t r_070; uint64_t r_078;
    uint64_t r_080; uint64_t r_088; uint64_t r_090; uint64_t r_098;
    uint64_t r_0a0; uint64_t r_0a8; uint64_t r_0b0; uint64_t r_0b8;
    uint32_t r_0c0;
    uint32_t r_0c4;
    uint8_t r_0c8;
    bool consumed;
};

bool VATS_IsValidForCritical(PendingEntry* entry);

// Tries to consume the next pending entry, updating the owner's consumed flag.
bool VATS_ApplyCritical(QueueOwner* owner)
{
    bool wasConsumed = owner->isConsumed();
    if (!owner->consumed) {
        PendingEntry** begin = owner->begin();
        PendingEntry** end = owner->end();
        for (PendingEntry** it = begin; it != end; ++it) {
            PendingEntry* entry = *it;
            const bool taken = VATS_IsValidForCritical(entry);
            owner->consumed = taken;
            if (taken)
                break;
            const unsigned char reasons = (*it)->flags;
            if ((reasons & 2) != 0)
                break;
            if ((reasons & 4) != 0)
                break;
        }
    }
    return !wasConsumed && owner->consumed != 0;
}
}   // namespace f4m_140fe4080

// @f4 0x140fe4d80
// VATS::CreateVATSLight   vats.cpp:2829
namespace f4m_140fe4d90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x78];
    Object3* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58(void*, unsigned char);
};


extern Object4* BSShaderManager_St;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiPointLight_ctor(void*);
Object2* ShadowSceneNode_AddLight(void*, void*, unsigned char);

void VATS_CreateVATSLight(Object* apArg1)
{
    if (apArg1->m78 == 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result2 = MemoryManager_Allocate(DAT_1438cc980, 0x190, 0x10, 1);
        void* value5;
        if (result2 != 0)
        {
            void* result3 = NiPointLight_ctor(result2);
            value5 = result3;
        }
        else
        {
            value5 = 0;
        }
        Object2* result4 = (Object2*)(ShadowSceneNode_AddLight(BSShaderManager_St, value5, 1));
        if ((void*)apArg1->m78 != (void*)result4)
        {
            Object3* value8 = apArg1->m78;
            if (result4 != 0)
            {
                void* value7 = apArg1->m78;
                _InterlockedIncrement((long*)&result4->m8);
                value8 = (Object3*)value7;
            }
            apArg1->m78 = (Object3*)result4;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value8->m8);
                if (count0 == 0)
                {
                    value8->vf1();
                }
            }
        }
        BSShaderManager_St->vf58(value5, 1);
    }
}
}   // namespace f4m_140fe4d90

// @f4 0x140fe4e50
// VATS::DestroyVATSLight   vats.cpp:2840
namespace f4m_140fe4e60 {
uint64_t ShadowSceneNode_RemoveLight(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140fe4e60_3a)(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140fe4e60_5f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSShaderManager_St;

void VATS_DestroyVATSLight(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
    if (!(value61 == 0)) {
        const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value61 + 0xb8);
        const uint64_t value251 = BSShaderManager_St;
        ShadowSceneNode_RemoveLight(value251, value181);
        const uint64_t value371 = BSShaderManager_St;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value371);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0xb8);
        (*reinterpret_cast<const MemberCallback140fe4e60_3a*>(value481 + 0x1e8))(value371, value511);
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x78);
        if (!(value641 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0;
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value641);
                reinterpret_cast<DispatchInterface140fe4e60_5f*>(value641)->Invoke();
            }
        }
    }
}
}   // namespace f4m_140fe4e60

// @f4 0x140fe5280
// VATS::ProcessEvent   vats.cpp:3924
namespace f4m_140fe5290 {
class Actor;
class TESImageSpaceModifier;
class NiAVObject;
class Projectile {
public:
  char body[0x260];
  unsigned __int64 flags;
  bool HasFlag(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct ProjectileList {
  void *allocator;
  Projectile **data;
  unsigned __int64 capacity;
  unsigned size;
};
class Weapon {
public:
  char weaponData[0x2a8];
  unsigned flags;
  bool Test(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct InstanceData {
  char parameters[0x110];
  unsigned flags;
  bool Test(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct WeaponInstance {
  Weapon *object;
  InstanceData *instance;
  bool Automatic() const {
    return instance ? instance->Test(15) : object->Test(15);
  }
};
class WeaponFiredEvent {
public:
  WeaponInstance *weapon;
  Actor *shooter;
  ProjectileList *projectiles;
};
class VATSCommand {
public:
  unsigned refCount;
  int action;
  char commandData[0x10c];
  float fakeShotFraction;
  char shotState[8];
  unsigned char shotsRemaining, flags, playbackFlags;
};
class ImageSpaceModifierInstanceForm {
public:
  char modifierData[0x24];
  unsigned flags;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
class VATS {
public:
  virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent &,
                                            BSTEventSource<WeaponFiredEvent> *);
  char cameraState[0x50];
  Projectile *spFirstProjectile, *spLastProjectile;
  float fFakeShotCounter;
  char actionState[0x2c];
  Actor *spVATSAttacker;
  char timerState[0x2b];
  bool bFirstAttackFired;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern TESImageSpaceModifier *DAT_1459dc408;
extern bool VATS_GetCurrentAction(VATS const *self, void *aspCommand);
extern bool ActionPoints_IsAttackAction(int aeAction);
extern void SpendCriticalCharge();
extern class ImageSpaceModifierInstanceForm *
ImageSpaceModifierInstanceForm_Trigger(class TESImageSpaceModifier *apMod, float afStrength,
              class NiAVObject *apTarget);
extern void VATS_SetFirstProjectile(VATS *self, void *aspProjectile);
extern void VATS_SetLastProjectile(VATS *self, void *aspProjectile);
extern void IncreaseCriticalCharge();
extern void VATSUtils_StopCommandAction(class VATSCommand const &arCommand,
                          class Actor &arActor);
extern void BSTSmartPointerIntrusiveRefCount_Release(class VATSCommand *apPtr);
// src: PC_PDB_2019 0x140fe5290
BSEventNotifyControl VATS::ProcessEvent(const WeaponFiredEvent &arEvent,
                                        BSTEventSource<WeaponFiredEvent> *) {
  if (spVATSAttacker && arEvent.shooter == spVATSAttacker &&
      arEvent.projectiles->size) {
    VATSCommand *spvatsCommand = 0;
    bool current = VATS_GetCurrentAction(this, &spvatsCommand);
    VATSCommand *command = spvatsCommand;
    if (current && command->shotsRemaining && ActionPoints_IsAttackAction(command->action)) {
      ProjectileList &shots = *arEvent.projectiles;
      if (command->fakeShotFraction > 0 &&
          (fFakeShotCounter += command->fakeShotFraction) >= 1) {
        fFakeShotCounter -= 1;
        for (unsigned i = 0; i < shots.size; ++i)
          shots.data[i]->flags |= 0x120000;
      }
      if (command->flags & 1)
        shots.data[0]->flags |= 0x1000;
      if (command->flags & 32) {
        for (unsigned i = 0; i < shots.size; ++i)
          shots.data[i]->flags |= 0x1000000;
        command->flags &= ~32;
        shots.data[0]->flags |= 0x1000;
        if (arEvent.shooter == TESObjectREFR_pPlayerRefr) {
          if (command->flags & 64)
            SpendCriticalCharge();
          ImageSpaceModifierInstanceForm *im =
              ImageSpaceModifierInstanceForm_Trigger(DAT_1459dc408, 1.0f, 0);
          if (im)
            im->flags |= 8;
        }
      }
      if (!arEvent.weapon->Automatic() ||
          (!spFirstProjectile && !spLastProjectile))
        VATS_SetFirstProjectile(this, &shots.data[0]);
      VATS_SetLastProjectile(this, &shots.data[0]);
      if (spVATSAttacker == TESObjectREFR_pPlayerRefr && !(command->playbackFlags & 1) &&
          !(command->playbackFlags & 2) && (command->flags & 128) &&
          (command->flags & 16))
        IncreaseCriticalCharge();
      if (!shots.data[0]->HasFlag(17)) {
        if (command->shotsRemaining)
          --command->shotsRemaining;
        command->playbackFlags |= 1;
        bFirstAttackFired = true;
      }
      if (!command->shotsRemaining)
        VATSUtils_StopCommandAction(*command, *spVATSAttacker);
    }
    BSTSmartPointerIntrusiveRefCount_Release(command);
  }
  return Continue;
}
}   // namespace f4m_140fe5290

// @f4 0x140fe5500
// VATS::ProcessEvent   vats.cpp:3998
namespace f4m_140fe5510 {
struct SceneNode;
struct Reference;

struct ReferenceDispatch
{
    void* precedingMethods[140];
    SceneNode* (*Get3D)(Reference* reference);
};

struct Reference
{
    const ReferenceDispatch* dispatch;

    SceneNode* Get3D()
    {
        return dispatch->Get3D(this);
    }
};

struct SceneSettings
{
    uint8_t settingsPrefix[0x64];
    uint32_t primaryMode;
    uint32_t secondaryMode;
};

struct SceneController
{
    void* dispatch;
    void* owner;
    void* scene;
    SceneSettings* settings;
};

struct SceneObserver
{
    uint8_t observerState[0x40];
    SceneController* controller;
    void* eventSource;
    Reference* primary;
    Reference* fallback;
};

SceneNode* BGSCameraShot_GetLocationNode(SceneSettings* settings);
SceneNode* BGSCameraShot_GetTargetNode(SceneSettings* settings);
void BGSCameraShot_SetCameraLocation(SceneSettings* settings, SceneNode* node);
void BGSCameraShot_SetCameraTarget(SceneSettings* settings, SceneNode* node);
void VATSCameraContext_StartCameraImagespaceMod(SceneController* controller);

uint32_t VATS_ProcessEvent(SceneObserver* observer, Reference* const& loadedReference)
{
    Reference* const* selected = &observer->primary;
    if (!observer->primary)
    {
        selected = &observer->fallback;
    }

    SceneSettings* settings = observer->controller->settings;
    Reference* reference = *selected;
    if (settings && reference && reference == loadedReference)
    {
        if (settings->primaryMode == 1 && !BGSCameraShot_GetLocationNode(settings))
        {
            SceneNode* node = reference->Get3D();
            BGSCameraShot_SetCameraLocation(observer->controller->settings, node);
        }
        SceneSettings* secondarySettings = observer->controller->settings;
        if (secondarySettings->secondaryMode == 1 && !BGSCameraShot_GetTargetNode(secondarySettings))
        {
            SceneNode* node = reference->Get3D();
            BGSCameraShot_SetCameraTarget(observer->controller->settings, node);
            VATSCameraContext_StartCameraImagespaceMod(observer->controller);
        }
    }
    return 0;
}
}   // namespace f4m_140fe5510

// @f4 0x140fe5c30
// VATS::SaveGame   vats.cpp:3066
namespace f4m_140fe5c40 {
// addr: 0x140fe5c40
// src: reasoned name, PC_PDB_2019 0x140fe5c40

struct SaveBufferLayout_140fe5c40
{
    void* m_pUnk00;
    unsigned char* m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout_140fe5c40
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const float*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct VATS_140fe5c40
{
    char pad[0x84];
    float fMult0;
    float fMult1;
    void VATS_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

void VATS_140fe5c40::VATS_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    float fmult = fMult0;
    apSaveGameBuffer->SaveData(&fmult, 4, 1, 0);
    fmult = fMult1;
    apSaveGameBuffer->SaveData(&fmult, 4, 1, 0);
}
}   // namespace f4m_140fe5c40

// @f4 0x140fe5cd0
// VATS::LoadGame   vats.cpp:3076
namespace f4m_140fe5ce0 {
struct LoadStream;
struct Component;

void BGSLoadGameBuffer_LoadDataEndian(LoadStream* stream, void* destination, uint32_t size, uint32_t elementSize);
void VATS_SetMagicTimeSlowdown(Component* component, float value, float scale);

void VATS_LoadGame(Component* component, LoadStream* stream)
{
    float scale = 1.0f;
    float value;
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, sizeof(value), sizeof(value));
    BGSLoadGameBuffer_LoadDataEndian(stream, &scale, sizeof(scale), sizeof(scale));
    VATS_SetMagicTimeSlowdown(component, value, scale);
}
}   // namespace f4m_140fe5ce0

// @f4 0x140fe6210
// VATS::EvaluateCommand   vats.cpp:2756
namespace f4m_140fe6220 {
uint64_t ActionPoints_IsAttackAction(uint32_t);
uint64_t HitData_ClearData(uint64_t);
uint64_t ActionPoints_IsMeleeAttackAction(uint32_t);
uint64_t HitData_InitializeHitData(uint64_t, uint64_t);
uint64_t Actor_GetAttackDataMap(uint64_t);
uint64_t BGSAttackDataMap_GetBestAttackData(uint64_t, uint64_t);
uint64_t HitData_SetAttackData(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140fe6220_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t pPlayer;

void VATS_EvaluateCommand(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value101 == 0)) {
        const uint32_t value281 = *reinterpret_cast<const uint32_t*>(value101 + 0x4);
        const uint64_t callResult311 = ActionPoints_IsAttackAction(value281);
        if (!(static_cast<uint8_t>(callResult311) == 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg2);
            HitData_ClearData((value441 + 0x20));
            const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint32_t value591 = *reinterpret_cast<const uint32_t*>(value561 + 0x4);
            const uint64_t callResult621 = ActionPoints_IsMeleeAttackAction(value591);
            if (!(static_cast<uint8_t>(callResult621) == 0)) {
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint8_t value741 = *reinterpret_cast<const uint8_t*>(value711 + 0x122);
                if (!((value741 & 2) == 0)) {
                    const uint64_t value831 = pPlayer;
                    outputValue1 = 0;
                    const uint64_t callResult991 = Actor_GetAttackDataMap(value831);
                    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(callResult991);
                    BGSAttackDataMap_GetBestAttackData(value1091, reinterpret_cast<uintptr_t>(&outputValue1));
                    const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(arg2);
                    HitData_SetAttackData((value1171 + 0x20), reinterpret_cast<uintptr_t>(&outputValue1));
                    const uint64_t value1341 = outputValue1;
                    if (!(value1341 == 0)) {
                        const uint32_t atomicValue1441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1341)->value));
                        if (!(atomicValue1441 != 0)) {
                            const uint64_t value1501 = *reinterpret_cast<const uint64_t*>(value1341);
                            reinterpret_cast<DispatchInterface140fe6220_99*>(value1341)->Invoke();
                        }
                    }
                }
            }
            const uint64_t value1561 = *reinterpret_cast<const uint64_t*>(arg2);
            HitData_InitializeHitData((value1561 + 0x20), arg2);
            const uint64_t value1711 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint8_t value1741 = *reinterpret_cast<const uint8_t*>(value1711 + 0x121);
            if (!((value1741 & 1) == 0)) {
                *reinterpret_cast<uint32_t*>(value1711 + 0xe4) = (*reinterpret_cast<const uint32_t*>(value1711 + 0xe4) | 0x20);
            }
            *reinterpret_cast<uint32_t*>(arg1 + 0x68) = 0;
            *reinterpret_cast<uint8_t*>(arg1 + 0xc8) = 0;
        }
    }
}
}   // namespace f4m_140fe6220

// @f4 0x140fe6490
// VATS::CanPlayerStartVATS   vats.cpp:3518
namespace f4m_140fe64a0 {
uint64_t Actor_IsOnMount(uint64_t);
uint64_t Actor_GetCharController(uint64_t);

extern uint8_t DAT_1437b30c0;
extern uint64_t pPlayer;

bool VATS_CanPlayerStartVATS(uint64_t arg1)
{
    bool result;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if (!(value61 != 0)) {
        const uint8_t value151 = DAT_1437b30c0;
        if (!(value151 != 0)) {
            const uint64_t value241 = pPlayer;
            const uint64_t callResult311 = Actor_IsOnMount(value241);
            if (!(static_cast<uint8_t>(callResult311) != 0)) {
                const uint64_t value401 = pPlayer;
                const uint64_t callResult471 = Actor_GetCharController(value401);
                if (!(callResult471 == 0)) {
                    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(callResult471 + 0x300);
                    if (!((static_cast<uint8_t>((value571 >> 8)) & 1) == 0)) {
                        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa8);
                        result = value701 == 0;
                    } else {
                        result = static_cast<bool>(0);
                    }
                } else {
                    result = static_cast<bool>(0);
                }
            } else {
                result = static_cast<bool>(0);
            }
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}
}   // namespace f4m_140fe64a0

// @f4 0x140fe6680
// VATS::KillPredictionProjectile   vats.cpp:3913
namespace f4m_140fe6690 {
struct ReferenceCount
{
    virtual void Destroy(uint32_t deleteFlags);
    virtual void DeleteThis();
    long count;
};

struct ObjectReference
{
    uint8_t formData[0x20];
    ReferenceCount references;
};
struct ReferenceOwner
{
    uint8_t ownerData[0xa8];
    ObjectReference* reference;
};

void Projectile_Kill(ObjectReference* reference);
uint32_t* TESObjectREFR_GetHandle(ObjectReference* reference, uint32_t* handle);
void DeferredDeleter_Add(const uint32_t* handle);

void VATS_KillPredictionProjectile(ReferenceOwner* owner)
{
    if (owner->reference)
    {
        Projectile_Kill(owner->reference);
        {
            uint32_t handle;
            DeferredDeleter_Add(TESObjectREFR_GetHandle(owner->reference, &handle));
        }

        if (owner->reference)
        {
            ReferenceCount* references = &owner->reference->references;
            owner->reference = 0;
            if (!(_InterlockedDecrement(&references->count) & 0x3ff))
                return references->DeleteThis();
        }
    }
}
}   // namespace f4m_140fe6690

// @f4 0x140fe6700
// VATS::CalculateProbableKillShot   vats.cpp:2978
namespace f4m_140fe6710 {
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle& rhs) const { return handle.iHandle == rhs.handle.iHandle; }
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
public:
    bool GetEssential(bool abCheckProtected) const;
    float DifficultyLevelAdjustHealthModifier(float afHealthDamage);
    bool WouldKill(float afDamage);
};

class VATSCommand {
public:
    void* vtable;
    BSPointerHandle<TESObjectREFR> hTarget;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class HitData {
public:
    static float PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand>& aspCommand);
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apPtr) : pPtr(apPtr) {}
    T& operator*() const { return *pPtr; }
    BSTArrayIterator& operator++()
    {
        ++pPtr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& rhs) const { return pPtr != rhs.pPtr; }
    T* pPtr;
};

struct VATSCommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTSmartPointer<VATSCommand> T;
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = (T*)data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = (T*)data + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

class VATS {
public:
    bool CalculateProbableKillShot(Actor* apTarget);

    void* weaponFiredSink;
    void* projectileSink;
    void* hitSink;
    void* deathSink;
    void* singleton;
    VATSCommandArray CommandsA;
};

struct KillShotCalculator {
    Actor* pTarget;
    BSPointerHandle<TESObjectREFR> hTarget;
    float fDamage;
};

// src: PC_PDB_2019 0x140fe6710
bool VATS::CalculateProbableKillShot(Actor* apTarget)
{
    bool bResult = false;
    if (apTarget && !apTarget->GetEssential(false)) {
        uint32_t uiLifeState = (*(const uint32_t*)((const char*)apTarget + 0x130) >> 17) & 0xf;
        if (uiLifeState == 0 || uiLifeState == 3 || uiLifeState == 8) {
            KillShotCalculator calculator = { apTarget, apTarget->GetHandle(), 0.0f };
            for (BSTSmartPointer<VATSCommand>& spCommand : CommandsA) {
                VATSCommand* pCommand = spCommand.pObject;
                if (pCommand && pCommand->hTarget == calculator.hTarget) {
                    calculator.fDamage += calculator.pTarget->DifficultyLevelAdjustHealthModifier(
                        HitData::PredictVATSCommandHealthDamage(spCommand));
                }
            }
            if (apTarget->WouldKill(calculator.fDamage)) {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140fe6710

// @f4 0x140fe6a90
// VATS::ClearCurrentCamera   vats.cpp:2908
namespace f4m_140fe6aa0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// Reference count in the low ten bits, handle state above them.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Projectile : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class VATSCameraContext
{
public:
    void ClearContext();
};

class VATS
{
public:
    void ClearCurrentCamera();

    void* pEventSinks[4];
    void* pSingletonBuffer;
    BSTArray<void*> CommandsA;
    int eMode;
    VATSCameraContext* rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    void* pMeleeAttack;
    void* spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    void* spVATSTarget;
    void* spVATSAttacker;
    void* spStranger;
    void* spPredictionProjectile;
    void* spReloadCommand;
    void* spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
};

// src: PC_PDB_2019 0x140fe6aa0
void VATS::ClearCurrentCamera()
{
    rCameraContext->ClearContext();
    spFirstProjectile = 0;
    spLastProjectile = 0;
    fVATSCommandTimer = 0.0f;
}
}   // namespace f4m_140fe6aa0

// @f4 0x140fe6f60
// VATS::ExecuteCommandAction   vats.cpp:2461
namespace f4m_140fe6f70 {
typedef unsigned char (*Callback)(__int64);
typedef void (*Callback2)(__int64, int, __int64, float);
unsigned char Actor_IsSneaking(__int64);
unsigned char ActionPoints_IsAttackAction(int);
unsigned char ActionPoints_IsMeleeAttackAction(int);
int Actor_RequestDetectionLevel(__int64, __int64, int);
__int64 Actor_GetActionCostActorValue(__int64);
__int64 QVATSCommandSource_f();
void BSTEventSource_Notify(__int64, __int64);

void VATS_ExecuteCommandAction(__int64 obj, __int64 obj2, __int64 obj3, __int64 obj4)
{
    unsigned char flag;
    __int64 ptr;
    __int64 value;
    if (*(__int64*)((char*)obj4 + 0x18) != 0) {
        *(int*)((char*)obj4 + 0x58) = 2;
        *(unsigned char*)((char*)obj3 + 0x121) &= (unsigned char)247;
        flag = ((Callback)*(__int64*)((char*)*(__int64*)obj4 + 0x28))(obj4);
        *(unsigned char*)((char*)obj3 + 0x121) &= (unsigned char)239;
        *(unsigned char*)((char*)obj3 + 0x121) |= (unsigned char)((unsigned char)(flag & 1) << 4);
        if ((*(unsigned char*)((char*)obj3 + 0x121) & 16) != 0) {
            if (*(unsigned char*)((char*)obj + 0xca) == 0) {
                if (ActionPoints_IsAttackAction((unsigned int)*(int*)((char*)obj3 + 4)) != 0) {
                    *(unsigned char*)((char*)obj + 0xca) = 1;
                    if (*(__int64*)((char*)obj + 0x90) != 0) {
                        if (ActionPoints_IsMeleeAttackAction((unsigned int)*(int*)((char*)obj3 + 4)) != 0) {
                            if (Actor_IsSneaking(obj2) != 0) {
                                ptr = *(__int64*)((char*)obj + 0x90);
                                value = *(unsigned char*)((char*)ptr + 0x1a) == 65 ? ptr : 0;
                                if (value != 0) {
                                    if ((int)(unsigned int)Actor_RequestDetectionLevel(value, obj2, 3) <= 0) {
                                        *(unsigned char*)((char*)obj3 + 0x122) |= (unsigned char)32;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj2 + 0x58) + 0x30))(obj2 + 88, 2, Actor_GetActionCostActorValue(obj2), -*(float*)((char*)obj3 + 0x108));
            BSTEventSource_Notify(QVATSCommandSource_f(), obj3);
        }
    }
}
}   // namespace f4m_140fe6f70

// @f4 0x140fe7090
// VATSEvents::RegisterForModeChange   vats.cpp:401
namespace f4m_140fe70a0 {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local mode change marker // src: PDB 1.10.155

extern void* QModeChangeSource_f(void);
extern void BSTEventSource_RegisterSink(void* source, void* arSink);

// VATSEvents::RegisterForModeChange  // src: PDB 1.10.155
void VATSEvents_RegisterForModeChange(void* arSink)
{
    // Save old TLS marker value
    int saved = etMemContextS;
    // Set new marker value
    etMemContextS = 0x66;
    
    void* source = QModeChangeSource_f();
    BSTEventSource_RegisterSink(source, arSink);
    
    // Restore old marker value
    etMemContextS = saved;
}
}   // namespace f4m_140fe70a0

// @f4 0x140fe7220
// <lambda_de806727fd9458344ff706d178b94dd7>::operator()   aiprocess.h:1380
namespace f4m_140fe7230 {
void BSTArray_Add(void* target);

int32_t lambda_de806727_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_140fe7230

// @f4 0x140fe7250
// <lambda_39b216440bacac2a943ddcef4c47c31a>::operator()   aiprocess.h:1395
namespace f4m_140fe7260 {
struct VisitedItem140fe7260;

struct ItemVisitor140fe7260 {
    VisitedItem140fe7260* item;
};

void BSTArray_Add_2(VisitedItem140fe7260* item);

// src: reasoned name (visitor callback: processes the held item and continues)
int lambda_39b21644_op_call(ItemVisitor140fe7260* visitor)
{
    BSTArray_Add_2(visitor->item);
    return 1;
}
}   // namespace f4m_140fe7260

// @f4 0x140fe72a0
// `anonymous namespace'::QModeChangeSource   vats.cpp:207
namespace f4m_140fe72b0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad7188;
extern EventSource src_f;
void QModeChangeSource_2_destroy_src();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* QModeChangeSource_f()
{
	if (!(DAT_145ad7188 & 1))
	{
		DAT_145ad7188 |= 1;
		src_f.kLock.owningThread = 0;
		src_f.kLock.lockCount = 0;
		(void)src_f.kLock;
		InitArray(&src_f.kSinks);
		InitArray(&src_f.kPendingRegister);
		InitArray(&src_f.kPendingUnregister);
		src_f.ucNotifying = 0;
		atexit_f(QModeChangeSource_2_destroy_src);
	}
	return &src_f;
}
}   // namespace f4m_140fe72b0

// @f4 0x140fe7340
// `anonymous namespace'::QVATSCommandSource   vats.cpp:213
namespace f4m_140fe7350 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad71e8;
extern EventSource src_2;
void QVATSCommandSource_2_destroy_src();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* QVATSCommandSource_f()
{
	if (!(DAT_145ad71e8 & 1))
	{
		DAT_145ad71e8 |= 1;
		src_2.kLock.owningThread = 0;
		src_2.kLock.lockCount = 0;
		(void)src_2.kLock;
		InitArray(&src_2.kSinks);
		InitArray(&src_2.kPendingRegister);
		InitArray(&src_2.kPendingUnregister);
		src_2.ucNotifying = 0;
		atexit_f(QVATSCommandSource_2_destroy_src);
	}
	return &src_2;
}
}   // namespace f4m_140fe7350

// @f4 0x140fe73e0
// `anonymous namespace'::NotifyModeChange   vats.cpp:219
namespace f4m_140fe73f0 {
// src: reasoned layout from this function: the pair passed on
struct IntPairArgument {
    int32_t first;    // 00
    int32_t second;   // 04
};

class PairHandler;
PairHandler* QModeChangeSource_f();                                          // the handler
void BSTEventSource_Notify_2(PairHandler* handler, IntPairArgument* argument);   // takes the pair

// src: the function's name is not known. Passes the two arguments, as a pair, to the handler from QModeChangeSource_f.
void NotifyModeChange_f(int32_t first, int32_t second)
{
    IntPairArgument argument = { first, second };
    BSTEventSource_Notify_2(QModeChangeSource_f(), &argument);
}
}   // namespace f4m_140fe73f0

// @f4 0x140fe7410
// `anonymous namespace'::NotifyVATSCommand   vats.cpp:225
namespace f4m_140fe7420 {
struct Object;
struct Owner;
Owner* QVATSCommandSource_f(Object* object);
void BSTEventSource_Notify(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void NotifyVATSCommand_f(Object* object)
{
    BSTEventSource_Notify(QVATSCommandSource_f(object), object);
}
}   // namespace f4m_140fe7420

// @f4 0x140fe7b30
// `anonymous namespace'::GetVATSWeapon   vats.cpp:389
namespace f4m_140fe7b40 {
extern "C" void Actor_GetCurrentWeapon(void* self, void* a, uint32_t b);
extern "C" void* Actor_GetUnarmedWeapon(void* self, void* out);
extern "C" void BGSObjectInstance_op_assign(void* self, void* a);
extern "C" uint32_t BGSEquipIndex_DEFAULT;

struct Cls_140fe7b40 {
    void* unk00;
};

struct RefCounted_140fe7b40 {
    void* vtable;
    volatile long refCount;
};

struct Out_140fe7b40 {
    uint64_t unk00;
    void* ptr;
};

extern "C" void* GetVATSWeapon_f(Cls_140fe7b40* self, void* a)
{
    Actor_GetCurrentWeapon(a, self, BGSEquipIndex_DEFAULT);
    if (self->unk00 == nullptr) {
        Out_140fe7b40 out;
        void* rax = Actor_GetUnarmedWeapon(a, &out);
        BGSObjectInstance_op_assign(self, rax);
        RefCounted_140fe7b40* rc = static_cast<RefCounted_140fe7b40*>(out.ptr);
        if (rc != nullptr) {
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_140fe7b40

// @f4 0x140fe7ba0
// VATSUtils::SetupDeferredPath   vats.cpp:1283
namespace f4m_140fe7bb0 {
class Actor;
class TESObjectREFR;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class BSPathingCell;
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BGSInventoryList;
class ExtraDataList;
class NiAVObject;

// src: PC_PDB_2019 pointer layout for the two references.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

// src: modding community form type and form header.
enum FormType : uint8_t
{
    kActorReference = 0x41
};

class TESForm
{
public:
    virtual ~TESForm();

    const TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI reference interfaces.
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: modding community reference position and reference interfaces.
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner
{
public:
    BSSpinLock inventoryLock;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    TESObjectCELL* parentCell;
    NiPointer<NiAVObject> loadedRoot;
    TESObjectCELL* editorCell;
    NiAVObject* current3D;
    void* loadedData;
    NiPoint3 editorPosition;
    NiPoint3 editorRotation;
    TESBoundObject* baseObject;
    float scale;
    NiPoint3 rotation;
    NiPoint3 position;
};

// src: PC_PDB_2019 pathing request type and intrusive ownership.
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest() throw();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}

    void reset(T* object) throw()
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
        ptr = object;
    }

    explicit BSTSmartPointer(T* object) throw() : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

private:
    T* ptr;
};

// src: RTTI and pathing location and filter members.
struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() throw() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(uint8_t traversalFlags, float maxDeltaZ, float radius) throw();
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    uint8_t traversalFlags;
    float maxDeltaZ;
    float radius;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& filter) throw();

    NiPoint3 location;
    BSPathingCell* cell;
    const BSNavmeshInfo* navMeshInfo;
    uint16_t triangleIndex;
    bool hasValidTriangle;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& location, TESObjectREFR* reference) throw();
};

class Actor : public TESObjectREFR
{
public:
    uint8_t GetTraversalFlags() const throw();
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, BSPathingLocation& goal,
                      float radius, BSPathingAvoidNodeArray* avoidNodes, bool flag) throw();
};

class VATS
{
public:
    static bool IsValidGoalLocation(const TESObjectREFR* target, float& navmeshZ) throw();
};

class BGSDeferredPathHelper
{
public:
    bool BuildDeferredPath(Actor& actor, BSTSmartPointer<BSPathingRequest>& request, float timeout, bool defer) throw();
};

namespace VATSUtils
{
    bool SetupDeferredPath(const NiPointer<Actor>& aspVATSAttacker,
                           const NiPointer<TESObjectREFR>& aspVATSTarget, float afRadius);
}

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern Pathing* DAT_1458cd038;
extern BGSDeferredPathHelper VATSUtils_DeferredPathHelper;
extern bool VATSUtils_bWaitingForPath;
extern const float DAT_142c4b1c4;
extern const float DAT_142c54434;
extern const float DAT_142c48d60;
extern float VATSUtils_fDesiredWarpRadius;
extern float VATSUtils_fPathGenerationTimer;
extern NiPoint3 VATSUtils_DeferredPathLoc;

void MemoryManager_UpdateInitState(MemoryManager* manager, unsigned int* initFence) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
BSPathingRequest* PathingRequest_ctor(void* requestMemory) throw();

// src: PC_PDB_2019 0x140fe7bb0
bool VATSUtils::SetupDeferredPath(const NiPointer<Actor>& aspVATSAttacker,
                                 const NiPointer<TESObjectREFR>& aspVATSTarget, float afRadius)
{
    bool pathDeferred = false;
    float fnavmeshZ;
    if (VATS::IsValidGoalLocation(aspVATSTarget.get(), fnavmeshZ))
    {
        NiPoint3 targetPos;
        targetPos.x = aspVATSTarget->position.x;
        targetPos.y = aspVATSTarget->position.y;
        targetPos.z = fnavmeshZ;
        BSPathingLocation goalLocation = DAT_1458cd038->MakePathingLocation(targetPos, aspVATSTarget.get());

        TESObjectREFR* target = aspVATSTarget.get();
        Actor* targetActor = target->formType == kActorReference ? static_cast<Actor*>(target) : 0;
        if (targetActor)
        {
            FindTriangleForLocationTraversableFilter filter(
                targetActor->GetTraversalFlags(), DAT_142c54434, DAT_142c4b1c4);
            goalLocation.ResolveToClosestNavmeshAndTriangle(filter);
        }

        VATSUtils_fDesiredWarpRadius = afRadius;
        const NiPoint3& attackerPosition = aspVATSAttacker->position;
        VATSUtils_DeferredPathLoc.x = attackerPosition.x;
        VATSUtils_DeferredPathLoc.y = attackerPosition.y;
        VATSUtils_DeferredPathLoc.z = attackerPosition.z;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* requestMemory = MemoryManager_Allocate(&DAT_1438cc980, 0x140, 0, false);
        BSTSmartPointer<BSPathingRequest> bsspRequest(requestMemory ? PathingRequest_ctor(requestMemory) : 0);
        aspVATSAttacker->BuildRequest(BSTSmartPointer<BSPathingRequest>(bsspRequest),
                                     goalLocation, VATSUtils_fDesiredWarpRadius, 0, false);

        BSTSmartPointer<BSPathingRequest> deferredRequest(bsspRequest);
        if (VATSUtils_DeferredPathHelper.BuildDeferredPath(*aspVATSAttacker, deferredRequest, DAT_142c48d60, true))
        {
            pathDeferred = true;
            VATSUtils_bWaitingForPath = pathDeferred;
            VATSUtils_fPathGenerationTimer = 0.0f;
        }
    }
    return pathDeferred;
}
}   // namespace f4m_140fe7bb0

// @f4 0x140fe83a0
// VATSUtils::WarpAttacker   vats.cpp:1516
namespace f4m_140fe83b0 {
extern "C" void Actor_SetHeading(void* a, void* b);
extern "C" void Actor_SettleActorAtLocation(void* self);

extern "C" void VATSUtils_WarpAttacker(void** self, void** a, void* b)
{
    void* obj = *self;
    if (obj != nullptr && *a != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void(*Fn)(void*, void*, uint8_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x650 / 8]);
        fn(obj, b, 1);
        Actor_SetHeading(*self, *a);
        Actor_SettleActorAtLocation(*self);
    }
}
}   // namespace f4m_140fe83b0

// @f4 0x140fe8400
// VATSUtils::ApplyPathStraightLine   vats.cpp:1535
namespace f4m_140fe8410 {
struct Arg1;
struct Type1_0;
struct Object;
class Type3_0;
struct Localm18;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xd0];
	float fd0;
	float fd4;
	float fd8;
};

struct Object
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202(void*, unsigned char);
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
};

extern unsigned __int64 DAT_1458cd038;
unsigned char Pathing_FindSafeStraightLinePathPoint(unsigned __int64, Type3_0*, Type1_0*, float, void*);
void Actor_SetHeading(Type3_0*, Type1_0*);
void Actor_SettleActorAtLocation(Type3_0*);

void VATSUtils_ApplyPathStraightLine(Object* apThis, Arg1* apArg1, float afArg2)
{
	Localm18 kLocalm18;
	unsigned char r0 = Pathing_FindSafeStraightLinePathPoint(DAT_1458cd038, apThis->p0, apArg1->p0, afArg2, &kLocalm18);
	if (!(unsigned char)r0)
	{
	Type1_0* v0 = apArg1->p0;
	kLocalm18.f0 = apArg1->p0->fd0;
	float v1 = v0->fd4;
	kLocalm18.f4 = v1;
	float v2 = v0->fd8;
	kLocalm18.f8 = v2;
	}
	Type3_0* v3 = apThis->p0;
	if (v3)
	{
	if (apArg1->p0)
	{
	v3->V202(&kLocalm18, 1);
	Actor_SetHeading(apThis->p0, apArg1->p0);
	Actor_SettleActorAtLocation(apThis->p0);
	}
	}
}
}   // namespace f4m_140fe8410

// @f4 0x140fe8670
// VATSUtils::OnINIChange   vats.cpp:1581
namespace f4m_140fe8680 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140fe8680;
struct Object2_140fe8680;

struct Object_140fe8680
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2_140fe8680
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2_140fe8680* DAT_1458e2a30;
extern int DAT_1437b3168;
void TESObjectREFR_Events_RegisterForHit(void*);
void TESObjectREFR_Events_UnregisterForHit(void*);

void VATSUtils_OnINIChange(Object_140fe8680* apArg1)
{
    if (apArg1->m8 == DAT_1437b3168)
    {
        if ((*(unsigned char*)&apArg1->m8) != 0)
        {
            if (DAT_1458e2a30 != 0)
            {
                TESObjectREFR_Events_RegisterForHit(&DAT_1458e2a30->m10);
                return;
            }
            TESObjectREFR_Events_RegisterForHit(DAT_1458e2a30);
            return;
        }
        if (DAT_1458e2a30 != 0)
        {
            TESObjectREFR_Events_UnregisterForHit(&DAT_1458e2a30->m10);
            return;
        }
        TESObjectREFR_Events_UnregisterForHit(DAT_1458e2a30);
        return;
    }
}
}   // namespace f4m_140fe8680

// @f4 0x140fe86d0
// <lambda_bbf9dfafdc526262390b5e3491a41544>::operator()   vats.cpp:1830
namespace f4m_140fe86e0 {
struct Object_140fe86e0;
struct Object2_140fe86e0;
struct Object3_140fe86e0;
struct Object4_140fe86e0;

struct Object_140fe86e0
{
    Object2_140fe86e0* m0; // +0x0
};

struct Object2_140fe86e0
{
    int m0; // +0x0
    int m4; // +0x4
    uint8_t pad8[0x11a];
    unsigned char m122; // +0x122
};

struct Object3_140fe86e0
{
    Object4_140fe86e0* m0; // +0x0
};

struct Object4_140fe86e0
{
    void* m0; // +0x0
};


void* BSTSmartPointerIntrusiveRefCount_Release(void*, void*);

bool lambda_bbf9dfaf_op_call(Object3_140fe86e0* apArg1, Object_140fe86e0* apArg2)
{
    if (((apArg2->m0->m4 != 0xb && apArg2->m0->m4 != 5) && (apArg2->m0->m122 & 1) == 0) && (void*)apArg2->m0 != (void*)apArg1->m0->m0)
    {
        void* value4 = apArg2->m0;
        Object4_140fe86e0* value5 = apArg1->m0;
        void* value6 = apArg1->m0->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            void* value2 = apArg1->m0;
            void* value3 = apArg1->m0->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m0);
            value4 = value;
            value5 = (Object4_140fe86e0*)value2;
            value6 = value3;
        }
        value5->m0 = value4;
        BSTSmartPointerIntrusiveRefCount_Release(value6, value5);
    }
    return (apArg1->m0->m0 == 0);
}
}   // namespace f4m_140fe86e0

// @f4 0x140fe8980
// VATSUtils::CreatePredictionProjectile   vats.cpp:3164
namespace f4m_140fe8990 {
struct PhysicsWorld;
struct PhysicsSystem;
struct CollisionObject;
class ProjectileLaunchData;
struct PhysicsSystemData;
class Projectile;
template <class T> class NiPointer;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern unsigned char hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern void MemoryManager_UpdateInitState(void* manager, int32_t* state);
extern void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
extern void* TESObjectREFR_op_new(size_t size);
extern Projectile* ArrowProjectile_ctor(void* storage, const ProjectileLaunchData* setup);
extern Projectile* BeamProjectile_ctor(void* storage, const ProjectileLaunchData* setup);
extern Projectile* MissileProjectile_ctor(void* storage, const ProjectileLaunchData* setup);
extern NiPointer<Projectile>* NiPointer_op_assign_2(NiPointer<Projectile>* pointer, Projectile* projectile);
extern PhysicsSystemData* hknpPhysicsSystemData_ctor(void* storage);
extern PhysicsSystem* bhkPhysicsSystem_ctor(void* storage, PhysicsSystemData* data);
extern CollisionObject* bhkNPCollisionObject_ctor(void* storage, uint32_t flags, PhysicsSystem* system);
extern uint32_t Projectile_GetCollisionLayer(Projectile* projectile);
extern void Projectile_SetCollisionController(Projectile* projectile, CollisionObject* collision);
extern void Projectile_SetPosition(Projectile* projectile, void* launchPosition);
extern const void* Projectile_GetProjectileBase(Projectile* projectile);
extern PhysicsWorld* TESObjectCELL_GetbhkWorld(void* worldOwner);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t category) {
        previous = etMemContextS;
        etMemContextS = category;
    }
    void Leave() { etMemContextS = previous; }
};

static inline void* Allocate(size_t size, uint32_t alignment, bool aligned) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, alignment, aligned);
}

struct ReferenceHandle {
    const uintptr_t* dispatch;
    volatile long references;
    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(ReferenceHandle*);
            reinterpret_cast<Destroy>(dispatch[1])(this);
        }
    }
};

struct HavokReference {
    const uintptr_t* dispatch;
    union {
        volatile long sizeAndCount;
        struct {
            uint16_t count;
            uint16_t allocationSize;
        } parts;
    };

    void Retain() {
        if (parts.allocationSize != 0) {
            long previous;
            long replacement;
            do {
                previous = sizeAndCount;
                replacement = (previous & ~0xffff) | ((static_cast<uint32_t>(previous) + 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&sizeAndCount, replacement, previous) != previous);
        }
    }

    void Release() {
        if (parts.allocationSize != 0) {
            long previous;
            long replacement;
            do {
                previous = sizeAndCount;
                replacement = (previous & ~0xffff) | ((static_cast<uint32_t>(previous) - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&sizeAndCount, replacement, previous) != previous);
            if (static_cast<uint16_t>(replacement) == 0) {
                typedef void (*Destroy)(HavokReference*);
                reinterpret_cast<Destroy>(dispatch[3])(this);
            }
        }
    }
};

class Projectile {
public:
    const uintptr_t* dispatch;

    template<class T>
    T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }

    ReferenceHandle& Handle() { return Field<ReferenceHandle>(0x20); }
    void* LaunchPosition() { return &Field<float>(0xd0); }
    float& LaunchLimit() { return Field<float>(0x220); }
    uint32_t& SimulationState() { return Field<uint32_t>(0x228); }
    uint64_t& RuntimeFlags() { return Field<uint64_t>(0x260); }

    void AttachToWorld(void* worldOwner) {
        typedef void (*Attach)(Projectile*, void*);
        reinterpret_cast<Attach>(dispatch[0x5f8 / sizeof(uintptr_t)])(this, worldOwner);
    }

    uint32_t CollisionLayer() {
        typedef uint32_t (*Layer)(Projectile*);
        return reinterpret_cast<Layer>(dispatch[0x700 / sizeof(uintptr_t)])(this);
    }

    HavokReference* CollisionShape() {
        typedef HavokReference* (*Shape)(Projectile*);
        return reinterpret_cast<Shape>(dispatch[0x708 / sizeof(uintptr_t)])(this);
    }
};

template <class T>
class NiPointer {
public:
    T* object;

    void Clear() {
        T* previous = object;
        if (previous) {
            object = 0;
            previous->Handle().Release();
        }
    }
    void Reset(T* replacement) {
        if (object != replacement) {
            T* previous = object;
            if (replacement)
                _InterlockedIncrement(&replacement->Handle().references);
            object = replacement;
            if (previous)
                previous->Handle().Release();
        }
    }
};

struct HavokArrayStorage {
    void* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

extern void hkArrayUtil_reserveMore(void* allocator, HavokArrayStorage* array, uint32_t elementSize);
extern void hknpBodyCinfo_ctor(void* body);
extern void hknpMaterial_ctor(void* material);

template<class T>
struct HavokArray {
    HavokArrayStorage storage;

    T* EndSlot() {
        if (storage.count == static_cast<int32_t>(storage.capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &storage, sizeof(T));
        return static_cast<T*>(storage.entries) + storage.count;
    }

    T& operator[](int32_t index) { return static_cast<T*>(storage.entries)[index]; }
};

struct __declspec(align(16)) PhysicsMaterial {
    unsigned char properties[0x50];
};

struct MotionId {
    uint32_t value;
    explicit MotionId(uint32_t v) { value = v; }
    MotionId& operator=(const MotionId& other) { value = other.value; return *this; }
    static const MotionId Invalid() { return MotionId(0x7fffffff); }
};

struct __declspec(align(16)) PhysicsBodyInfo {
    HavokReference* shape;
    uint32_t bodyId;
    MotionId motionId;
    uint8_t qualityId;
    uint8_t flags;
    uint16_t materialId;
    uint32_t collisionFilter;
    unsigned char settings[0x48];
};

struct PhysicsSystemData : HavokReference {
    HavokArray<PhysicsMaterial> materials;
    HavokArrayStorage motionProperties;
    HavokArrayStorage motions;
    HavokArray<PhysicsBodyInfo> bodies;
    HavokArrayStorage constraints;
    HavokArray<HavokReference*> referencedObjects;
};

struct HavokHeap {
    const uintptr_t* dispatch;

    void* Allocate(uint32_t size) {
        typedef void* (*AllocateBlock)(HavokHeap*, uint32_t);
        return reinterpret_cast<AllocateBlock>(dispatch[1])(this, size);
    }
};

struct HavokMemoryRouter {
    HavokHeap& Heap() {
        return **reinterpret_cast<HavokHeap**>(reinterpret_cast<char*>(this) + 0x58);
    }
};

struct WorldState {
    void* CurrentWorldOwner() {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0xb8);
    }
};

extern WorldState* pPlayer;

struct CollisionObject {
    const uintptr_t* dispatch;

    void Attach(void* worldOwner) {
        typedef void (*AttachToWorld)(CollisionObject*, PhysicsWorld*);
        if (worldOwner && TESObjectCELL_GetbhkWorld(worldOwner)) {
            const uintptr_t* methods = dispatch;
            PhysicsWorld* world = TESObjectCELL_GetbhkWorld(worldOwner);
            reinterpret_cast<AttachToWorld>(methods[0x170 / sizeof(uintptr_t)])(this, world);
        }
    }
};

class BGSProjectile {
public:
    enum BGSProjectileFlags {
        kMissile = 0x10000,
        kBeam = 0x40000,
        kArrow = 0x400000
    };
};

namespace VATSUtils {
void CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeMotionType, ProjectileLaunchData& arLaunchData,
                                NiPointer<Projectile>& aspProjectile);
}

// src: PC_PDB_2019 0x140fe8990
void VATSUtils::CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeMotionType,
                                           ProjectileLaunchData& arLaunchData, NiPointer<Projectile>& aspProjectile) {

    AllocationContext projectileContext;
    projectileContext.Enter(0x6a);
    aspProjectile.Reset(0);

    void* worldOwner = pPlayer->CurrentWorldOwner();
    if (worldOwner) {
        switch (aeMotionType) {
        case BGSProjectile::kMissile: {
            void* storage = Allocate(0x2c0, 16, true);
            aspProjectile.Reset(storage ? MissileProjectile_ctor(storage, &arLaunchData) : 0);
            break;
        }
        case BGSProjectile::kBeam: {
            void* storage = Allocate(0x380, 16, true);
            Projectile* projectile = storage ? BeamProjectile_ctor(storage, &arLaunchData) : 0;
            NiPointer_op_assign_2(&aspProjectile, projectile);
            aspProjectile.object->RuntimeFlags() |= 1;
            break;
        }
        case BGSProjectile::kArrow: {
            void* storage = TESObjectREFR_op_new(0x2d0);
            NiPointer_op_assign_2(&aspProjectile, storage ? ArrowProjectile_ctor(storage, &arLaunchData) : 0);
            break;
        }
        }
    }

    if (aspProjectile.object) {
        aspProjectile.object->AttachToWorld(worldOwner);
        aspProjectile.object->SimulationState() = 0;
        aspProjectile.object->RuntimeFlags() |= 0x20000;
        aspProjectile.object->RuntimeFlags() |= 0x100000;
        aspProjectile.object->RuntimeFlags() |= 0x200000;
        HavokReference* shape = aspProjectile.object->CollisionShape();

        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* dataStorage = router->Heap().Allocate(0x78);
        PhysicsSystemData* data = dataStorage ? hknpPhysicsSystemData_ctor(dataStorage) : 0;
        PhysicsBodyInfo* bodySlot = data->bodies.EndSlot();
        if (bodySlot)
            hknpBodyCinfo_ctor(bodySlot);
        PhysicsBodyInfo& body = data->bodies[data->bodies.storage.count++];
        Projectile* projectile = aspProjectile.object;
        const uint32_t layer = projectile->CollisionLayer();
        body.collisionFilter = (layer << 16) | Projectile_GetCollisionLayer(projectile);
        body.motionId = MotionId::Invalid();
        body.shape = shape;
        body.materialId = static_cast<uint16_t>(data->materials.storage.count);

        PhysicsMaterial* materialSlot = data->materials.EndSlot();
        if (materialSlot)
            hknpMaterial_ctor(materialSlot);
        ++data->materials.storage.count;

        if (shape)
            shape->Retain();
        HavokReference** shapeSlot = data->referencedObjects.EndSlot();
        if (shapeSlot) {
            if (shape)
                shape->Retain();
            *shapeSlot = shape;
        }
        ++data->referencedObjects.storage.count;
        if (shape)
            shape->Release();

        void* systemStorage = Allocate(0x28, 0, false);
        PhysicsSystem* system = systemStorage ? bhkPhysicsSystem_ctor(systemStorage, data) : 0;
        data->Release();

        AllocationContext collisionContext;
        collisionContext.Enter(0x41);
        void* collisionStorage = Allocate(0x30, 0, false);
        CollisionObject* collision = collisionStorage ? bhkNPCollisionObject_ctor(collisionStorage, 0, system) : 0;
        Projectile_SetCollisionController(aspProjectile.object, collision);
        collision->Attach(worldOwner);
        collisionContext.Leave();

        Projectile_SetPosition(aspProjectile.object, aspProjectile.object->LaunchPosition());
        const void* projectileBase = Projectile_GetProjectileBase(aspProjectile.object);
        const float limit = *reinterpret_cast<const float*>(static_cast<const char*>(projectileBase) + 0xcc);
        float clamped = 10000.0f;
        if (!(limit > clamped))
            clamped = limit >= 0.0f ? limit : 0.0f;
        aspProjectile.object->LaunchLimit() = clamped;
    }

    projectileContext.Leave();
}
}   // namespace f4m_140fe8990

// @f4 0x140fe9700
// <lambda_373211b87a7221a6e7c8db3a95634e27>::operator()   vats.cpp:4130
namespace f4m_140fe9710 {
bool VATS_IsValidForCritical(void* object);

struct FlagsOwner122_140fe9710
{
    uint8_t unk000[0x122];
    uint8_t flags122;
};

struct StateHolder_140fe9710
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    uint8_t unkC8;
    uint8_t stateFlag;
};

struct Wrapper_140fe9710
{
    StateHolder_140fe9710* holder;
};

int lambda_373211b8_op_call(Wrapper_140fe9710* wrapper, FlagsOwner122_140fe9710** source)
{
    FlagsOwner122_140fe9710* owner = *source;
    wrapper->holder->stateFlag = VATS_IsValidForCritical(owner);
    if (wrapper->holder->stateFlag == 0)
    {
        uint8_t flags = (*source)->flags122;
        if ((flags & 2) == 0 && (flags & 4) == 0)
            return 1;
    }
    return 0;
}
}   // namespace f4m_140fe9710

// @f4 0x140fe9780
// <lambda_47f40be44e3e8e355d50cfae194e30b0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fe9790 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_47f40be4_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fe9790

// @f4 0x140fe9800
// <lambda_7cb89c0d6d85bfad5b8a8d2d2eb9ee71>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fe9810 {
// The shared reference store, reached opaquely: this unit only uses the entry
// table that starts 0x200 bytes into it, and passes that table on by address.
extern "C" char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* table, void* entry, uint32_t identity);

// Files the slot's entry in the store's table under the owner's identity word.
// Nothing was consumed either way, so the answer is always false.
bool lambda_7cb89c0d_op_call(uint32_t* owner, void** slot)
{
    void* entry = *slot;

    if (entry)
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, entry, *owner);
    return false;
}
}   // namespace f4m_140fe9810

// @f4 0x140fe9880
// <lambda_d6f8a9faf78da11713ce956d44d4ea0f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140fe9890 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d6f8a9fa_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fe9890

// @f4 0x140fe9930
// <lambda_16a89e481d96fb117883aa371f048f3a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fe9940 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_16a89e48_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fe9940

// @f4 0x140fe9950
// <lambda_16a89e481d96fb117883aa371f048f3a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fe9960 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_16a89e48(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fe9960

// @f4 0x140fe99a0
// <lambda_61195e758c0d374314786af74c29cc41>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fe99b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_61195e75_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fe99b0

// @f4 0x140fe99f0
// <lambda_61195e758c0d374314786af74c29cc41>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fe9a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_61195e75(ManagedObject* const& object)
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
}   // namespace f4m_140fe9a00

// @f4 0x140fe9a50
// <lambda_e419177843b3755c3e52a0de0a99baca>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140fe9a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e4191778_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fe9a60

// @f4 0x140fe9aa0
// <lambda_e419177843b3755c3e52a0de0a99baca>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140fe9ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e4191778(ManagedObject* const& object)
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
}   // namespace f4m_140fe9ab0

// @f4 0x140fe9b60
// <lambda_4684ee5d6d4ef6ce31c6097e1b120e41>::operator()   aiprocess.h:1441
namespace f4m_140fe9b70 {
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
int lambda_4684ee5d_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fe9b70

// @f4 0x140fe9ba0
// <lambda_01e8139646a7fc9522ee6ce6e0c59acf>::operator()   aiprocess.h:1453
namespace f4m_140fe9bb0 {
void BSTArray_Add_2(void* apArg1);

int lambda_01e81396_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140fe9bb0

// @f4 0x140fe9be0
// <lambda_4d7d0ad265bbcd269abaa4feb1e52c4f>::operator()   aiprocess.h:1441
namespace f4m_140fe9bf0 {
// src: PDB 1.10.155
struct TESForm {
    void* __vftable;              // +0x00
    char pad[0x12];
    unsigned char cFormType;      // +0x1a
};

// src: PDB 1.10.155
struct EquippedWeaponArrayHolder {
    void* pArray;                 // +0x00
};

// src: PDB 1.10.155
struct TBO_InstanceData {
    EquippedWeaponArrayHolder* dtr_TBO_InstanceData;  // +0x00
};

// src: PDB 1.10.155
struct BGSObjectInstance {
    TESForm* pObject;                 // +0x00
    TBO_InstanceData* spInstanceData; // +0x08
};

// src: PDB 1.10.155
struct EquippedItem {
    BGSObjectInstance Item;           // +0x00
};

extern "C" void BSTArray_Add_2(void* array, const EquippedItem* item);

// <lambda_4d7d0ad265bbcd269abaa4feb1e52c4f>::operator()  // src: PDB 1.10.155
__int64 lambda_4d7d0ad2_op_call(const EquippedItem* arEquippedItem, const EquippedItem* a2)
{
    const TESForm* itemForm = arEquippedItem->Item.pObject;
    const TESForm* weaponForm = a2->Item.pObject;
    unsigned char itemType = *(const unsigned char*)&itemForm->__vftable;
    if (weaponForm->cFormType == itemType)
    {
        TBO_InstanceData* instance = arEquippedItem->Item.spInstanceData;
        void* array = instance->dtr_TBO_InstanceData->pArray;
        BSTArray_Add_2(array, a2);
    }
    return 1;
}
}   // namespace f4m_140fe9bf0

// @f4 0x140fe9c70
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add<VATSCommand *>   bstarray.inl:629
namespace f4m_140fe9c80 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_140fe9c80 {
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_140fe9c80 {
    ReferencedObject_140fe9c80* object;

    explicit ObjectPointer_140fe9c80(ReferencedObject_140fe9c80* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_140fe9c80 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_3(ObjectPointerArray_140fe9c80* array, ReferencedObject_140fe9c80* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_140fe9c80));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_140fe9c80*>(array->data) + index) ObjectPointer_140fe9c80(object);
    return index;
}
}   // namespace f4m_140fe9c80

// @f4 0x140fe9ce0
// AddUnique<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>   bstarrayalg.h:364
namespace f4m_140fe9cf0 {
class TESObjectREFR;
class ScrapHeap;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    uint32_t count;

    void* Reserve();

public:
    uint32_t size() const { return count; }

    T* Allocate(const T& value)
    {
        return ::new (Reserve()) T(value);
    }
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& lhs, const U& rhs) const;
};

template <class T, class Equal, class Allocator, class U, unsigned PageSize>
unsigned Find(const BSTObjectArena<T, Allocator, PageSize>& arena, const U& value, const Equal& equal);

template <class T, class Allocator, unsigned PageSize>
unsigned AddUnique(BSTObjectArena<T, Allocator, PageSize>& arena, const T& value);

// src: PC_PDB_2019 0x140fe9cf0
template <>
unsigned AddUnique<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32>& arena,
    const BSPointerHandle<TESObjectREFR>& value)
{
    typedef BSPointerHandle<TESObjectREFR> Handle;
    const ArrayEqualFunctor<Handle, Handle> equal;
    unsigned index = Find(arena, value, equal);
    if (index == unsigned(-1)) {
        index = arena.size();
        arena.Allocate(value);
    }
    return index;
}
}   // namespace f4m_140fe9cf0

// @f4 0x140fe9d30
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_e0e0cb4529ca56ae417b824ffbc301e1> >   bstarray.h:614
namespace f4m_140fe9d40 {
struct CommandOwner {
  virtual ~CommandOwner();
  virtual void DeleteThis();
  long references;
};
struct CommandAction {
  unsigned char data[0x78];
};
struct VATSCommand {
  long references;
  unsigned char state[12];
  CommandOwner *owner;
  void *context;
  CommandAction action;
  VATSCommand *linkedCommand;
};
struct CommandHeap;
extern CommandHeap DAT_1438cc980;
extern int DAT_1438cce00;
extern void HitData_ClearVATSCommand(CommandAction *);
extern void HitData_dtor(CommandAction *);
extern void MemoryManager_UpdateInitState(CommandHeap *, int *);
extern void MemoryManager_Deallocate(CommandHeap *, void *, bool);

struct CommandList;
struct CommandIterator {
  VATSCommand **entry;
  CommandIterator(CommandList &list, unsigned index);
  CommandIterator(const CommandIterator &other) : entry(other.entry) {}
  ~CommandIterator() {}
  CommandIterator &operator=(const CommandIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const CommandIterator &rhs) const {
    return entry != rhs.entry;
  }
};
struct CommandList : BSTArrayHeapAllocator, BSTArrayBase {
  VATSCommand **entries() const { return static_cast<VATSCommand **>(data); }
};
inline CommandIterator::CommandIterator(CommandList &list, unsigned index) {
  entry = !list.size ? 0 : list.entries() + index;
}
struct CommandVisitor;
extern unsigned lambda_e0e0cb45_op_call(CommandVisitor *, VATSCommand **, bool *);
extern void BSTArray_DestructItems(CommandList *, unsigned, unsigned);

void BSTArray_ConditionalRemove(CommandList *list, CommandVisitor *visitor, bool unordered) {
  CommandIterator current(*list, 0u);
  unsigned action = 1;
  while (current != CommandIterator(*list, list->size) && action == 1) {
    bool erase = false;
    action = lambda_e0e0cb45_op_call(visitor, current.entry, &erase);
    if (erase) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(current.entry - list->entries());

        unsigned remaining = list->size - index - 1;
        unsigned move = remaining < 1 ? remaining : 1;
        VATSCommand *command = list->entries()[index];
        if (command) {
          if (command->references == 2 && command->linkedCommand == command)
            HitData_ClearVATSCommand(&command->action);
          if (_InterlockedDecrement(&command->references) == 0) {
            HitData_dtor(&command->action);
            CommandOwner *owner = command->owner;
            if (owner && _InterlockedDecrement(&owner->references) == 0)
              owner->DeleteThis();
            if (DAT_1438cce00 != 2)
              MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, command, false);
          }
        }
        list->MoveItems(list->data, index, list->size - move, move,
                        sizeof(command));
        --list->size;
        current = CommandIterator(*list, index);
      } else {
        VATSCommand **entries = list->entries();
        unsigned index = static_cast<unsigned>(current.entry - entries);
        if (list->size == 1) {
          if (list->data) {
            BSTArray_DestructItems(list, 0, 1);
            list->size = 0;
          }
        } else {
          VATSCommand **slot = list->entries() + index;
          for (unsigned n = 1; n; --n, ++slot) {
            VATSCommand *command = *slot;
            if (command) {
              if (command->references == 2 && command->linkedCommand == command)
                HitData_ClearVATSCommand(&command->action);
              if (_InterlockedDecrement(&command->references) == 0) {
                HitData_dtor(&command->action);
                CommandOwner *owner = command->owner;
                if (owner && _InterlockedDecrement(&owner->references) == 0)
                  owner->DeleteThis();
                if (DAT_1438cce00 != 2)
                  MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, command, false);
              }
            }
          }
          list->MoveItems(list->data, index, index + 1, list->size - index - 1,
                          sizeof(VATSCommand *));
          --list->size;
        }
        current = CommandIterator(*list, index);
      }
    } else {
      ++current.entry;
    }
  }
}
}   // namespace f4m_140fe9d40

// @f4 0x140fea120
// Find<BSTEventSink<VATSEvents::ModeChange> *,ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *,BSTEventSink<VATSEvents::ModeChange> *>,BSTArrayHeapAllocator,BSTEventSink<VATSEvents::ModeChange>    bstarrayalg.h:197
namespace f4m_140fea130 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fea130

// @f4 0x140fea170
// Find<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator,BSTEventSink<VATSEvents::ModeChange> *>   bstarrayalg.h:220
namespace f4m_140fea180 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea180

// @f4 0x140fea1c0
// Find<BSTEventSink<VATSCommand> *,ArrayEqualFunctor<BSTEventSink<VATSCommand> *,BSTEventSink<VATSCommand> *>,BSTArrayHeapAllocator,BSTEventSink<VATSCommand> *>   bstarrayalg.h:197
namespace f4m_140fea1d0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_3(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fea1d0

// @f4 0x140fea210
// Find<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator,BSTEventSink<VATSCommand> *>   bstarrayalg.h:220
namespace f4m_140fea220 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea220

// @f4 0x140fea260
// Find<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21   bstarrayalg.h:226
namespace f4m_140fea270 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock140fea270 {
    uint32_t items[32];
    DwordBlock140fea270* next;
};

struct SegmentIterator140fea270 {
    uint32_t* current;
    DwordBlock140fea270* block;

    SegmentIterator140fea270(uint32_t* position, DwordBlock140fea270* owner) : current(position), block(owner) {}
    SegmentIterator140fea270(const SegmentIterator140fea270& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray140fea270 {
    void* unk00;
    DwordBlock140fea270* readBlock;
    void* unk10;
    DwordBlock140fea270* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock140fea270* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator140fea270 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140fea270(Normalize(writeCursor), 0)
                                         : SegmentIterator140fea270(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf_140fea270(SegmentedDwordArray140fea270* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator140fea270 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock140fea270* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140fea270

// @f4 0x140fea340
// Find<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveR   bstarrayalg.h:197
namespace f4m_140fea350 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea350

// @f4 0x140fea390
// Find<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount> >   bstarrayalg.h:220
namespace f4m_140fea3a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fea3a0

// @f4 0x140fea3e0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_373211b87a7221a6e7c8db3a95634e27> >   bstarray.h:700
namespace f4m_140fea3f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xc9];
    unsigned char mc9; // +0xc9
};

struct Object5
{
    uint8_t pad0[0x122];
    unsigned char m122; // +0x122
    __forceinline Object5(const Object5& rhs_) : m122(rhs_.m122) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); }
    Object5() {}
};

unsigned char VATS_IsValidForCritical(void*);

int BSTArray_ForEach(Object* apArg1, Object3* apArg2)
{
    int ret_p2;
    int value3;
    Object2* value6;
    Object2* cur;
    void* value5;
    void* value;
    if (apArg1->m10 == 0) {
        value = 0;
    } else {
        value = apArg1->m0;
    }
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    value6 = (Object2*)value;
    if ((void*)value != (void*)value2)
    {
        value3 = apArg1->m10;
        cur = (Object2*)value;
        do
        {
            value5 = apArg2->m0;
            apArg2->m0->mc9 = VATS_IsValidForCritical(cur->m0);
            if (!((apArg2->m0->mc9 == 0 && (cur->m0->m122 & 2) == 0) && (cur->m0->m122 & 4) == 0))
            {
                goto L_89;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value2);
        value6 = cur;
    }
    { ret_p2 = 1; goto exit_p2; }
    L_89: ;
    ret_p2 = (int)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140fea3f0

// @f4 0x140fea480
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_bbf9dfafdc526262390b5e3491a41544> >   bstarray.h:700
namespace f4m_140fea490 {
// src: PC_PDB_2019 0x140fea490
// BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand>>::ForEach<lambda>(const lambda&) (Game/AI/Combat/VATS.cpp)

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (VATSCommand, reduced to the fields the lambda reads)
class VATSCommand
{
public:
    enum Type
    {
        kType5 = 5,
        kType11 = 11
    };

    volatile long uiRefCount;   // 000
    uint32_t eType;             // 004
    char unk008[0x122 - 0x008];
    uint8_t ucFlags;            // 122 (bit 0 checked by the lambda)
};

// src: PC_PDB_2019
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    static void Release(T* apPtr);
};

// src: PC_PDB_2019
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray iterator: a wrapped element pointer)
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            const iterator& rIter = it;   // the game keeps the iterator in memory (reloaded after the interlocked add)
            result = functor(*rIter);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

// The lambda of the original (VATS.cpp): keeps the first command that is not of type 11 or 5 and not flagged,
// and stops once one is found.
struct FindVATSCommandFunc
{
    BSContainer::ForEachResult operator()(BSTSmartPointer<VATSCommand>& arspCommand) const
    {
        VATSCommand* pCommand = arspCommand.get();
        if (pCommand->eType != VATSCommand::kType11 && pCommand->eType != VATSCommand::kType5 && !(pCommand->ucFlags & 1))
            rspResult = arspCommand;
        return rspResult ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSTSmartPointer<VATSCommand>& rspResult;

private:
    FindVATSCommandFunc& operator=(const FindVATSCommandFunc&);
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand> >::ForEach<FindVATSCommandFunc>(const FindVATSCommandFunc& functor);
}   // namespace f4m_140fea490

// @f4 0x140fea540
// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::ForEach<<lambda_bea43af5cffa8f74d423a1e8cbae9f91> >   bstarray.h:712
namespace f4m_140fea550 {
struct Element
{
    uint8_t unknown000[0x60];
};

class Visitor
{
public:
    uint32_t lambda_bea43af5_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_2(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_2(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_bea43af5_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140fea550

// @f4 0x140fea5b0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::VATSCalculator>   bstarray.h:676
namespace f4m_140fea5c0 {
// src: reasoned (an item: its owner id at 0x08)
struct Item_140fea5c0
{
    uint64_t unk00;
    uint32_t ownerID; // 0x08
};

// src: reasoned (the accumulation context)
struct Total_140fea5c0
{
    void*    subject; // 0x00
    uint32_t ownerID; // 0x08
    float    total;   // 0x0C
};

float HitData_PredictVATSCommandHealthDamage(Item_140fea5c0** item);
float Actor_DifficultyLevelAdjustHealthModifier(void* subject, float value);

// src: reasoned (an array of item pointers: data at 0x00, size at 0x10)
struct ItemArray_140fea5c0
{
    int32_t BSTArray_ForEach_3(Total_140fea5c0* total);

    Item_140fea5c0** data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// Adds up the weighted values of the items with the context's owner. Always continues.
int32_t ItemArray_140fea5c0::BSTArray_ForEach_3(Total_140fea5c0* total)
{
    Item_140fea5c0** it = size == 0 ? NULL : data;
    Item_140fea5c0** end = size == 0 ? NULL : data + size;
    for (; it != end; ++it)
    {
        if (*it && (*it)->ownerID == total->ownerID)
            total->total += Actor_DifficultyLevelAdjustHealthModifier(total->subject, HitData_PredictVATSCommandHealthDamage(it));
    }
    return 1;
}
}   // namespace f4m_140fea5c0

// @f4 0x140fea630
// CombatManager::ForEachCombatGroupTargetingActor<`anonymous namespace'::IdentifyNearestCombatantFunctor>   combatmanager.h:183
namespace f4m_140fea640 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int IdentifyNearestCombatantFunctor_op_call(void* visitor, Item* item);

int CombatManager_ForEachCombatGroupTargetingActor(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = IdentifyNearestCombatantFunctor_op_call(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140fea640

// @f4 0x140fea6c0
// CombatManager::ForEachCombatGroupTargetingActor<`anonymous namespace'::WouldKillAllCombatantsAlreadyHaveTargetFunctor>   combatmanager.h:183
namespace f4m_140fea6d0 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int WouldKillAllCombatantsAlreadyHaveTargetFunctor_op_call(void* visitor, Item* item);

int CombatManager_ForEachCombatGroupTargetingActor_2(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = WouldKillAllCombatantsAlreadyHaveTargetFunctor_op_call(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140fea6d0

// @f4 0x140fea750
// CombatManager::ForEachCombatGroupTargetingActor<`anonymous namespace'::WouldKillAllCombatantsIdentifyNearestTargetFunctor>   combatmanager.h:183
namespace f4m_140fea760 {
struct Item;

struct Container {
    uint8_t pad0[0x10];
    Item** items;
    uint8_t pad18[0x2];
    uint16_t count;
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int WouldKillAllCombatantsIdentifyNearestTargetFunctor_op_call(void* visitor, Item* item);

int CombatManager_ForEachCombatGroupTargetingActor_3(Container* self, void* visitor, void* arg)
{
    int result = 1;
    for (uint32_t i = 0; i < self->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = self->items[i];
        if (item && CombatGroup_IsTarget(item, arg))
        {
            result = WouldKillAllCombatantsIdentifyNearestTargetFunctor_op_call(visitor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_140fea760

// @f4 0x140fea7e0
// IsInArray<BSTEventSink<VATSEvents::ModeChange> *,ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange> *,BSTEventSink<VATSEvents::ModeChange> *>,BSTArrayHeapAllocator,BSTEventSink<VATSEvents::ModeCha   bstarrayalg.h:305
namespace f4m_140fea7f0 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange>*, BSTEventSink<VATSEvents::ModeChange>*>: tells whether two items are the same.
struct BSTEventSinkVATSEvents_ModeChangeEqualFunctor {
    bool operator()(const BSTEventSinkVATSEvents_ModeChange* a, const BSTEventSinkVATSEvents_ModeChange* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkVATSEvents_ModeChangePtrArray& array, BSTEventSinkVATSEvents_ModeChange*& key, BSTEventSinkVATSEvents_ModeChangeEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkVATSEvents_ModeChange**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea7f0

// @f4 0x140fea840
// IsInArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator,BSTEventSink<VATSEvents::ModeChange> *>   bstarrayalg.h:310
namespace f4m_140fea850 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkVATSEvents_ModeChangePtrArray& array, BSTEventSinkVATSEvents_ModeChange*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkVATSEvents_ModeChange**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea850

// @f4 0x140fea8a0
// IsInArray<BSTEventSink<VATSCommand> *,ArrayEqualFunctor<BSTEventSink<VATSCommand> *,BSTEventSink<VATSCommand> *>,BSTArrayHeapAllocator,BSTEventSink<VATSCommand> *>   bstarrayalg.h:305
namespace f4m_140fea8b0 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<VATSCommand>*, BSTEventSink<VATSCommand>*>: tells whether two items are the same.
struct BSTEventSinkVATSCommandEqualFunctor {
    bool operator()(const BSTEventSinkVATSCommand* a, const BSTEventSinkVATSCommand* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkVATSCommandPtrArray& array, BSTEventSinkVATSCommand*& key, BSTEventSinkVATSCommandEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkVATSCommand**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea8b0

// @f4 0x140fea900
// IsInArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator,BSTEventSink<VATSCommand> *>   bstarrayalg.h:310
namespace f4m_140fea910 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkVATSCommandPtrArray& array, BSTEventSinkVATSCommand*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkVATSCommand**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140fea910

// @f4 0x140fea980
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fea990 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fea990

// @f4 0x140fea9a0
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fea9b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fea9b0

// @f4 0x140fea9c0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140fea9d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140fea9d0

// @f4 0x140feaa70
// BSTEventSource<VATSEvents::ModeChange>::BSTEventSource<VATSEvents::ModeChange>   bstevent.h:126
namespace f4m_140feaa80 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140feaa80 {
    Array_140feaa80()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_140feaa80();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140feaa80 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140feaa80 {
    Object_140feaa80* BSTEventSource_ctor();

    Lock_140feaa80  lock;    // 00
    Array_140feaa80 first;   // 08
    Array_140feaa80 second;  // 20
    Array_140feaa80 third;   // 38
    bool            flag;    // 50
};

Object_140feaa80* Object_140feaa80::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140feaa80::Array_140feaa80();
    second.Array_140feaa80::Array_140feaa80();
    third.Array_140feaa80::Array_140feaa80();
    flag = false;
    return this;
}
}   // namespace f4m_140feaa80

// @f4 0x140feaae0
// BSTEventSource<VATSCommand>::BSTEventSource<VATSCommand>   bstevent.h:126
namespace f4m_140feaaf0 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_ctor_2(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace f4m_140feaaf0

// @f4 0x140feac20
// `anonymous namespace'::IdentifyNearestCombatantFunctor::IdentifyNearestCombatantFunctor   vats.cpp:3760
namespace f4m_140feac30 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* out, void* self);

struct FUN_140feac30_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" FUN_140feac30_Struct* IdentifyNearestCombatantFunctor_ctor(FUN_140feac30_Struct* self)
{
    uint32_t value = BSUntypedPointerHandle_hNull;
    self->unk00 = 0;
    uint32_t local = value;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&local, self);
    self->unk08 = 0x4abebc20U;
    return self;
}
}   // namespace f4m_140feac30

// @f4 0x140feac60
// `anonymous namespace'::VATSCalculator::VATSCalculator   vats.cpp:2950
namespace f4m_140feac70 {
struct Object;

struct Member8_Object
{
	char data[0x4];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned int uc;
};

void TESObjectREFR_GetHandle(unsigned __int64, void*);

Object* VATSCalculator_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	TESObjectREFR_GetHandle(auiArg1, &apThis->k8);
	apThis->uc = 0;
	return apThis;
}
}   // namespace f4m_140feac70

// @f4 0x140feac90
// VATSCameraContext::VATSCameraContext   vats.cpp:436
namespace f4m_140feaca0 {
void UIUtils_PlayMenuSound(const char* soundName); // plays a UI sound by name
void BSTSmartPointerIntrusiveRefCount_Release(void* object);          // releases a reference

extern const char DAT_142d58e98[]; // "UIVATSCameraOut"

// A released-on-reset reference.
struct FUN_140feaca0_Ptr
{
    void Reset()
    {
        if (void* p = ptr)
        {
            ptr = NULL;
            BSTSmartPointerIntrusiveRefCount_Release(p);
        }
    }
    void* ptr;
};

// Reasoned: the VATS camera state, reset when VATS ends.
struct FUN_140feaca0_Camera
{
    FUN_140feaca0_Camera* VATSCameraContext_ctor();
    void VATSCameraContext_ClearContext(); // finishes the reset

    void*   unk00;        // 0x00
    uint8_t unk08[0x30];
    FUN_140feaca0_Ptr target;    // 0x38
    FUN_140feaca0_Ptr secondary; // 0x40
    uint8_t unk48[0x24];
    uint8_t unk6C;        // 0x6c
    bool    unk6D;        // 0x6d
    uint8_t unk6E[0x1b];
    bool    cameraActive; // 0x89
};

FUN_140feaca0_Camera* FUN_140feaca0_Camera::VATSCameraContext_ctor()
{
    unk00 = NULL;
    target.ptr = NULL;
    secondary.ptr = NULL;
    unk6D = false;
    if (cameraActive)
    {
        cameraActive = false;
        UIUtils_PlayMenuSound(DAT_142d58e98);
    }
    unk6C = 0;
    target.Reset();
    secondary.Reset();
    VATSCameraContext_ClearContext();
    return this;
}
}   // namespace f4m_140feaca0

// @f4 0x140fead40
// `anonymous namespace'::WouldKillAllCombatantsIdentifyNearestTargetFunctor::WouldKillAllCombatantsIdentifyNearestTargetFunctor   vats.cpp:3722
namespace f4m_140fead50 {
extern uint32_t BSUntypedPointerHandle_hNull;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t *handle, void **reference);

struct ReferenceDeadlineState {
  void *owner;
  void *reference;
  float deadline;
  bool enabled;
  bool cancelled;
};

// src: reasoned reference capture initialization with a default deadline.
ReferenceDeadlineState *InitializeReferenceDeadlineState(
    ReferenceDeadlineState *state, void *owner, bool enabled) {
  state->owner = owner;
  uint32_t handle = BSUntypedPointerHandle_hNull;
  state->reference = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &state->reference);
  state->enabled = enabled;
  state->deadline = 6250000.0f;
  state->cancelled = false;
  return state;
}
}   // namespace f4m_140fead50

// @f4 0x140fead90
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140feada0 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkVATSEvents_ModeChangePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140feada0

// @f4 0x140feadd0
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140feade0 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkVATSCommandPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140feade0

// @f4 0x140feae10
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140feae20 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_3(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace f4m_140feae20

// @f4 0x140feaec0
// BSTEventSource<VATSEvents::ModeChange>::~BSTEventSource<VATSEvents::ModeChange>
namespace f4m_140feaed0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140feaed0

// @f4 0x140feaf60
// BSTEventSource<VATSCommand>::~BSTEventSource<VATSCommand>
namespace f4m_140feaf70 {
// Destructor of an object holding three engine arrays: tears them down in reverse order, freeing each one's heap
// block when it has one. The array destructors are not declared in the shared header yet, so they are called by
// placeholder.

void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct PtrArray140feaf70 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void Destroy()
	{
		if (data) {
			Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}
};

struct ArrayOwner140feaf70
{
	void BSTEventSource_dtor_2();

	uint64_t unk00;             // 00
	PtrArray140feaf70 first;   // 08
	PtrArray140feaf70 second;  // 20
	PtrArray140feaf70 third;   // 38
};

void ArrayOwner140feaf70::BSTEventSource_dtor_2()
{
	third.Destroy();
	second.Destroy();
	first.Destroy();
}
}   // namespace f4m_140feaf70

// @f4 0x140feb070
// VATSCameraContext::~VATSCameraContext   vats.cpp:442
namespace f4m_140feb080 {
struct CameraNode;
void BSTSmartPointerIntrusiveRefCount_Release(CameraNode* node);
void UIUtils_PlayMenuSound(const char* eventName);

struct VATSCamera
{
    char cameraState[0x38];
    CameraNode* focusNode;
    CameraNode* trackingNode;
    char trackingState[0x24];
    bool tracking;
    char transitionState[0x1c];
    bool playingExitCue;

    void VATSCameraContext_dtor();
};

void VATSCameraContext_ClearContext(VATSCamera* camera);

inline void ClearCameraNode(CameraNode*& node)
{
    if (CameraNode* previous = node)
    {
        node = 0;
        BSTSmartPointerIntrusiveRefCount_Release(previous);
    }
}

void VATSCamera::VATSCameraContext_dtor()
{
    if (playingExitCue)
    {
        playingExitCue = false;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }

    tracking = false;
    ClearCameraNode(focusNode);
    ClearCameraNode(trackingNode);
    VATSCameraContext_ClearContext(this);
    BSTSmartPointerIntrusiveRefCount_Release(trackingNode);
    return BSTSmartPointerIntrusiveRefCount_Release(focusNode);
}
}   // namespace f4m_140feb080

// @f4 0x140feb3a0
// `anonymous namespace'::VATSCalculator::operator()   vats.cpp:2953
namespace f4m_140feb3b0 {
extern "C" float HitData_PredictVATSCommandHealthDamage(void** arg);
extern "C" float Actor_DifficultyLevelAdjustHealthModifier(void* object, float value);

// The target recorded by the argument; its type tag sits at 0x08.  src: reasoned name
struct TargetEntry {
    char pad00[8];
    uint32_t type;  // 0x08
};

// The accumulator: a target pointer, a matching tag and a running float.  src: reasoned name
struct MatchCounter {
    void* target;    // 0x00
    uint32_t type;   // 0x08
    float total;     // 0x0c
};

// Adds the sampled value to the running total when the target's tag matches.  src: reasoned name
int32_t MatchCounter_Sample(MatchCounter* self, void** arg)
{
    TargetEntry* entry = (TargetEntry*)*arg;
    if (entry != NULL && entry->type == self->type) {
        float value = HitData_PredictVATSCommandHealthDamage(arg);
        self->total += Actor_DifficultyLevelAdjustHealthModifier(self->target, value);
    }
    return 1;
}
}   // namespace f4m_140feb3b0

// @f4 0x140feb6b0
// BSTEventSink<TESDeathEvent>::`scalar deleting destructor'
namespace f4m_140feb6c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TESDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESDeathEvent@@@@)
template <>
class BSTEventSink<TESDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb6c0

// @f4 0x140feb700
// BSTEventSink<ProjectileBeginUpdateEvent>::`scalar deleting destructor'
namespace f4m_140feb710 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ProjectileBeginUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VProjectileBeginUpdateEvent@@@@)
template <>
class BSTEventSink<ProjectileBeginUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ProjectileBeginUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ProjectileBeginUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ProjectileBeginUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb710

// @f4 0x140feb750
// BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140feb760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_14275ff40 {
    void* member;  // 00
};
void BSTSmartPointerIntrusiveRefCount_Release(void* member);

// Destroys the object (BSTSmartPointerIntrusiveRefCount_Release on its member), freeing it on the engine heap when flags bit 0 is set.
Object_14275ff40* BSTSmartPointer_scalar_deleting_destructor(Object_14275ff40* object, uint32_t flags)
{
    BSTSmartPointerIntrusiveRefCount_Release(object->member);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb760

// @f4 0x140feb7b0
// IValidateGoalFunctor::`scalar deleting destructor'
namespace f4m_140feb7c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIValidateGoalFunctor@@)
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
};

// src: RTTI (slot 0 of IValidateGoalFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IValidateGoalFunctor* object, unsigned int flags)
{
    object->IValidateGoalFunctor::~IValidateGoalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb7c0

// @f4 0x140feb800
// VATS::`scalar deleting destructor'
namespace f4m_140feb810 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class VATS;

void VATS_dtor(VATS* object);  // VATS's destructor

// src: RTTI (slot 0 of VATS's vtable, .?AVVATS@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATS* object, unsigned int flags)
{
    VATS_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb810

// @f4 0x140feb860
// VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::`scalar deleting destructor'
namespace f4m_140feb870 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIValidateGoalFunctor@@)
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
};

// src: RTTI (.?AVValidateStrangerLineOfSightGoalToOriginFunctor@VATSUtils@@)
namespace VATSUtils {
    class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
    public:
        virtual ~ValidateStrangerLineOfSightGoalToOriginFunctor() {}
    };
}

// src: RTTI (slot 0 of VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor* object, unsigned int flags)
{
    object->VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::~ValidateStrangerLineOfSightGoalToOriginFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140feb870

// @f4 0x140feb8c0
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140feb8d0 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_4(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_140feb8d0

// @f4 0x140feb920
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140feb930 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkVATSCommand* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkVATSCommandPtrArray::Add(BSTEventSinkVATSCommand* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkVATSCommand*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkVATSCommand**>(data)[index]) BSTEventSinkVATSCommand*(item);
    }
    return index;
}
}   // namespace f4m_140feb930

// @f4 0x140feb980
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140feb990 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class VATSCommand : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

// BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct VATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const VATSCommandPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t VATSCommandPtrArray::Add(const VATSCommandPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(VATSCommandPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<VATSCommandPtr*>(data)[index]) VATSCommandPtr(item);
    }
    return index;
}
}   // namespace f4m_140feb990

// @f4 0x140feb9f0
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140feba00 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_140feba00

// @f4 0x140feba20
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140feba30 {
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
}   // namespace f4m_140feba30

// @f4 0x140feba60
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140feba70 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkVATSCommandPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkVATSCommand*));
}
}   // namespace f4m_140feba70

// @f4 0x140febaa0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140febab0 {
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140febab0

// @f4 0x140febae0
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140febaf0 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSEvents_ModeChangePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140febaf0

// @f4 0x140febb10
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140febb20 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSCommandPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140febb20

// @f4 0x140febb40
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140febb50 {
// BSTArray_Clear: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_Clear(bool release);
    void BSTArray_DestructItems(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_Clear(bool release)
{
    if (allocator.data)
    {
        BSTArray_DestructItems(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140febb50

// @f4 0x140febb80
// VATSCameraContext::ClearCamera   vats.cpp:448
namespace f4m_140febb90 {
extern "C" void BGSCameraShot_FreeCamera(void* ptr);

extern "C" void VATSCameraContext_ClearCamera(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x18);
    if (ptr != nullptr) {
        BGSCameraShot_FreeCamera(ptr);
    }
    *reinterpret_cast<uint32_t*>(p + 0x50) = 0xBF800000U;
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x48) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x54) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x5C) = 0;
}
}   // namespace f4m_140febb90

// @f4 0x140febbc0
// VATSCameraContext::ClearContext   vats.cpp:473
namespace f4m_140febbd0 {
class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class VATSCommand;
template <class T> class BSSimpleList;

class BGSCameraShot
{
public:
    enum CAM_ACTION { };
    void FreeCamera() throw();
};

class ImageSpaceModifierInstance
{
public:
    static void Stop(ImageSpaceModifierInstance* apInstance) throw();
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {};
class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstance {};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

template <class T>
class BSTSmartPointer_140febbd0
{
public:
    T* pObject;
};

class VATSCameraContext
{
public:
    void ClearContext();

    BGSCameraPath* pForceCameraPath;                        // 0x00
    BGSCameraPath* pCameraPath;                             // 0x08
    BSSimpleList<BGSCameraShot*>* pCameraList;              // 0x10
    BGSCameraShot* pCamera;                                 // 0x18
    ImageSpaceModifierInstanceForm* pImagespaceMod;         // 0x20
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod; // 0x28
    BGSCameraShot::CAM_ACTION eCameraAction;                // 0x30
    BSTSmartPointer_140febbd0<VATSCommand> spCameraCommand; // 0x38
    BSTSmartPointer_140febbd0<VATSCommand> spPreviousCommand; // 0x40
    float fCameraTimer;                                     // 0x48
    float fCameraMinTimer;                                  // 0x4c
    float fDynamicCamCutTime;                               // 0x50
    float fDynamicCamShotTimer;                             // 0x54
    float fDynamicCamActionTime;                            // 0x58
    float fDynamicCamIntroTime;                             // 0x5c
    float fDynamicCamOutroTime;                             // 0x60
    float fNextHitFrameSec;                                 // 0x64
    bool bAdvanceCameraShot;                                // 0x68
    bool bHasFollowCamera;                                  // 0x69
    bool bHasHitCamera;                                     // 0x6a
    bool bDynamicCameraTimes;                               // 0x6b
    bool bCalculateHitFrame;                                // 0x6c
    bool bForce1stPerson;                                   // 0x6d
    bool bCameraPathFinished;                               // 0x6e
    NiPoint3 DollyStartingPos;                              // 0x70
    float fDollyStartTime;                                  // 0x7c
    float fDollyPercentage;                                 // 0x80
    float fDollyTime;                                       // 0x84
    bool bDollyToNewPos;                                    // 0x88
    bool bPlayCameraZoomSounds;                             // 0x89
};

// src: PC_PDB_2019 0x140febbd0
void VATSCameraContext::ClearContext()
{
    DollyStartingPos = NiPoint3_ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    bPlayCameraZoomSounds = false;
    if (pCamera)
        pCamera->FreeCamera();
    pCamera = 0;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    fDynamicCamCutTime = -1.0f;
    fDynamicCamShotTimer = 0.0f;
    fDynamicCamActionTime = 0.0f;
    fDynamicCamIntroTime = 0.0f;
    fDynamicCamOutroTime = 0.0f;
    pCameraPath = 0;
    pCameraList = 0;
    fNextHitFrameSec = 3.402823466e+38f;
    bAdvanceCameraShot = false;
    bHasFollowCamera = false;
    bHasHitCamera = false;
    bDynamicCameraTimes = false;
    bCameraPathFinished = true;
    eCameraAction = (BGSCameraShot::CAM_ACTION)0;
    if (pImagespaceMod)
        ImageSpaceModifierInstance::Stop(pImagespaceMod);
    pImagespaceMod = 0;
    if (pTransitionImagespaceMod)
        ImageSpaceModifierInstance::Stop(pTransitionImagespaceMod);
    pTransitionImagespaceMod = 0;
}
}   // namespace f4m_140febbd0

// @f4 0x140febc80
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140febc90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140febc90

// @f4 0x140febc90
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140febca0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140febca0

// @f4 0x140febca0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140febcb0 {
class VATSCommand;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* pPointee;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct RefCountedHandle_140febcb0
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;
};

struct HitData_140febcb0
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
    uint64_t unk68;
    uint64_t unk70;
};

class VATSCommand
{
public:
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    RefCountedHandle_140febcb0* handle;
    uint64_t unk18;
    HitData_140febcb0 hitData;
    VATSCommand* self;
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void HitData_ClearVATSCommand(HitData_140febcb0* hitData);
extern "C" void HitData_dtor(HitData_140febcb0* hitData);
extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: PC_PDB_2019 0x140febcb0
void BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> item_t;
    item_t* item = reinterpret_cast<item_t*>(this->data) + aiStartIndex;
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            VATSCommand* object = item->pPointee;

            if (object)
            {
                if (object->refCount == 2 && object->self == object)
                    HitData_ClearVATSCommand(&object->hitData);

                long count0 = _InterlockedDecrement(&object->refCount);
                if (count0 == 0)
                {
                    HitData_dtor(&object->hitData);

                    RefCountedHandle_140febcb0* handle = object->handle;
                    if (handle)
                    {
                        if (_InterlockedDecrement(&handle->refCount) == 0)
                            handle->DeleteThis();
                    }

                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
                }
            }

            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140febcb0

// @f4 0x140febd50
// VATSCameraContext::EndPlayback   vats.cpp:530
namespace f4m_140febd60 {
extern "C" void UIUtils_PlayMenuSound(const char* name);
extern "C" void BSTSmartPointerIntrusiveRefCount_Release(void* ptr);
extern "C" void VATSCameraContext_ClearContext(void* self);

struct Cls_140febd60 {
    uint8_t unk00[0x38];
    void* unk38;
    void* unk40;
    uint8_t unk48[0x24];
    uint8_t unk6c;
    uint8_t unk6d;
    uint8_t unk6e[0x1b];
    uint8_t unk89;
};

extern "C" void VATSCameraContext_EndPlayback(Cls_140febd60* self)
{
    if (self->unk89 != 0) {
        self->unk89 = 0;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }
    self->unk6c = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* p38 = self->unk38;
    if (p38 != nullptr) {
        self->unk38 = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(p38);
    }
    void* p40 = self->unk40;
    if (p40 != nullptr) {
        self->unk40 = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(p40);
    }
    VATSCameraContext_ClearContext(self);
    self->unk6d = 0;
}
}   // namespace f4m_140febd60

// @f4 0x140fec2f0
// Projectile::GetImpactData   projectile.h:581
namespace f4m_140fec300 {
// Reasoned: the object at 0x110 while the count at 0x120 is nonzero, else NULL.
struct FUN_140fec300_Object
{
    void* Projectile_GetImpactData() const;

    uint8_t  unk000[0x110];
    void*    object; // 0x110
    uint8_t  unk118[8];
    uint32_t count;  // 0x120
};

void* FUN_140fec300_Object::Projectile_GetImpactData() const
{
    if (count == 0)
        return NULL;
    return object;
}
}   // namespace f4m_140fec300

// @f4 0x140fec310
// Projectile::GetImpacts   projectile.h:582
namespace f4m_140fec320 {
// Projectile_GetImpacts: returns address 0x110 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* Projectile_GetImpacts(void* self) { return (char*)self + 0x110; }
}   // namespace f4m_140fec320

// @f4 0x140fec320
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140fec330 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140fec330

// @f4 0x140fec330
// VATSCameraContext::GetNextCamera   vats.cpp:764
namespace f4m_140fec340 {
struct Node_140fec340
{
    void* item;                 // 0x00
    Node_140fec340* next;       // 0x08
};

struct List_140fec340
{
    char pad00[0x10];
    Node_140fec340* head;       // 0x10
};

void* VATSCameraContext_GetNextCamera(List_140fec340* list, void* key)
{
    Node_140fec340* node = list->head;
    if (key)
    {
        while (node)
        {
            Node_140fec340* current = node;
            node = node->next;
            if (current->item == key)
                break;
        }
    }
    return node ? node->item : 0;
}
}   // namespace f4m_140fec340

// @f4 0x140fec360
// BGSCameraShot::GetNoTracer   bgscamerashot.h:182
namespace f4m_140fec370 {
struct Self140fec370 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60;
    int f68;
    unsigned int low : 4;
    unsigned int value : 1;
};

// src: reasoned - flag bit 4 of the dword at 0x6c
bool BGSCameraShot_GetNoTracer(Self140fec370* self)
{
    return self->value ? true : false;
}
}   // namespace f4m_140fec370

// @f4 0x140fec370
// BGSCameraShot::GetPlayerTimeMult   bgscamerashot.h:146
namespace f4m_140fec380 {
// The object whose float at 0x70 is read.
struct WideFloatHolder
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
    uint64_t unk68;
    float value;
};

float BGSCameraShot_GetPlayerTimeMult(WideFloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_140fec380

// @f4 0x140fec380
// BSTSmartPointer<PathingRequestClosePoint,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_140fec390 {
__int64 BSTSmartPointer_GetPtr(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140fec390

// @f4 0x140fec390
// BGSCameraShot::GetTargetTimeMult   bgscamerashot.h:150
namespace f4m_140fec3a0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    unsigned char pad70;
    unsigned char pad71;
    unsigned char pad72;
    unsigned char pad73;
    float unk74;
};

float BGSCameraShot_GetTargetTimeMult(C* self)
{
    return self->unk74;
}
}   // namespace f4m_140fec3a0

// @f4 0x140fec890
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140fec8a0 {
struct RefObj {
    uint32_t refCount;
};

struct RefArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase count;
};

extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(RefArray* self, uint32_t index, RefObj** src)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    bool ok = BSTArrayBase_InsertUninitialized(&self->count, functor, self->alloc.data, self->alloc.capacity, index, 8);
    if (ok) {
        RefObj** slot = (RefObj**)self->alloc.data + index;
        if (slot) {
            *slot = *src;
            if (*src) _InterlockedIncrement((long*)&(*src)->refCount);
        }
    }
    return ok;
}
}   // namespace f4m_140fec8a0

// @f4 0x140fec910
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140fec920 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140fec920

// @f4 0x140fec950
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fec960 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSEvents_ModeChangePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkVATSEvents_ModeChange*));
}
}   // namespace f4m_140fec960

// @f4 0x140fec980
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fec990 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSCommandPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkVATSCommand*));
}
}   // namespace f4m_140fec990

// @f4 0x140fec9b0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140fec9c0 {
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140fec9c0

// @f4 0x140fec9e0
// BSTEventSource<VATSEvents::ModeChange>::Notify   bstevent.h:207
namespace f4m_140fec9f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140fec9f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140fec9f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140fec9f0;
class Unknown140fec9f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140fec9f0 {
public:
    virtual ~UnknownSink140fec9f0();
    virtual int ProcessEvent(const UnknownEvent140fec9f0* event, Unknown140fec9f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140fec9f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140fec9f0*> sinks;
    BSTArray<UnknownSink140fec9f0*> pendingRegisters;
    BSTArray<UnknownSink140fec9f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140fec9f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140fec9f0::BSTEventSource_Notify_2(const UnknownEvent140fec9f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140fec9f0

// @f4 0x140fecce0
// BSTEventSource<VATSCommand>::Notify   bstevent.h:207
namespace f4m_140feccf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140feccf0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140feccf0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140feccf0;
class Unknown140feccf0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140feccf0 {
public:
    virtual ~UnknownSink140feccf0();
    virtual int ProcessEvent(const UnknownEvent140feccf0* event, Unknown140feccf0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140feccf0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140feccf0*> sinks;
    BSTArray<UnknownSink140feccf0*> pendingRegisters;
    BSTArray<UnknownSink140feccf0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140feccf0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140feccf0::BSTEventSource_Notify(const UnknownEvent140feccf0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140feccf0

// @f4 0x140fed090
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RRemoveAt   bstarray.inl:1098
namespace f4m_140fed0a0 {
struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_Remove(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RRemoveAt(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RRemoveAt(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove(uiIndex, 1);
    return At(uiIndex - 1);
}
}   // namespace f4m_140fed0a0

// @f4 0x140fed100
// BSTEventSource<VATSEvents::ModeChange>::RegisterSink   bstevent.h:131
namespace f4m_140fed110 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140fed110

// @f4 0x140fed2b0
// BSTEventSource<VATSCommand>::RegisterSink   bstevent.h:131
namespace f4m_140fed2c0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140fed2c0

// @f4 0x140fed460
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140fed470 {
// A BSTArray of 8-byte items: the heap block, then the element count.
struct ItemArray140fed470 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void BSTArray_Remove(uint32_t index, uint32_t count);
};
// Destroy `count` items starting at `index`.
void BSTArray_DestructItems(ItemArray140fed470* array, uint32_t index, uint32_t count);

// BSTArray<T>::RemoveRange: destroy `count` items at `index` and close the gap (or just empty the array).
void ItemArray140fed470::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (allocator.data != NULL)
        {
            BSTArray_DestructItems(this, 0, base.size);
            base.size = 0;
        }
    }
    else
    {
        BSTArray_DestructItems(this, index, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, 8);
        base.size -= count;
    }
}
}   // namespace f4m_140fed470

// @f4 0x140fed4f0
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140fed500 {
class VATSCommand;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140fed500
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140fed500

// @f4 0x140fed560
// BSTArray<BSTEventSink<VATSEvents::ModeChange> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fed570 {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes count elements at index by moving the array's tail into the gap (order not kept)
// src: reasoned name (BSTArray RemoveFast pattern)
void BSTPointerArrayRemoveFast(BSTPointerArray* array, uint32_t index, uint32_t count)
{
    uint32_t size = array->base.size;
    uint32_t moveCount = count;
    if (size - index - count < count) {
        moveCount = size - index - count;
    }
    array->base.MoveItems(array->allocator.data, index, size - moveCount, moveCount, 8);
    array->base.size -= count;
}
}   // namespace f4m_140fed570

// @f4 0x140fed5c0
// BSTArray<BSTEventSink<VATSCommand> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fed5d0 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140fed5d0

// @f4 0x140fed620
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140fed630 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast_2(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_3(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_3(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_2(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140fed630

// @f4 0x140fed690
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140fed6a0 {
extern void BSTArray_DestructItems(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    BSTArray_DestructItems(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_140fed6a0

// @f4 0x140fed710
// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_140fed720 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned __int64 BSTArray_DestructItems(Object*, unsigned int, unsigned int);

void BSTArray_RemoveLast(Object* apThis)
{
	unsigned __int64 r0 = BSTArray_DestructItems(apThis, apThis->u10 - 1, 1);
	unsigned __int64 v0 = r0;
	--apThis->u10;
}
}   // namespace f4m_140fed720

// @f4 0x140fed780
// VATSCameraContext::ResetPlayback   vats.cpp:497
namespace f4m_140fed790 {
extern void UIUtils_PlayMenuSound(const char* message);
extern void BSTSmartPointerIntrusiveRefCount_Release(void* block);

struct VatsCameraState;
extern VatsCameraState* VATSCameraContext_ClearContext(VatsCameraState* state);

// Layout of the camera state owned by the VATS UI.  src: reasoned name from the "UIVATSCameraOut" message.
struct VatsCameraState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* cameraPtr38;
    void* cameraPtr40;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint8_t byte6c;
    uint8_t unk6d;
    uint8_t unk6e;
    uint8_t unk6f;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint8_t unk88;
    bool cameraActive89;

    // Clears the VATS camera state, releases its buffers and forwards to the base reset.
    // src: reasoned name from the "UIVATSCameraOut" message sent here.
    VatsCameraState* Clear();
};

VatsCameraState* VatsCameraState::Clear() {
    if (cameraActive89) {
        cameraActive89 = false;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }
    byte6c = 0;
    void*& slot = cameraPtr38;
    if (slot) {
        void* block = slot;
        slot = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(block);
    }
    if (cameraPtr40) {
        void* block = cameraPtr40;
        cameraPtr40 = nullptr;
        BSTSmartPointerIntrusiveRefCount_Release(block);
    }
    return VATSCameraContext_ClearContext(this);
}
}   // namespace f4m_140fed790

// @f4 0x140fed7f0
// VATSCameraContext::ScaleByInversePlayerMult   vats.cpp:629
namespace f4m_140fed800 {
struct Source_140fed800
{
    char pad00[0x70];
    float base;         // 0x70
    char pad74[4];
    float scale;        // 0x78
};

extern void* DAT_1458e2a30;

float VATS_GetPlayerUpdateMult(void* object);

float VATSCameraContext_ScaleByInversePlayerMult(float value, Source_140fed800* source, bool useGlobal)
{
    float divisor;
    if (useGlobal)
        divisor = VATS_GetPlayerUpdateMult(DAT_1458e2a30);
    else
        divisor = source->base;
    divisor *= source->scale;
    if (divisor > 0.0f)
        value /= divisor;
    return value;
}
}   // namespace f4m_140fed800

// @f4 0x140fed840
// VATSCameraContext::ScaleByPlayerMult   vats.cpp:642
namespace f4m_140fed850 {
extern void* DAT_1458e2a30;

float VATS_GetPlayerUpdateMult(void* source);

struct ScaleSource
{
    uint8_t unk00[0x70];
    float baseScale;     
    uint8_t unk74[0x78 - 0x74];
    float scaleFactor;   
};

float VATSCameraContext_ScaleByPlayerMult(float value, ScaleSource* target, uint8_t useGlobal)
{
    float scale;
    if (useGlobal)
        scale = VATS_GetPlayerUpdateMult(DAT_1458e2a30);
    else
        scale = target->baseScale;

    scale *= target->scaleFactor;

    if (scale > 0.0f)
        value *= scale;

    return value;
}
}   // namespace f4m_140fed850

// @f4 0x140feda00
// VATSCameraContext::StartCameraImagespaceMod   vats.cpp:610
namespace f4m_140feda10 {
extern float DAT_143726a50;

class NiAVObject;
class TESImageSpaceModifier;

class ImageSpaceModifierInstanceForm {
public:
    bool StartTransition(TESImageSpaceModifier* apImod, float afStrengthStart, float afStrengthEnd, NiAVObject* apTarget);
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apImod, float afStrength, NiAVObject* apTarget);

    void* unk00;
    void* unk08;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int flags;
};

class BGSCameraShot {
public:
    NiAVObject* GetImagespaceTarget() const;

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    TESImageSpaceModifier* pImageSpaceMod;
};

class VATSCameraContext {
public:
    void StartCameraImagespaceMod();

    void* unk00;
    void* unk08;
    void* unk10;
    BGSCameraShot* pCameraShot;
    ImageSpaceModifierInstanceForm* pImageSpaceInstance;
};

// src: PC_PDB_2019 0x140feda10
void VATSCameraContext::StartCameraImagespaceMod()
{
    BGSCameraShot* shot = pCameraShot;
    if (shot) {
        struct ImodHolder { TESImageSpaceModifier* p; } imod = { shot->pImageSpaceMod };
        if (pImageSpaceInstance) {
            float fStart = DAT_143726a50;
            NiAVObject* pTarget = shot->GetImagespaceTarget();
            pImageSpaceInstance->StartTransition(imod.p, fStart, 1.0f, pTarget);
        } else {
            ImageSpaceModifierInstanceForm* inst = ImageSpaceModifierInstanceForm::Trigger(imod.p, 1.0f, shot->GetImagespaceTarget());
            pImageSpaceInstance = inst;
            if (inst) {
                inst->flags |= 1;
            }
        }
    }
}
}   // namespace f4m_140feda10

// @f4 0x140feda90
// VATSCameraContext::StartPlayback   vats.cpp:514
namespace f4m_140fedaa0 {
extern float DAT_143726b70;
extern float DAT_143726b58;
extern float DAT_143726b40;
extern float DAT_143726b28;

void UIUtils_PlayMenuSound(const char* name);
void BSTSmartPointerIntrusiveRefCount_Release(void* object);
void VATSCameraContext_ClearContext(void* self);

struct Created_140fedaa0
{
    char pad00[0x24];
    uint32_t flags;             // 0x24
};

Created_140fedaa0* ImageSpaceModifierInstanceRB_Trigger(float a, float b, float c, float d, float e, float* size, float f);

struct Handle_140fedaa0
{
    void* object;
    void Reset() { if (object) { void* p = object; object = 0; BSTSmartPointerIntrusiveRefCount_Release(p); } }
};
struct Menu_140fedaa0
{
    char pad00[0x28];
    Created_140fedaa0* created; // 0x28
    char pad30[8];
    Handle_140fedaa0 object38;  // 0x38
    Handle_140fedaa0 object40;  // 0x40
    char pad48[0x6c - 0x48];
    uint8_t flag6c;             // 0x6c
    char pad6d[0x89 - 0x6d];
    uint8_t flag89;             // 0x89

    void VATSCameraContext_StartPlayback();
};

void Menu_140fedaa0::VATSCameraContext_StartPlayback()
{
    if (flag89)
    {
        flag89 = 0;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }
    flag6c = 0;
    object38.Reset();
    object40.Reset();
    VATSCameraContext_ClearContext(this);
    float size[2] = { 0.5f, 0.5f };
    created = ImageSpaceModifierInstanceRB_Trigger(0.0f, DAT_143726b28, DAT_143726b40, DAT_143726b58, DAT_143726b70, size, 0.0f);
    if (created)
        created->flags |= 1;
}
}   // namespace f4m_140fedaa0

// @f4 0x140fedb50
// BSTEventSource<VATSEvents::ModeChange>::UnregisterSink   bstevent.h:166
namespace f4m_140fedb60 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_4(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fedb60

// @f4 0x140fedcf0
// BSTEventSource<VATSCommand>::UnregisterSink   bstevent.h:166
namespace f4m_140fedd00 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_2(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fedd00

// @f4 0x140feeaf0
// VATSCameraContext::UseNextCamera   vats.cpp:1222
namespace f4m_140feeb00 {
// src: PC_PDB_2019 0x140feeb00
// bool VATSCameraContext::UseNextCamera() (Game/AI/Combat/VATS.cpp): moves on to the camera shot after the current one
// in the camera list; marks the camera path finished when there is none.

// src: PC_PDB_2019 (BGSCameraShot, reduced)
class BGSCameraShot
{
public:
    void FreeCamera();
};

class BGSCameraPath;

// src: PC_PDB_2019 (VATSCameraContext, fields this function uses)
class VATSCameraContext
{
public:
    bool UseNextCamera();

    BGSCameraPath* pForceCameraPath;                  // 00
    BGSCameraPath* pCameraPath;                       // 08
    BSSimpleList<BGSCameraShot*>* pCameraList;        // 10
    BGSCameraShot* pCamera;                           // 18
    void* pImagespaceMod;                             // 20
    void* pTransitionImagespaceMod;                   // 28
    int eCameraAction;                                // 30
    void* spCameraCommand;                            // 38
    void* spPreviousCommand;                          // 40
    float fCameraTimer;                               // 48
    float fCameraMinTimer;                            // 4c
    float fDynamicCamCutTime;                         // 50
    float fDynamicCamShotTimer;                       // 54
    float fDynamicCamActionTime;                      // 58
    float fDynamicCamIntroTime;                       // 5c
    float fDynamicCamOutroTime;                       // 60
    float fNextHitFrameSec;                           // 64
    bool bAdvanceCameraShot;                          // 68
    bool bHasFollowCamera;                            // 69
    bool bHasHitCamera;                               // 6a
    bool bDynamicCameraTimes;                         // 6b
    bool bCalculateHitFrame;                          // 6c
    bool bForce1stPerson;                             // 6d
    bool bCameraPathFinished;                         // 6e
};

bool VATSCameraContext::UseNextCamera()
{
    BGSCameraShot* pCurrent = pCamera;
    BSSimpleList<BGSCameraShot*>* pNode = pCameraList;
    if (pCurrent) {
        for (; pNode; pNode = pNode->m_pkNext) {
            if (pNode->m_item == pCurrent) {
                pNode = pNode->m_pkNext;
                break;
            }
        }
    }
    BGSCameraShot* pNextCamera = pNode ? pNode->m_item : 0;
    if (pNextCamera) {
        if (pCurrent)
            pCurrent->FreeCamera();
        fCameraTimer = 0.0f;
        fCameraMinTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamActionTime = 0.0f;
        fDynamicCamIntroTime = 0.0f;
        fDynamicCamOutroTime = 0.0f;
        pCamera = pNextCamera;
    }
    bCameraPathFinished = pNextCamera == 0;
    return !bCameraPathFinished;
}
}   // namespace f4m_140feeb00

// @f4 0x142ab6250
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab6260 {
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
}   // namespace f4m_142ab6260

// @f4 0x142ab6280
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab6290 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab6290

// @f4 0x142ab6290
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142ab62a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ab62a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ab62a0

// @f4 0x142ab62e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab62f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab62f0

// @f4 0x142ab62f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142ab6300 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab6300

// @f4 0x142ab6300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab6310 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab6310

// @f4 0x142ab6310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab6320 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab6320

// @f4 0x142ab6320
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142ab6330 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab6330

// @f4 0x142ab6330
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab6340 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab6340

// @f4 0x142ab6340
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142ab6350 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142ab6350

// @f4 0x142ab6350
// VATSUtils::`dynamic initializer for 'CameraContext''   vats.cpp:1269
namespace f4m_142ab6360 {
extern bool DAT_145ad70d9;
extern bool DAT_145ad70bc;
extern void* DAT_145ad7088;
extern void* DAT_145ad7090;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142c4b1f0;
extern void* DAT_145ad7068;
extern uint64_t DAT_145ad70d0;
extern uint16_t DAT_145ad70d8;
extern float DAT_145ad70c0;
extern float DAT_145ad70c4;
extern float DAT_145ad70c8;
extern float DAT_145ad70cc;
extern __m128 DAT_142d59040;
extern __m128 DAT_145ad70a0;
extern void* DAT_145ad7070;
extern uint64_t DAT_145ad7098;
extern uint32_t DAT_145ad70b0;
extern float DAT_142c48d68;
extern float DAT_145ad70b4;
extern uint64_t DAT_145ad7058;
extern uint64_t DAT_145ad7060;
extern uint32_t DAT_145ad70b8;
extern bool DAT_145ad70be;
extern uint32_t DAT_145ad7080;
extern void* DAT_145ad7078;

void UIUtils_PlayMenuSound(const char* text);
void BSTSmartPointerIntrusiveRefCount_Release(void* object);
void BGSCameraShot_FreeCamera(void* object);
void ImageSpaceModifierInstance_Stop(void* object);
void VATSUtils_destroy_CameraContext();
void atexit_f(void (*callback)());

// Resets the VATS camera state: plays the camera-out sound if needed, releases the held objects and
// restores the default values, then registers the exit handler.
void VATSUtils_init_CameraContext()
{
    if (DAT_145ad70d9) {
        DAT_145ad70d9 = false;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }

    void* object = DAT_145ad7088;
    DAT_145ad70bc = false;
    if (object) {
        DAT_145ad7088 = 0;
        BSTSmartPointerIntrusiveRefCount_Release(object);
    }

    object = DAT_145ad7090;
    if (object) {
        DAT_145ad7090 = 0;
        BSTSmartPointerIntrusiveRefCount_Release(object);
    }

    void* camera = DAT_145ad7068;
    DAT_145ad70d0 = 0;
    DAT_145ad70d8 = 0;
    DAT_145ad70c0 = NiPoint3_ZERO;
    DAT_145ad70c4 = DAT_145c08da4;
    DAT_145ad70c8 = DAT_145c08da8;
    DAT_145ad70cc = DAT_142c4b1f0;
    if (camera) {
        BGSCameraShot_FreeCamera(camera);
    }

    DAT_145ad70a0 = DAT_142d59040;
    object = DAT_145ad7070;
    DAT_145ad7068 = 0;
    DAT_145ad7098 = 0;
    DAT_145ad70b0 = 0;
    DAT_145ad70b4 = DAT_142c48d68;
    DAT_145ad7058 = 0;
    DAT_145ad7060 = 0;
    DAT_145ad70b8 = 0;
    DAT_145ad70be = true;
    DAT_145ad7080 = 0;
    if (object) {
        ImageSpaceModifierInstance_Stop(object);
    }

    object = DAT_145ad7078;
    DAT_145ad7070 = 0;
    if (object) {
        ImageSpaceModifierInstance_Stop(object);
    }
    DAT_145ad7078 = 0;
    atexit_f(VATSUtils_destroy_CameraContext);
}
}   // namespace f4m_142ab6360

// @f4 0x142ab64a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab64b0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab64b0

// @f4 0x142ab64c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab64d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab64d0

// @f4 0x142ab64e0
// VATSUtils::`dynamic initializer for 'DeferredPathHelper''   vats.cpp:1271
namespace f4m_142ab64f0 {
void atexit_f(void (*)());
void VATSUtils_destroy_DeferredPathHelper();

void VATSUtils_init_DeferredPathHelper()
{
    atexit_f(VATSUtils_destroy_DeferredPathHelper);
}
}   // namespace f4m_142ab64f0

// @f4 0x142ab64f0
// VATSUtils::`dynamic initializer for 'DeferredPathLoc''   vats.cpp:1272
namespace f4m_142ab6500 {
extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern float VATSUtils_DeferredPathLoc;
extern float DAT_145ad70fc;
extern float DAT_145ad7100;

void VATSUtils_init_DeferredPathLoc()
{
    VATSUtils_DeferredPathLoc = NiPoint3_INFINITY_POINT3;
    DAT_145ad70fc = DAT_1438487e4;
    DAT_145ad7100 = DAT_1438487e8;
}
}   // namespace f4m_142ab6500

// @f4 0x142ab6530
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab6540 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab6540

// @f4 0x142ab6540
// `dynamic initializer for 'VATSFillCrit''   vats.cpp:202
namespace f4m_142ab6550 {
class BSFixedString;

extern BSFixedString VATSFillCrit_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_VATSFillCrit();

// src: The initializer's string literal supplies the name.
void InitializeVATSFillCritFixedString()
{
    BSFixedString_ctor(&VATSFillCrit_f, "VATSFillCrit");
    atexit_f(destroy_VATSFillCrit);
}
}   // namespace f4m_142ab6550

// @f4 0x142ab68d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab68e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab68e0

// @f4 0x142ab68f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab6900 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab6900

// @f4 0x142ab6910
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab6920 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab6920

// @f4 0x142ab6930
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab6940 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab6940

// @f4 0x142ab6950
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab6960 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab6960

// @f4 0x142ab7310
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab7320 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad7124;
extern float DAT_145ad7128;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad7124 = fBS2HkScaleSC_f;
    DAT_145ad7128 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab7320

// @f4 0x142ab7340
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab7350 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad7114;
extern float DAT_145ad7118;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad7114 = fHk2BSScaleSC;
    DAT_145ad7118 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab7350

// @f4 0x142be9170
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be9180 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be9180

// @f4 0x142be91d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be91e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be91e0

// @f4 0x142be91e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be91f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be91f0

// @f4 0x142be91f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be9200 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be9200

// @f4 0x142be9200
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be9210 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be9210

// @f4 0x142be9210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be9220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be9220

// @f4 0x142be9220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be9230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be9230

// @f4 0x142be9230
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142be9240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437b3070;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437b3070); }
}   // namespace f4m_142be9240

// @f4 0x142be9240
// VATSUtils::`dynamic atexit destructor for 'CameraContext''
namespace f4m_142be9250 {
extern unsigned char VATSUtils_CameraContext[];
extern unsigned char DAT_145ad70bc;
extern unsigned char DAT_145ad70d9;
extern void* DAT_145ad7088;
extern void* DAT_145ad7090;
void BSTSmartPointerIntrusiveRefCount_Release(void*);
void VATSCameraContext_ClearContext(void*);
void UIUtils_PlayMenuSound(const char*);

void VATSUtils_destroy_CameraContext()
{
    if (DAT_145ad70d9 != 0)
    {
        DAT_145ad70d9 = 0;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }
    DAT_145ad70bc = 0;
    if (DAT_145ad7088 != 0)
    {
        void* value = DAT_145ad7088;
        DAT_145ad7088 = 0;
        BSTSmartPointerIntrusiveRefCount_Release(value);
    }
    if (DAT_145ad7090 != 0)
    {
        void* value2 = DAT_145ad7090;
        DAT_145ad7090 = 0;
        BSTSmartPointerIntrusiveRefCount_Release(value2);
    }
    VATSCameraContext_ClearContext(VATSUtils_CameraContext);
    BSTSmartPointerIntrusiveRefCount_Release(DAT_145ad7090);
    BSTSmartPointerIntrusiveRefCount_Release(DAT_145ad7088);
}
}   // namespace f4m_142be9250

// @f4 0x142be92d0
// VATSUtils::`dynamic atexit destructor for 'DeferredPathHelper''
namespace f4m_142be92e0 {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_destructor(void* self, int flags);
extern "C" void* DAT_145ad70e8;
extern "C" void* VATSUtils_DeferredPathHelper;

struct RefCounted_142be92e0 {
    void** vtable;
    volatile long refCount;
};

struct RefCounted_142be92e0b {
    volatile long refCount;
};

typedef void (*DtorFn)(void*, int);

extern "C" void VATSUtils_destroy_DeferredPathHelper()
{
    RefCounted_142be92e0* a = static_cast<RefCounted_142be92e0*>(DAT_145ad70e8);
    if (a != nullptr) {
        if (_InterlockedDecrement(&a->refCount) == 0) {
            reinterpret_cast<DtorFn>(a->vtable[0])(a, 1);
        }
    }
    RefCounted_142be92e0b* b = static_cast<RefCounted_142be92e0b*>(VATSUtils_DeferredPathHelper);
    if (b != nullptr) {
        if (_InterlockedDecrement(&b->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(b, 1);
        }
    }
}
}   // namespace f4m_142be92e0

// @f4 0x142be9320
// `dynamic atexit destructor for 'VATSFillCrit''
namespace f4m_142be9330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSFillCrit_f;
void BSFixedString_dtor(void *object);

void destroy_VATSFillCrit() { BSFixedString_dtor(&VATSFillCrit_f); }
}   // namespace f4m_142be9330

// @f4 0x142be9af0
// ``anonymous namespace'::QModeChangeSource'::`2'::`dynamic atexit destructor for 'src''
namespace f4m_142be9b00 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad7168;
extern ElementArray DAT_145ad7150;
extern ElementArray DAT_145ad7138;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QModeChangeSource_2_destroy_src() {
    DestroyArray(&DAT_145ad7168);
    DestroyArray(&DAT_145ad7150);
    DestroyArray(&DAT_145ad7138);
}
}   // namespace f4m_142be9b00

// @f4 0x142be9be0
// ``anonymous namespace'::QVATSCommandSource'::`2'::`dynamic atexit destructor for 'src''
namespace f4m_142be9bf0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_3(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad71c8;
extern ElementArray DAT_145ad71b0;
extern ElementArray DAT_145ad7198;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_3(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QVATSCommandSource_2_destroy_src() {
    DestroyArray(&DAT_145ad71c8);
    DestroyArray(&DAT_145ad71b0);
    DestroyArray(&DAT_145ad7198);
}
}   // namespace f4m_142be9bf0
