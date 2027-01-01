#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x140d20490
// ChainExplosion::Initialize   chainexplosion.cpp:108
namespace f4m_140d204a0 {
extern void* DAT_145a6ad70;
void Explosion_Manager_Add(void*, void*);

void ChainExplosion_Initialize(void* apArg1)
{
    Explosion_Manager_Add(DAT_145a6ad70, apArg1);
}
}   // namespace f4m_140d204a0

// @f4 0x140d20760
// ChainExplosion::LoadGame   chainexplosion.cpp:428
namespace f4m_140d20770 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;
class Projectile;
class BGSProjectile;
class MagicItem;
class TESObjectWEAP;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
    bool SetSize(uint32_t auiSize);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;

// src: PC_PDB_2019
class Explosion
{
public:
    virtual ~Explosion();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad008[0x600 - 0x008];
};

struct BeamProjectileImpactEvent;

// src: PC_PDB_2019
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
struct BGSObjectInstanceT
{
    T* pObject;                 // 00
    void* spInstanceData;       // 08
};

// src: PC_PDB_2019
namespace MagicSystem
{
    enum CastingSource
    {
        CS_LEFT_HAND = 0,
    };
}

// src: PC_PDB_2019
class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent>
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPoint3 NextProjectileOrigin;                                  // 608
    BSTArray<ActorHandle, BSTArrayHeapAllocator> hPastTargetsA;     // 618
    ActorHandle hCurrentTarget;                                     // 630
    ProjectileHandle hProjectile;                                   // 634
    BGSProjectile* pOriginalProjectileBase;                         // 638
    MagicItem* pSpell;                                              // 640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;                 // 648
    MagicSystem::CastingSource eCastingSource;                      // 658
    float fTimer;                                                   // 65c
    float fEffectiveness;                                           // 660
    float fProjectilePower;                                         // 664
    bool bWaiting;                                                  // 668
};

// src: PC_PDB_2019 0x140d20770
void ChainExplosion::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5d);
    Explosion::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fEffectiveness, sizeof(fEffectiveness), sizeof(fEffectiveness));
    apLoadGameBuffer->LoadDataEndian(&fTimer, sizeof(fTimer), sizeof(fTimer));
    apLoadGameBuffer->LoadDataEndian(&bWaiting, sizeof(bWaiting), sizeof(bWaiting));
    apLoadGameBuffer->LoadDataEndian(&fProjectilePower, sizeof(fProjectilePower), sizeof(fProjectilePower));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
    apLoadGameBuffer->LoadFormID(hProjectile);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    BSTArray<ActorHandle, BSTArrayHeapAllocator>& targets = hPastTargetsA;
    targets.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        apLoadGameBuffer->LoadFormID(targets[i]);
    scope.Restore();
}
}   // namespace f4m_140d20770

// @f4 0x140d20890
// ChainExplosion::InitLoadGame   chainexplosion.cpp:446
namespace f4m_140d208a0 {
void Explosion_InitLoadGame();

void ChainExplosion_InitLoadGame(void)
{
    Explosion_InitLoadGame();
    return;
}
}   // namespace f4m_140d208a0

// @f4 0x140d208a0
// ChainExplosion::FinishLoadGame   chainexplosion.cpp:453
namespace f4m_140d208b0 {
void Explosion_FinishLoadGame();

void ChainExplosion_FinishLoadGame(void)
{
    Explosion_FinishLoadGame();
    return;
}
}   // namespace f4m_140d208b0

// @f4 0x140d208b0
// ChainExplosion::Revert   chainexplosion.cpp:460
namespace f4m_140d208c0 {
extern unsigned tls_index;  // _tls_index  // src: PDB 1.10.155
extern unsigned BSUntypedPointerHandle_hNull;  // BSUntypedPointerHandle<21,5>::hNull.iBits  // src: PDB 1.10.155

// Thread-local marker at .tls + 0x9c0: the load state of the form being reverted.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

class BGSLoadFormBuffer;

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>: the actors this explosion already hit.
// src: PDB 1.10.155
struct PastTargetArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10

    void Deallocate() { allocator.Deallocate(); }
};

// ChainExplosion, virtual function slot 21.  // src: RTTI
struct ChainExplosion
{
    char pad_0000[0x618];                  // Explosion base object
    PastTargetArray hPastTargetsA;         // 0x618
    unsigned int hCurrentTarget;           // 0x630
    unsigned int hProjectile;              // 0x634
    char pad_0638[0x65c - 0x638];
    float fTimer;                          // 0x65c
    float fEffectiveness;                  // 0x660
    float fProjectilePower;                // 0x664
    bool bWaiting;                         // 0x668

    void Revert(BGSLoadFormBuffer* apLoadGameBuffer);  // ChainExplosion::Revert  // src: PDB 1.10.155
};

// Remembers the thread-local revert marker and sets the new one.  // src: reasoned
struct RevertState
{
    int saved;

    RevertState(int aState) : saved(etMemContextS) { etMemContextS = aState; }
};

void Explosion_Revert(ChainExplosion* apThis, BGSLoadFormBuffer* apLoadGameBuffer);  // Explosion::Revert  // src: PDB 1.10.155

// ChainExplosion::Revert  // src: PDB 1.10.155
void ChainExplosion::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    PastTargetArray* pTargets = &hPastTargetsA;
    RevertState state(0x5d);

    Explosion_Revert(this, apLoadGameBuffer);

    if (pTargets->allocator.data != nullptr)
    {
        pTargets->Deallocate();
        pTargets->base.size = 0;
    }

    unsigned int& rTarget = hCurrentTarget;
    unsigned int& rProjectile = hProjectile;
    rTarget = BSUntypedPointerHandle_hNull;
    rProjectile = BSUntypedPointerHandle_hNull;
    fTimer = 0.0f;
    fEffectiveness = 1.0f;
    fProjectilePower = 1.0f;
    bWaiting = false;

    etMemContextS = state.saved;
}
}   // namespace f4m_140d208c0

// @f4 0x140d20aa0
// ChainExplosion::FindTargets   chainexplosion.cpp:475
namespace f4m_140d20ab0 {
class ChainExplosion;

// src: RTTI (slot 200 of ChainExplosion's vtable); the function's name is not known. It does nothing (an empty virtual function).
void ChainExplosion_FindTargets(ChainExplosion* object)
{
}
}   // namespace f4m_140d20ab0

// @f4 0x140d20e40
// ChainExplosion::SetCurrentTarget   chainexplosion.cpp:402
namespace f4m_140d20e50 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

// One reference the tracker follows.  src: reasoned name
struct ObjectReference {
    uint8_t unk00[0x28];
    uint32_t handleBits;
};

extern uint32_t BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, ObjectReference* reference);

// Remembers the references it is handed, one handle each.  src: reasoned name
class ReferenceTracker {
public:
    uint8_t unk0000[0x618];   // 0x000, fields this function does not touch
    HandleArray handles;      // 0x618
    uint32_t currentHandle;   // 0x630
};

void ChainExplosion_SetCurrentTarget(ReferenceTracker* tracker, ObjectReference* reference)
{
    uint32_t handle;
    if (reference != 0 && (reference->handleBits & 0x3FF) == 0)
        handle = BSUntypedPointerHandle_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_CreateHandle(&resolved, reference);
        handle = resolved;
    }

    tracker->currentHandle = handle;
    if (handle != BSUntypedPointerHandle_hNull)
    {
        HandleArray* array = &tracker->handles;
        HeapAllocatorFunctor allocator(array);
        uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(array->data) + index;
            if (slot)
                *slot = tracker->currentHandle;
        }
    }
}
}   // namespace f4m_140d20e50

// @f4 0x140d21810
// ConcreteExplosionFactory<ChainExplosion,1>::~ConcreteExplosionFactory<ChainExplosion,1>   explosion.h:118
namespace f4m_140d21820 {
uint64_t IExplosionFactory_UnregisterFactory(uint8_t);
uint64_t IExplosionFactory_dtor(uint64_t);

extern unsigned char DAT_142d3afc0[];

uint64_t ConcreteExplosionFactory_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d3afc0);
    IExplosionFactory_UnregisterFactory(1);
    return IExplosionFactory_dtor(arg1);
}
}   // namespace f4m_140d21820

// @f4 0x140d21940
// ConcreteExplosionFactory<ChainExplosion,1>::`scalar deleting destructor'
namespace f4m_140d21950 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3afc0[];
extern unsigned char DAT_1438cc980[];
void* IExplosionFactory_dtor(void*);
void* IExplosionFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteExplosionFactory_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3afc0;
    IExplosionFactory_UnregisterFactory(1, apArg2);
    IExplosionFactory_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d21950

// @f4 0x140d21a00
// ChainExplosion::`scalar deleting destructor'
namespace f4m_140d21a10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ChainExplosion_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* ChainExplosion_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ChainExplosion_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140d21a10

// @f4 0x140d21b60
// ConcreteExplosionFactory<ChainExplosion,1>::Create   explosion.h:126
namespace f4m_140d21b70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void ChainExplosion_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteExplosionFactory_Create(void*, void* object)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 1648, 16, true);
    if (result != 0) {
        ChainExplosion_ctor(result, object);
    }
}
}   // namespace f4m_140d21b70

// @f4 0x142a9ed30
// `anonymous namespace'::`dynamic initializer for 'sDefaultChainExplosionFactory''   chainexplosion.cpp:49
namespace f4m_142a9ed40 {
extern unsigned char sDefaultChainExplosionFactory_f[];
void IExplosionFactory_RegisterFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sDefaultChainExplosionFactory();

void init_sDefaultChainExplosionFactory()
{
    IExplosionFactory_RegisterFactory(1, sDefaultChainExplosionFactory_f);
    atexit_f(destroy_sDefaultChainExplosionFactory);
}
}   // namespace f4m_142a9ed40

// @f4 0x142bd94d0
// `anonymous namespace'::`dynamic atexit destructor for 'sDefaultChainExplosionFactory''
namespace f4m_142bd94e0 {
extern unsigned char DAT_142d3afc0[];
extern void* sDefaultChainExplosionFactory_f;
void IExplosionFactory_dtor(void*);
void IExplosionFactory_UnregisterFactory(unsigned char);

void destroy_sDefaultChainExplosionFactory()
{
    sDefaultChainExplosionFactory_f = DAT_142d3afc0;
    IExplosionFactory_UnregisterFactory(1);
    IExplosionFactory_dtor(&sDefaultChainExplosionFactory_f);
}
}   // namespace f4m_142bd94e0
