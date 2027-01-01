#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "Actor.h"
#include <math.h>
#include "Setting.h"

// @f4 0x140267d60
// NVFlex::Initialize   nvflex.cpp:292
namespace f4m_140267d70 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

static __forceinline void *HeapAllocate(unsigned __int64 aSize) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Allocate(aSize, 0, false);
}

class BSThread {
public:
    enum StackSize { kStackSize16K = 0x4000 };
    bool Initialize(StackSize aeStackSize, const char *apName);
    void SetThreadPriority(int aiPriority);
};

extern "C" int flexInit(int version, void (*errorFunc)(int, const char *, const char *, int), int deviceIndex);
extern void NVFlex_errorCallback(int, const char *, const char *, int);
extern const char DAT_142c67ab0[];

namespace NVFlex {
class DebrisInstanceManager;
template <class T> class SingletonSDMOpShared {
public:
    static T *Create();
};

class Simulation {
public:
    static void *operator new(size_t aSize) { return HeapAllocate(aSize); }
    static void operator delete(void *) {}
    Simulation();
    char data[0x748];
};

class FlexThread : public BSThread {
public:
    static void *operator new(size_t aSize) { return HeapAllocate(aSize); }
    static void operator delete(void *) {}
    FlexThread();
    char data[0x68];
};

void InitDebris();
void Initialize();
}

struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern bool DAT_1436de368;
extern bool NVFlex_disabled;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *DAT_1458e1160;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140267d70
void Initialize() {
    if (DAT_1436de368 == true) {
        EnterCriticalSection(NVFlex_critSec);
        int result = flexInit(90, NVFlex_errorCallback, -1);
        if (result) {
            printf(DAT_142c67ab0, result);
            NVFlex_disabled = true;
        } else {
            if (!DAT_1458e1160)
                DAT_1458e1160 = SingletonSDMOpShared<DebrisInstanceManager>::Create();
            NVFlex_disabled = false;
            Simulation *pSimulation = new Simulation();
            uint32_t uiCapacity = NVFlex_sims.allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&NVFlex_sims.allocator);
            uint32_t index = NVFlex_sims.base.AddUninitialized(functor, uiCapacity, sizeof(Simulation *));
            new (static_cast<Simulation **>(NVFlex_sims.allocator.data) + index) Simulation *(pSimulation);
            InitDebris();
            NVFlex_flexThread = new FlexThread();
            NVFlex_flexThread->Initialize(BSThread::kStackSize16K, 0);
            NVFlex_flexThread->SetThreadPriority(0);
        }
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace f4m_140267d70

// @f4 0x140267f20
// NVFlex::Shutdown   nvflex.cpp:323
namespace f4m_140267f30 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void *, long, long *);
extern "C" void flexShutdown();

class FlexSimulation {
public:
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    ~FlexSimulation();
};

namespace NVFlex {
class DebrisInstanceManager {
public:
    virtual ~DebrisInstanceManager();
    virtual void DeleteThis();
    long refCount;
};

class FlexThread {
public:
    virtual ~FlexThread();
    char threadState[0x48];
    bool bShutdown;
    char threadState2[0x7];
    void *hSemaphore;
};

void ShutdownDebris();
void Shutdown();
}

struct IteratorBase {
    ~IteratorBase() {}
};
struct SimulationIterator : IteratorBase {
    FlexSimulation **current;
    explicit SimulationIterator(FlexSimulation **p) : current(p) {}
    FlexSimulation *&operator*() const { return *current; }
    SimulationIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const SimulationIterator &other) const { return current != other.current; }
};
struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SimulationIterator begin() {
        FlexSimulation **first;
        if (!base.size)
            first = 0;
        else
            first = static_cast<FlexSimulation **>(allocator.data);
        return SimulationIterator(first);
    }
    SimulationIterator end() {
        FlexSimulation **last;
        if (!base.size)
            last = 0;
        else
            last = static_cast<FlexSimulation **>(allocator.data) + base.size;
        return SimulationIterator(last);
    }
};

extern bool DAT_1436de368;
extern bool NVFlex_disabled;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *DAT_1458e1160;
extern NVFlex::DebrisInstanceManager *NVFlex_SingletonSDMOpShared_s_instance;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140267f30
void Shutdown() {
    if (DAT_1436de368 && !NVFlex_disabled) {
        EnterCriticalSection(NVFlex_critSec);
        NVFlex_flexThread->bShutdown = true;
        ReleaseSemaphore(NVFlex_flexThread->hSemaphore, 1, 0);
        delete NVFlex_flexThread;
        NVFlex_flexThread = 0;
        ShutdownDebris();
        for (FlexSimulation *pSimulation : NVFlex_sims)
            delete pSimulation;
        flexShutdown();
        if (DAT_1458e1160) {
            DebrisInstanceManager *pInstance = NVFlex_SingletonSDMOpShared_s_instance;
            if (pInstance == DAT_1458e1160 && pInstance) {
                NVFlex_SingletonSDMOpShared_s_instance = 0;
                if (!_InterlockedDecrement(&pInstance->refCount))
                    pInstance->DeleteThis();
            }
            DAT_1458e1160 = 0;
        }
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace f4m_140267f30

// @f4 0x140268420
// NVFlex::SpawnDebrisFromImpact   nvflex.cpp:664
namespace f4m_140268430 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class TESObjectCELL;

class NiPoint3 {
public:
    NiPoint3() {}
    __forceinline NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140268430Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool NVFlex_screenShot;
extern bool DAT_1436de368;
extern bool NVFlex_disabled;
extern unsigned char NVFlex_spawnCritSec[];
extern const char DAT_142c4bb83[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
void* NVFlex_Timer_ctor(void*, const char*);
void* NVFlex_Timer_dtor(void*);

namespace NVFlex {
void TestScreenShot(const char* nifName, const BSFixedString& matName, const char* collideeName, bool takeShot);

// A queued debris impact.
class ImpactEntry {
public:
    ImpactEntry() {}
    __forceinline ImpactEntry(const ImpactEntry& o)
        : cell(o.cell), force(o.force), decalSize(o.decalSize), nifName(o.nifName), matName(o.matName),
          collideeName(o.collideeName), hitLoc(o.hitLoc), n(o.n) {}

    TESObjectCELL* cell;
    float force;
    float decalSize;
    const char* nifName;
    BSFixedString matName;
    const char* collideeName;
    NiPoint3 hitLoc;
    NiPoint3 n;
};

struct ImpactArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
}

extern NVFlex::ImpactArray NVFlex_debrisEvents;

namespace NVFlex {
// src: PC_PDB_2019 0x140268430
void SpawnDebrisFromImpact(TESObjectCELL* cell, const char* collideeName, float force, float decalSize, const char* nifName, const BSFixedString& matName, const NiPoint3& hitLoc, const NiPoint3& n)
{
    unsigned char t[32];
    NVFlex_Timer_ctor(t, "NVFlex::SpawnDebrisFromImpact");
    if (!collideeName)
        collideeName = DAT_142c4bb83;
    if (!nifName)
        nifName = DAT_142c4bb83;
    if (NVFlex_screenShot)
        TestScreenShot(nifName, matName, collideeName, NVFlex_screenShot);
    if (DAT_1436de368 && !NVFlex_disabled) {
        if (!NVFlex_screenShot)
            TestScreenShot(nifName, matName, collideeName, false);
        ImpactEntry e;
        e.cell = cell;
        e.force = force;
        e.decalSize = decalSize;
        e.nifName = nifName;
        e.matName = matName;
        e.collideeName = collideeName;
        e.hitLoc.x = hitLoc.x;
        e.hitLoc.y = hitLoc.y;
        e.hitLoc.z = hitLoc.z;
        e.n.x = n.x;
        e.n.y = n.y;
        e.n.z = n.z;
        EnterCriticalSection(NVFlex_spawnCritSec);
        uint32_t capacity = NVFlex_debrisEvents.allocator.capacity;
        Unknown140268430Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &NVFlex_debrisEvents.allocator;
        uint32_t index = NVFlex_debrisEvents.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(ImpactEntry));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (static_cast<ImpactEntry*>(NVFlex_debrisEvents.allocator.data) + index) ImpactEntry(e);
        LeaveCriticalSection(NVFlex_spawnCritSec);
    }
    NVFlex_Timer_dtor(t);
}
}
}   // namespace f4m_140268430

// @f4 0x140268670
// NVFlex::SpawnDebrisFromCreature   nvflex.cpp:700
namespace f4m_140268680 {
// Spawns flex debris from a creature hit by a weapon whose projectile the creature's template accepts.
// src: PC_PDB_2019 0x140268680

struct CriticalSectionStandIn;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSectionStandIn* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSectionStandIn* section);

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
};

struct BSIntrusiveRefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

struct BGSEquipIndex {
    uint32_t uiIndex;
};
struct TESObjectWEAP;
struct TESAmmo;

struct BGSProjectile {
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint8_t baseData[0xb0];
    float speed;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    BSIntrusiveRefCountedObject* instanceData;

    ~BGSObjectInstance()
    {
        BSIntrusiveRefCountedObject* pData = instanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            pData->DeleteThis(1);
    }
};

struct ProjectileLaunchData {
    NiPoint3 origin;
    NiPoint3 contactNormal;
    BGSProjectile* pProjectileBase;
    Actor* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstance fromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex equipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    void* pWorldSpace;
    TESObjectCELL* pParentCell;
    void* pSpell;
    void* pTargetRef;
    void* pIgnoreRef;
    float fPower;
    float fScale;
    uint32_t uiCastingSource;
    uint32_t uiAreaOfEffect;
    void* pEnchantItem;
    void* pPoison;

    ProjectileLaunchData();
};


struct CreatureTemplate {
    uint64_t templateKey;
    void* debrisSource;
    uint8_t templateData[0x0c];
    uint32_t projectileFormID;
};

struct DebrisSpawn {
    TESObjectCELL* cell;
    void* debrisSource;
    NiPoint3 position;
    NiPoint3 velocity;
};

struct DebrisSpawnArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern bool DAT_1436de368;
extern bool NVFlex_disabled;
extern DebrisSpawnArray NVFlex_creatureEvents;
extern CriticalSectionStandIn NVFlex_spawnCritSec;

void ProjectileLaunchData_ctor(ProjectileLaunchData* launchData);
CreatureTemplate* NVFlex_GetCreatureTemplate(const char* className);
BGSProjectile* TESObjectWEAP_GetProjectile(TESObjectWEAP* weapon, TESAmmo* ammo, BSIntrusiveRefCountedObject* instanceData);
const char* Actor_GetClassFullName(Actor* actor);
TESAmmo* Actor_GetCurrentAmmo(Actor* actor, BGSEquipIndex equipIndex);
bool Projectile_SetOriginAndDirection(ProjectileLaunchData& launchData);
void BGSObjectInstance_op_assign(BGSObjectInstance* target, const BGSObjectInstance& source);

inline ProjectileLaunchData::ProjectileLaunchData()
{
    ProjectileLaunchData_ctor(this);
}

void NVFlex_SpawnDebrisFromCreature(const BGSObjectInstance& weapon, Actor& actor, BGSEquipIndex equipIndex)
{
    if (!DAT_1436de368 || NVFlex_disabled)
        return;
    CreatureTemplate* pTemplate = NVFlex_GetCreatureTemplate(Actor_GetClassFullName(&actor));
    if (!pTemplate)
        return;
    TESAmmo* pAmmo = Actor_GetCurrentAmmo(&actor, equipIndex);
    BGSProjectile* pProjectile = TESObjectWEAP_GetProjectile(weapon.object, pAmmo, weapon.instanceData);
    if (pTemplate->projectileFormID && pProjectile->formID != pTemplate->projectileFormID)
        return;

    ProjectileLaunchData launchData;
    launchData.pProjectileBase = pProjectile;
    launchData.pShooter = &actor;
    launchData.pShooterCombatController = actor.pCombatController;
    BGSObjectInstance_op_assign(&launchData.fromWeapon, weapon);
    launchData.pFromAmmo = pAmmo;
    launchData.equipIndex = equipIndex;
    launchData.pParentCell = actor.pParentCell;
    launchData.pIgnoreRef = 0;
    if (Projectile_SetOriginAndDirection(launchData)) {
        const float fPitch = -launchData.fXAngle;
        const float fSpeed = pProjectile->speed;
        const float fHorizontal = cosf(fPitch) * fSpeed;
        const NiPoint3 kVelocity(sinf(launchData.fZAngle) * fHorizontal, cosf(launchData.fZAngle) * fHorizontal, sinf(fPitch) * fSpeed);
        DebrisSpawn e = { launchData.pParentCell, pTemplate->debrisSource, launchData.origin, kVelocity };
        EnterCriticalSection(&NVFlex_spawnCritSec);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&NVFlex_creatureEvents.allocator);
        const uint32_t uiIndex = NVFlex_creatureEvents.base.AddUninitialized(functor, NVFlex_creatureEvents.allocator.capacity, sizeof(DebrisSpawn));
        if (uiIndex != 0xffffffff) {
            DebrisSpawn* pSlot = static_cast<DebrisSpawn*>(NVFlex_creatureEvents.allocator.data) + uiIndex;
            if (pSlot)
                new (pSlot) DebrisSpawn(e);
        }
        LeaveCriticalSection(&NVFlex_spawnCritSec);
    }
}
}   // namespace f4m_140268680

// @f4 0x140268940
// NVFlex::SpawnExplosion   nvflex.cpp:760
namespace f4m_140268950 {
class TESObjectCELL;

class NiPoint3 {
public:
    NiPoint3() {}
    __forceinline NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140268950Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool DAT_1436de368;
extern bool NVFlex_disabled;
extern unsigned char NVFlex_spawnCritSec[];
extern const char DAT_142c67b98[]; // "Non Weapon"
extern const char DAT_142c67b88[]; // "Power Armor"
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

class TESForm {
public:
    virtual ~TESForm();
    char formFields[0xc];
    unsigned formID;
};

class TESFullName {
public:
    const char* GetFullName() const throw() {
        struct Methods {
            void* baseMethods[8];
            const char* (*getFullName)(const TESFullName*);
        };
        const char* name = (*reinterpret_cast<Methods* const*>(this))->getFullName(this);
        return name;
    }
    void* vtable;
};

class TESObjectWEAP {
public:
    char weaponFields[0x68];
    TESFullName fullName;
};

class BGSExplosion : public TESForm {
public:
    char explosionFields[0x11c - sizeof(TESForm)];
    float force;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() throw() {
        TBO_InstanceData* p = instanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

namespace NVFlex {
// A queued explosion.
class SpawnExplosionEvent {
public:
    SpawnExplosionEvent() {}
    __forceinline SpawnExplosionEvent(const SpawnExplosionEvent& o)
        : cell(o.cell), name(o.name), position(o.position), radius(o.radius), force(o.force), bias(o.bias),
          lifetime(o.lifetime) {}

    TESObjectCELL* cell;
    const char* name;
    NiPoint3 position;
    float radius;
    float force;
    float bias;
    float lifetime;
};

struct ExplosionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
}

extern NVFlex::ExplosionArray NVFlex_explosionEvents;

namespace NVFlex {
// src: PC_PDB_2019 0x140268950
void SpawnExplosion(TESObjectCELL* cell, BGSExplosion* expBase, BGSObjectInstanceT<TESObjectWEAP> weapInst, const NiPoint3& position, float radius, float bias, float lifetime)
{
    if (!DAT_1436de368 || NVFlex_disabled)
        return;
    float force = expBase->force;
    if (!(force > 0.0f))
        return;
    {
        {
            const char* name;
            if (weapInst.object)
                name = weapInst.object->fullName.GetFullName();
            else if (expBase->formID == 0x49193 || expBase->formID == 0x84284)
                name = DAT_142c67b88;
            else
                name = DAT_142c67b98;
            SpawnExplosionEvent e;
            e.cell = cell;
            e.name = name;
            e.position = position;
            e.radius = radius;
            e.force = force;
            e.bias = bias;
            e.lifetime = lifetime;
            EnterCriticalSection(NVFlex_spawnCritSec);
            uint32_t capacity = NVFlex_explosionEvents.allocator.capacity;
            Unknown140268950Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &NVFlex_explosionEvents.allocator;
            uint32_t index = NVFlex_explosionEvents.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(SpawnExplosionEvent));
            if (index != 0xffffffff)
                new (static_cast<SpawnExplosionEvent*>(NVFlex_explosionEvents.allocator.data) + index) SpawnExplosionEvent(e);
            LeaveCriticalSection(NVFlex_spawnCritSec);
        }
    }
}
}
}   // namespace f4m_140268950

// @f4 0x1402692e0
// NVFlex::ProcessCreatureEvents   nvflex.cpp:435
namespace f4m_1402692f0 {
class NiPoint3;
class TESObjectCELL;
extern struct CreatureTemplate *NVFlex_GetCreatureTemplate(char const *creatureName);
extern int BSRandom_Int(int aMin, int aMax);
extern void NVFlex_Simulation_beginAddDebris(void *self, class TESObjectCELL *cell);
extern struct DebrisTemplate *NVFlex_GetDebrisFromType(int type);
extern class NiPoint3 NVFlex_NiPoint3Neg10To10(class NiPoint3 const &offset);
extern float BSRandom_Float(float aMin, float aMax);
extern class NiPoint3 NVFlex_NiPoint3Neg1To1(class NiPoint3 const &base, float offset);
extern bool NVFlex_Simulation_addRigid(void *self, class TESObjectCELL *cell,
                          class NiPoint3 const &pos, class NiPoint3 const &vel,
                          class NiPoint3 const &__formal, void *debris);
extern void NVFlex_Simulation_endAddDebris(void *self, class TESObjectCELL *cell);
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct CreatureTemplate {
  float minSpeed, maxSpeed, spreadMin, spreadMax;
  int minCount, maxCount, type;
};
struct DebrisTemplate {
  char properties[28];
  float spread;
};
struct CreatureEvent {
  TESObjectCELL *cell;
  const char *name;
  NiPoint3 pos, vel;
};
template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() { return iterator(size == 0 ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(size == 0 ? 0 : static_cast<T *>(data) + size);
  }
};
extern BSTArray<CreatureEvent> NVFlex_creatureEvents;
extern void **NVFlex_sims;
namespace NVFlex {
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *) throw();
  ~Timer() throw();
  char state[24];
};
// src: PC_PDB_2019 0x1402692f0
void ProcessCreatureEvents() {
  Timer<timer::CPU> t("NVFlex::ProcessCreatureEvents");
  for (auto event : NVFlex_creatureEvents) {
    CreatureTemplate *creature = NVFlex_GetCreatureTemplate(event.name);
    if (!creature)
      return;
    NiPoint3 origin = event.pos;
    int count = BSRandom_Int(creature->minCount, creature->maxCount);
    NVFlex_Simulation_beginAddDebris(*NVFlex_sims, event.cell);
    for (int i = 0; i < count; ++i) {
      DebrisTemplate *debris = NVFlex_GetDebrisFromType(creature->type);
      if (debris) {
        NiPoint3 pos = NVFlex_NiPoint3Neg10To10(origin);
        NiPoint3 vel = NVFlex_NiPoint3Neg1To1(
            event.vel * BSRandom_Float(creature->minSpeed, creature->maxSpeed),
            debris->spread);
        if (!NVFlex_Simulation_addRigid(*NVFlex_sims, event.cell, pos, vel, vel, debris))
          break;
      }
    }
    NVFlex_Simulation_endAddDebris(*NVFlex_sims, event.cell);
  }
  if (NVFlex_creatureEvents.data)
    NVFlex_creatureEvents.size = 0;
}
} // namespace NVFlex
}   // namespace f4m_1402692f0

// @f4 0x1429bd900
// `dynamic initializer for 'bNVFlexEnable''   nvflex.cpp:156
namespace f4m_1429bd910 {
// src: PC_PDB_2019 0x1429bd910: bNVFlexEnable. One definition, two functions: its dynamic initializer 0x1429bd910 and its atexit
// destructor 0x142b60e80.
SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);
}   // namespace f4m_1429bd910

// @f4 0x142b60e70
// `dynamic atexit destructor for 'bNVFlexEnable''
namespace f4m_142b60e80 {
// src: PC_PDB_2019 0x1429bd910: bNVFlexEnable. One definition, two functions: its dynamic initializer 0x1429bd910 and its atexit
// destructor 0x142b60e80.
SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);
}   // namespace f4m_142b60e80
