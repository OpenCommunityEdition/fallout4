#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <atomic>

// @f4 0x140267cc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140267cd0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140267cd0

// @f4 0x140267d10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140267d20 {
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
}   // namespace f4m_140267d20

// @f4 0x140268090
// NVFlex::IsEnabled   nvflex.cpp:351
namespace f4m_1402680a0 {
extern uint8_t DAT_1436de368;
extern uint8_t NVFlex_disabled;

bool NVFlex_IsEnabled()
{
    if (DAT_1436de368 != 0) {
        if (NVFlex_disabled == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1402680a0

// @f4 0x1402681a0
// NVFlex::EndFrame   nvflex.cpp:553
namespace f4m_1402681b0 {
struct CriticalSection_FUN_1402681b0;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection_FUN_1402681b0* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection_FUN_1402681b0* cs);

struct Scope_FUN_1402681b0 {
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Worker_FUN_1402681b0 {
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
    uint8_t unk50;
    uint8_t busy;
    uint16_t unk52;
    uint32_t unk54;
    void* unk58;
    void* handle;
};

extern uint8_t DAT_1436de368;
extern uint8_t NVFlex_disabled;
extern Worker_FUN_1402681b0* NVFlex_flexThread;
extern float NVFlex_frameDt;
extern void** NVFlex_sims;
extern CriticalSection_FUN_1402681b0 NVFlex_critSec;
extern CriticalSection_FUN_1402681b0 NVFlex_spawnCritSec;

void NVFlex_Timer_ctor(Scope_FUN_1402681b0* scope, const char* name);
void NVFlex_Timer_dtor(Scope_FUN_1402681b0* scope);
void NVFlex_Simulation_finalize(void* target, float value);
void NVFlex_ProcessDebrisEvents();
void NVFlex_ProcessExplosionEvents();
void NVFlex_ProcessCreatureEvents();

void NVFlex_EndFrame() {
    if (DAT_1436de368 && !NVFlex_disabled) {
        Scope_FUN_1402681b0 scope;
        NVFlex_Timer_ctor(&scope, "NVFlex::EndFrame");
        if (NVFlex_flexThread->busy) {
            WaitForSingleObject(NVFlex_flexThread->handle, 0xffffffff);
            NVFlex_flexThread->busy = 0;
            EnterCriticalSection(&NVFlex_critSec);
            NVFlex_Simulation_finalize(*NVFlex_sims, NVFlex_frameDt);
            EnterCriticalSection(&NVFlex_spawnCritSec);
            NVFlex_ProcessDebrisEvents();
            NVFlex_ProcessExplosionEvents();
            NVFlex_ProcessCreatureEvents();
            LeaveCriticalSection(&NVFlex_spawnCritSec);
            LeaveCriticalSection(&NVFlex_critSec);
        }
        NVFlex_Timer_dtor(&scope);
    }
}
}   // namespace f4m_1402681b0

// @f4 0x140268270
// NVFlex::Reset   nvflex.cpp:635
namespace f4m_140268280 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

class MemoryManager {
public:
    void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    void Deallocate(void *apMem, bool abAlignmentRequired) throw();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();

static __forceinline MemoryManager *GetMemoryManager() throw() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

class FlexSimulation {
public:
    static void *operator new(size_t aSize) throw() { return GetMemoryManager()->Allocate(aSize, 0, false); }
    static void operator delete(void *apMem) throw() { GetMemoryManager()->Deallocate(apMem, false); }
    ~FlexSimulation() throw();
};

class BSThread;

namespace NVFlex {
class DebrisInstanceManager {
public:
    void Reset() throw();
};

class Simulation : public FlexSimulation {
public:
    Simulation() throw();
    char data[0x748];
};

class FlexThread;

void InitDebris() throw();
void ShutdownDebris() throw();
void Initialize() throw();
}

struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline void Add(FlexSimulation *const &p) throw() {
        uint32_t uiCapacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, uiCapacity, sizeof(FlexSimulation *));
        new (static_cast<FlexSimulation **>(allocator.data) + index) FlexSimulation *(p);
    }
};

extern bool DAT_1436de368;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *DAT_1458e1160;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140268280
void Reset() {
    if (DAT_1436de368 == true) {
        if (!NVFlex_flexThread) {
            Initialize();
            return;
        }
        EnterCriticalSection(NVFlex_critSec);
        FlexSimulation **it = NVFlex_sims.base.size == 0 ? 0 : static_cast<FlexSimulation **>(NVFlex_sims.allocator.data);
        FlexSimulation **end = NVFlex_sims.base.size == 0 ? 0 : static_cast<FlexSimulation **>(NVFlex_sims.allocator.data) + NVFlex_sims.base.size;
        for (; it != end; ++it)
            delete *it;
        if (NVFlex_sims.allocator.data) {
            NVFlex_sims.allocator.Deallocate();
            NVFlex_sims.base.size = 0;
        }
        Simulation *pSimulation = new Simulation();
        NVFlex_sims.Add(pSimulation);
        ShutdownDebris();
        DAT_1458e1160->Reset();
        InitDebris();
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace f4m_140268280

// @f4 0x140268b30
// NVFlex::ToggleRecording   nvflex.cpp:834
namespace f4m_140268b40 {
struct FlexSolver;

extern "C" {
    void flexSnapshot(FlexSolver* solver, const char* path);
    void flexStartRecord(FlexSolver* solver, const char* path);
    void flexStopRecord(FlexSolver* solver);
}

extern int DAT_1458e1248;                   // NVFlex initialized
extern FlexSolver*** NVFlex_sims;         // solver holder
extern bool NVFlex_recording;                  // recording

namespace NVFlex
{
    void ToggleRecording(bool snapshotOnly)
    {
        if (DAT_1458e1248)
        {
            FlexSolver** holder = *NVFlex_sims;
            if (snapshotOnly)
                flexSnapshot(*holder, "snapshot.flx");
            else if (!NVFlex_recording)
                flexStartRecord(*holder, "capture.flx");
            else
                flexStopRecord(*holder);
        }
    }
}
}   // namespace f4m_140268b40

// @f4 0x140268b80
// NVFlex::TestScreenShot   nvflex.cpp:802
namespace f4m_140268b90 {
// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace ScreenShot
{
    // src: PC_PDB_2019 0x140d56710
    void TakeScreenShot(const char* fileName, unsigned int format, unsigned int flags);
}

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* message, const char* sound, bool throttle, bool warning);
}

namespace NVFlex
{
    enum DebrisType
    {
        DEBRIS_TYPE_UNKNOWN = 25  // src: reasoned name
    };

    // src: PC_PDB_2019 0x14025e6c0
    DebrisType CalculateBaseDebrisType(const char* modelPath, const BSFixedString& materialName, const char* extraName);

    // src: PC_PDB_2019 0x140268b90
    void TestScreenShot(const char* modelPath, const BSFixedString& materialName, const char* extraName, bool takeScreenShot)
    {
        if (_strnicmp("Effects\\ImpactBallistic", modelPath, 23) != 0)
            return;

        size_t pathLength = strlen(modelPath);
        unsigned long stamp = (unsigned long)_time64(0) % 1000000;
        char fileName[260];
        FormatTextBuffer(fileName, 260, "FlexScreenShot\\%.*s_%s_%s_%6lu.png", pathLength - 27, modelPath + 23,
                         materialName.QString(), extraName, stamp);

        if (takeScreenShot)
            ScreenShot::TakeScreenShot(fileName, 3, 1);
        else if (CalculateBaseDebrisType(modelPath, materialName, extraName) != DEBRIS_TYPE_UNKNOWN)
            return;

        printf("%.*s: %s: %s\n", pathLength - 27, modelPath + 23, materialName.QString(), extraName);

        char message[260];
        if (takeScreenShot)
        {
            FormatTextBuffer(message, 260, "ScreenShot: File '%s' created.", fileName);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        }
        else
        {
            FormatTextBuffer(message, 260, "unknown FLEX nif %s : %s : %s\n", modelPath, materialName.QString(), extraName);
        }
    }
}
}   // namespace f4m_140268b90

// @f4 0x140269590
// <lambda_e900c8bb068b361a1c8a10bda9099fa3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402695a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e900c8bb_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402695a0

// @f4 0x140269610
// <lambda_987ced2004066e54f47c562f3213430e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140269620 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_987ced20_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140269620

// @f4 0x1402696a0
// <lambda_f8156febe94cdde5a986db8432621452>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402696b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f8156feb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402696b0

// @f4 0x1402696f0
// <lambda_f8156febe94cdde5a986db8432621452>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140269700 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f8156feb(ManagedObject* const& object)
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
}   // namespace f4m_140269700

// @f4 0x140269770
// <lambda_e9da738edd4b0cb4b24a583664dc68fb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140269780 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e9da738e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140269780

// @f4 0x140269790
// <lambda_e9da738edd4b0cb4b24a583664dc68fb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402697a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e9da738e(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402697a0

// @f4 0x140269800
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnCreatureEvent const &>   bstarray.inl:1352
namespace f4m_140269810 {
// src: PC_PDB_2019 0x140269810
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnCreatureEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESObjectCELL;

namespace NVFlex {
struct SpawnCreatureEvent {
    TESObjectCELL* cell;
    const char* creatureName;
    NiPoint3 origin;
    NiPoint3 velocity;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnCreatureEvent&>(unsigned int, unsigned int, const NVFlex::SpawnCreatureEvent&);
}   // namespace f4m_140269810

// @f4 0x1402699b0
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnDebrisEvent const &>   bstarray.inl:1352
namespace f4m_1402699c0 {
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor(this, other); }
private:
    const char* data;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

namespace NVFlex {
struct SpawnDebrisEvent {
    void* field00;
    unsigned field08;
    unsigned field0C;
    void* field10;
    BSFixedString name;
    void* field20;
    NiPoint3 point;
    float field34, field38, field3C;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402699c0
void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnDebrisEvent&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::SpawnDebrisEvent& aP0)
{
    NVFlex::SpawnDebrisEvent* next = static_cast<NVFlex::SpawnDebrisEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::SpawnDebrisEvent(aP0);
}
}   // namespace f4m_1402699c0

// @f4 0x140269a60
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnExplosionEvent const &>   bstarray.inl:1352
namespace f4m_140269a70 {
// src: PC_PDB_2019 0x140269a70
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnExplosionEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESObjectCELL;

namespace NVFlex {
struct SpawnExplosionEvent {
    TESObjectCELL* cell;
    const char* weapName;
    NiPoint3 position;
    float radius;
    float strength;
    float bias;
    float lifetime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnExplosionEvent&>(unsigned int, unsigned int, const NVFlex::SpawnExplosionEvent&);
}   // namespace f4m_140269a70

// @f4 0x140269c40
// BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>::BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140269c50 {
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
}   // namespace f4m_140269c50

// @f4 0x140269c60
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140269c70 {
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
}   // namespace f4m_140269c70

// @f4 0x140269c80
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140269c90 {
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
}   // namespace f4m_140269c90

// @f4 0x140269ca0
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140269cb0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140269cb0

// @f4 0x140269d50
// BSSemaphore::BSSemaphore   bssemaphore.h:60
namespace f4m_140269d60 {
struct Semaphore
{
    HANDLE handle;
};

Semaphore* BSSemaphore_ctor(Semaphore* semaphore)
{
    semaphore->handle = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    return semaphore;
}
}   // namespace f4m_140269d60

// @f4 0x140269d80
// BSSemaphoreBase::BSSemaphoreBase   bssemaphore_win32.inl:22
namespace f4m_140269d90 {
// A counting semaphore.
struct Semaphore {
    HANDLE handle;
};

// Creates the semaphore with the given initial and maximum count.
Semaphore* BSSemaphoreBase_ctor(Semaphore* semaphore, LONG initialCount, LONG maximumCount) {
    semaphore->handle = CreateSemaphoreA(0, initialCount, maximumCount, 0);
    return semaphore;
}
}   // namespace f4m_140269d90

// @f4 0x140269da0
// NVFlex::FlexThread::FlexThread   nvflex.cpp:240
namespace f4m_140269db0 {
// The engine's thread base.  src: PC_PDB_2019
class BSThread
{
public:
    BSThread();
    virtual void Unknown00();
    char pad008[0x48];
};

namespace NVFlex
{
// The semaphore.  src: PC_PDB_2019
class BSSemaphore
{
public:
    BSSemaphore(long initialCount, long maxCount)
        : m_handle(CreateSemaphoreA(NULL, initialCount, maxCount, NULL)) {}
    void* m_handle;
};

class FlexThread : public BSThread
{
public:
    FlexThread();
    virtual void Unknown01();

    bool exit;          // 0x50
    bool workBegun;     // 0x51
    char pad052[6];
    BSSemaphore workReady;     // 0x58
    BSSemaphore workFinished;  // 0x60
};
}

extern "C" void BSThread_ctor(BSThread* a1);

NVFlex::FlexThread::FlexThread() : workReady(0, 1), workFinished(0, 1)
{
    exit = false;
    workBegun = false;
}
}   // namespace f4m_140269db0

// @f4 0x140269e50
// NVFlex::SpawnDebrisEvent::SpawnDebrisEvent
namespace f4m_140269e60 {
uint64_t BSFixedString_ctor(uint64_t, uint64_t);

uint64_t NVFlex_SpawnDebrisEvent_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x10) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arg2 + 0x18) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x8) = value7;
    BSFixedString_ctor((arg1 + 0x18), (arg2 + 0x18));
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value22;
    return arg1;
}
}   // namespace f4m_140269e60

// @f4 0x140269ed0
// NVFlex::SpawnDebrisEvent::SpawnDebrisEvent
namespace f4m_140269ee0 {
extern "C" {
void BSFixedString_ctor_2(void* obj);
}

// NVFlex_SpawnDebrisEvent_ctor_2: initialize the embedded object and return this.
void* NVFlex_SpawnDebrisEvent_ctor_2(void* self)
{
    BSFixedString_ctor_2((char*)self + 0x18);
    return self;
}
}   // namespace f4m_140269ee0

// @f4 0x140269f40
// BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>::~BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140269f50 {
struct NVFlex_Simulation;  // NVFlex::Simulation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SimulationPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140269f50

// @f4 0x140269f80
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::~BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140269f90 {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnCreatureEventArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140269f90

// @f4 0x140269fc0
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::~BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140269fd0 {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class NVFlex
{
public:
    // An element of the array; its fields are not identified yet.
    struct SpawnDebrisEvent
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSFixedString unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140269fd0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_140269fd0

// @f4 0x14026a030
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::~BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14026a040 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnExplosionEventArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14026a040

// @f4 0x14026a0f0
// BSSemaphore::~BSSemaphore
namespace f4m_14026a100 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSSemaphore_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_14026a100

// @f4 0x14026a100
// BSSemaphoreBase::~BSSemaphoreBase   bssemaphore_win32.inl:28
namespace f4m_14026a110 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSSemaphoreBase_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_14026a110

// @f4 0x14026a110
// NVFlex::FlexThread::~FlexThread
namespace f4m_14026a120 {
uint64_t BSThread_dtor(uint64_t);

uint64_t NVFlex_FlexThread_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value3)));
    return BSThread_dtor(arg1);
}
}   // namespace f4m_14026a120

// @f4 0x14026a150
// NiPointer<NVFlex::DebrisInstanceManager>::operator=   nismartpointer.h:155
namespace f4m_14026a160 {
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
}   // namespace f4m_14026a160

// @f4 0x14026a2a0
// NVFlex::FlexThread::`scalar deleting destructor'
namespace f4m_14026a2b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* NVFlex_FlexThread_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    CloseHandle(apArg1->m60);
    CloseHandle(apArg1->m58);
    BSThread_dtor(apArg1);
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
}   // namespace f4m_14026a2b0

// @f4 0x14026a310
// NVFlex::Simulation::`scalar deleting destructor'
namespace f4m_14026a320 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NVFlex_Simulation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NVFlex_Simulation_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NVFlex_Simulation_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14026a320

// @f4 0x14026a370
// NVFlex::SpawnDebrisEvent::`scalar deleting destructor'
namespace f4m_14026a380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* NVFlex_SpawnDebrisEvent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x18);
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
}   // namespace f4m_14026a380

// @f4 0x14026a3d0
// BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14026a3e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14026a3e0

// @f4 0x14026a4d0
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14026a4e0 {
uint64_t BSTArray_ConstructItems(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_14026a4e0

// @f4 0x14026a540
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14026a550 {
// One element of the array: two pointers followed by seven words.
// src: reasoned name
struct Item
{
    void* p0;        // 0x00
    void* p8;        // 0x08
    uint32_t d10;    // 0x10
    uint32_t d14;    // 0x14
    uint32_t d18;    // 0x18
    uint32_t d1c;    // 0x1c
    uint32_t d20;    // 0x20
    uint32_t d24;    // 0x24
    uint32_t d28;    // 0x28
};

// The array: the heap allocator followed by the shared base with its size.
// src: reasoned name
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends a copy of the item and returns its index, or -1 when the array could
// not grow.  src: reasoned name
uint32_t BSTArray_Add_3(ItemArray* self, const Item* item)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, capacity, sizeof(Item));
    if (index != 0xffffffff) {
        Item* dst = (Item*)self->allocator.data + index;
        if (dst != 0) {
            dst->p0 = item->p0;
            dst->p8 = item->p8;
            dst->d10 = item->d10;
            dst->d14 = item->d14;
            dst->d18 = item->d18;
            dst->d1c = item->d1c;
            dst->d20 = item->d20;
            dst->d24 = item->d24;
            dst->d28 = item->d28;
        }
    }
    return index;
}
}   // namespace f4m_14026a550

// @f4 0x14026a5e0
// BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026a5f0 {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SimulationPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_Simulation*));
}
}   // namespace f4m_14026a5f0

// @f4 0x14026a620
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026a630 {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnCreatureEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(NVFlex::SpawnCreatureEvent) */);
}
}   // namespace f4m_14026a630

// @f4 0x14026a660
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026a670 {
struct NVFlex_SpawnDebrisEvent;  // NVFlex::SpawnDebrisEvent

// BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnDebrisEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnDebrisEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::SpawnDebrisEvent) */);
}
}   // namespace f4m_14026a670

// @f4 0x14026a6a0
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14026a6b0 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnExplosionEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NVFlex::SpawnExplosionEvent) */);
}
}   // namespace f4m_14026a6b0

// @f4 0x14026a6e0
// BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026a6f0 {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SimulationPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a6f0

// @f4 0x14026a710
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026a720 {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnCreatureEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a720

// @f4 0x14026a740
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026a750 {
extern "C" void BSFixedString_dtor(void* member);

struct _14026a750_Elem {
    uint8_t pad00[0x18];
    uint8_t member[0x28];
    ~_14026a750_Elem() { BSFixedString_dtor(member); }
};

struct _ElementArray_14026a750 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14026a750_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14026a750_Elem();
            ++p;
        }
    }

    void ClearElements_14026a750(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14026a750::ClearElements_14026a750(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14026a750_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a750

// @f4 0x14026a7b0
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14026a7c0 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnExplosionEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a7c0

// @f4 0x14026a7e0
// NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>::Create   debrisinstancemanager.h:47
namespace f4m_14026a7f0 {
struct Object_14026a7f0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
Object_14026a7f0* NVFlex_DebrisInstanceManager_ctor(void* memory);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern Object_14026a7f0* NVFlex_SingletonSDMOpShared_s_instance;

Object_14026a7f0* NVFlex_SingletonSDMOpShared_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x50, 0, 0);
    Object_14026a7f0* created = memory ? NVFlex_DebrisInstanceManager_ctor(memory) : 0;

    Object_14026a7f0* previous = NVFlex_SingletonSDMOpShared_s_instance;
    if (previous != created)
    {
        if (created)
            _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));
        NVFlex_SingletonSDMOpShared_s_instance = created;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
            previous->unk08();
    }

    return NVFlex_SingletonSDMOpShared_s_instance;
}
}   // namespace f4m_14026a7f0

// @f4 0x14026a8a0
// BSTArray<NVFlex::Simulation *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14026a8b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14026a8b0

// @f4 0x14026a8b0
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14026a8c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14026a8c0

// @f4 0x14026a8c0
// BSTArray<NVFlex::SpawnDebrisEvent,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14026a8d0 {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) ~BSFixedString();
};

struct Self
{
    char* m_p0;  // 0x00
};

struct Elem
{
    char m_a[0x18];       // 0x00
    BSFixedString m_str;  // 0x18
    char m_b[0x20];       // 0x20
};

void BSTArray_DestructItems_3(Self* self, unsigned int index, unsigned int count)
{
    Elem* e = (Elem*)self->m_p0 + index;
    for (unsigned int i = 0; i < count; ++i)
    {
        e->m_str.~BSFixedString();
        ++e;
    }
}
}   // namespace f4m_14026a8d0

// @f4 0x14026a900
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14026a910 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_14026a910

// @f4 0x14026a910
// BGSExplosion::GetForce   bgsexplosion.h:156
namespace f4m_14026a920 {
struct Obj {
    char m_pad_0x0[0x11c];
    float m_value;
};

float BGSExplosion_GetForce(Obj* self) { return self->m_value; }
}   // namespace f4m_14026a920

// @f4 0x14026a920
// BGSProjectile::GetSpeed   bgsprojectile.h:188
namespace f4m_14026a930 {
struct Obj {
    char m_pad_0x0[0xc8];
    float m_value;
};

float BGSProjectile_GetSpeed(Obj* self) { return self->m_value; }
}   // namespace f4m_14026a930

// @f4 0x14026a930
// BSTSingletonSDM<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared>::InitSDM   bstsingleton.h:184
namespace f4m_14026a940 {
extern void* DAT_1458e1160;
void* NVFlex_SingletonSDMOpShared_Create();

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458e1160 == 0)
    {
        DAT_1458e1160 = NVFlex_SingletonSDMOpShared_Create();
    }
}
}   // namespace f4m_14026a940

// @f4 0x14026a950
// BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_14026a960 {
extern void* DAT_1458e1160;
void* NVFlex_SingletonSDMOpShared_Create();

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458e1160 == 0)
    {
        DAT_1458e1160 = NVFlex_SingletonSDMOpShared_Create();
    }
}
}   // namespace f4m_14026a960

// @f4 0x14026a970
// BSTSingletonSDM<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared>::KillSDM   bstsingleton.h:197
namespace f4m_14026a980 {
namespace NVFlex {
class DebrisInstanceManager;
template <class T>
struct SingletonSDMOpShared;
}

// Reference counted object held by the debris instance manager: its second
// vtable slot releases the object once the count reaches zero.
// src: PDB 1.10.155
class NVFlex::DebrisInstanceManager
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1 // src: PDB 1.10.155
    long m_uiRefCount;         // src: PDB 1.10.155
};

template <class T, class Op>
struct BSTSDMTraits;

// Holds the instance pointer of a singleton. // src: PDB 1.10.155
template <class Traits>
struct BSTSingletonSDMBase
{
    static void* pinstanceS; // src: PDB 1.10.155
};

// src: PDB 1.10.155
template <class T, class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op> >
{
    static void KillSDM(); // src: PDB 1.10.155
};

// Instance pointer of the singleton. // src: PDB 1.10.155
extern unsigned __int64 DAT_1458e1160;

// Shared object pointer of the singleton op. // src: PDB 1.10.155
extern unsigned __int64 NVFlex_SingletonSDMOpShared_s_instance;

// Clears the instance pointer and releases the object the singleton shares
// with it.
template <class T, class Op>
void BSTSingletonSDM<T, Op>::KillSDM()
{
    unsigned __int64 instance = DAT_1458e1160;

    if (!instance)
        return;

    T* object = (T*)NVFlex_SingletonSDMOpShared_s_instance;
    if ((unsigned __int64)object == instance && object)
    {
        NVFlex_SingletonSDMOpShared_s_instance = 0;
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
    DAT_1458e1160 = 0;
}

template void BSTSingletonSDM<NVFlex::DebrisInstanceManager,
                              NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> >::KillSDM();
}   // namespace f4m_14026a980

// @f4 0x14026a9c0
// BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_14026a9d0 {
class DispatchInterface14026a9d0_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_1458e1160;
extern uint64_t NVFlex_SingletonSDMOpShared_s_instance;

void BSTSingletonSDMBase_KillSDM()
{
    const uint64_t value1 = DAT_1458e1160;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = NVFlex_SingletonSDMOpShared_s_instance;
    if (value2 != value1) {
        DAT_1458e1160 = 0;
        return;
    }
    if (value2 == 0) {
        DAT_1458e1160 = 0;
        return;
    }
    NVFlex_SingletonSDMOpShared_s_instance = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        DAT_1458e1160 = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14026a9d0_35*>(value2)->Invoke();
    DAT_1458e1160 = 0;
    return;
}
}   // namespace f4m_14026a9d0

// @f4 0x14026aa70
// NVFlex::FlexThread::ThreadProc   nvflex.cpp:246
namespace f4m_14026aa80 {
typedef void* HANDLE;
typedef unsigned long DWORD;

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE event, DWORD milliseconds);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE semaphore, long count, long* previousCount);

struct FlexContext;
struct FlexSolver;

extern "C" void flexAcquireContext(FlexContext* context);

struct SolverArray {
    FlexSolver** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FlexSolver** Begin() const {
        return count ? entries : 0;
    }

    FlexSolver** End() const {
        FlexSolver** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

extern SolverArray NVFlex_sims;
extern CRITICAL_SECTION NVFlex_critSec;
extern float NVFlex_frameDt;
extern bool NVFlex_smoothReset;
extern void NVFlex_Simulation_step(FlexSolver* solver, float timeStep, bool synchronize);

struct FlexWorker {
    uint8_t workerState[0x50];
    bool stopRequested;
    HANDLE workAvailable;
    HANDLE workFinished;

    DWORD NVFlex_FlexThread_ThreadProc();
};

DWORD FlexWorker::NVFlex_FlexThread_ThreadProc() {
    flexAcquireContext(reinterpret_cast<FlexContext*>(this));
    if (!stopRequested) {
    do {
        WaitForSingleObject(workAvailable, DWORD(-1));
        if (stopRequested)
            break;

        EnterCriticalSection(&NVFlex_critSec);
        FlexSolver** entries = NVFlex_sims.entries;
        const uint32_t count = NVFlex_sims.count;
        FlexSolver** end = 0;
        FlexSolver** current = count == 0 ? end : entries;
        if (count)
            end = entries + count;
        for (; current != end; ++current)
            NVFlex_Simulation_step(*current, NVFlex_frameDt, NVFlex_smoothReset);

        ReleaseSemaphore(workFinished, 1, 0);
        LeaveCriticalSection(&NVFlex_critSec);
    } while (!stopRequested);
    }
    return 0;
}
}   // namespace f4m_14026aa80

// @f4 0x1429bd810
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429bd820 {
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
}   // namespace f4m_1429bd820

// @f4 0x1429bd840
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429bd850 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429bd850

// @f4 0x1429bd850
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bd860 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd860

// @f4 0x1429bd860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429bd870 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bd870

// @f4 0x1429bd870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bd880 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429bd880

// @f4 0x1429bd880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429bd890 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429bd890

// @f4 0x1429bd890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429bd8a0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429bd8a0

// @f4 0x1429bd8a0
// `dynamic initializer for 'NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>::s_instance''   bstsingleton.h:138
namespace f4m_1429bd8b0 {
extern uint8_t destroy_s_instance;
void* atexit_f(void*);

void* init_s_instance(void) {
    return atexit_f(&destroy_s_instance);
}
}   // namespace f4m_1429bd8b0

// @f4 0x1429bd8b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bd8c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bd8c0

// @f4 0x1429bd8d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bd8e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bd8e0

// @f4 0x1429bd8f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bd900 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bd900

// @f4 0x1429bd960
// NVFlex::`dynamic initializer for 'collisionDistance''   nvflex.cpp:171
namespace f4m_1429bd970 {
extern float default_collisionDistance_f;
extern float NVFlex_collisionDistance;

void NVFlex_init_collisionDistance()
{
    NVFlex_collisionDistance = default_collisionDistance_f;
}
}   // namespace f4m_1429bd970

// @f4 0x1429bd980
// NVFlex::`dynamic initializer for 'creatureEvents''   nvflex.cpp:224
namespace f4m_1429bd990 {
extern unsigned char NVFlex_creatureEvents[];
extern unsigned char DAT_1458e1290[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_creatureEvents();

void NVFlex_init_creatureEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_creatureEvents);
    BSTArrayBase_ctor(DAT_1458e1290);
    atexit_f(NVFlex_destroy_creatureEvents);
}
}   // namespace f4m_1429bd990

// @f4 0x1429bd9b0
// NVFlex::`dynamic initializer for 'critSec''   nvflex.cpp:226
namespace f4m_1429bd9c0 {
extern unsigned char NVFlex_critSec[];
extern unsigned char NVFlex_destroy_critSec[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void NVFlex_init_critSec()
{
    InitializeCriticalSection(&NVFlex_critSec);
    atexit_f((void (*)())&NVFlex_destroy_critSec);
}
}   // namespace f4m_1429bd9c0

// @f4 0x1429bd9e0
// NVFlex::`dynamic initializer for 'debrisEvents''   nvflex.cpp:222
namespace f4m_1429bd9f0 {
extern unsigned char NVFlex_debrisEvents[];
extern unsigned char DAT_1458e1260[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_debrisEvents();

void NVFlex_init_debrisEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_debrisEvents);
    BSTArrayBase_ctor(DAT_1458e1260);
    atexit_f(NVFlex_destroy_debrisEvents);
}
}   // namespace f4m_1429bd9f0

// @f4 0x1429bda10
// NVFlex::`dynamic initializer for 'default_collisionDistance''   defaults.h:22
namespace f4m_1429bda20 {
extern float default_radius_f;
extern float DAT_142c4b1a0;
extern float default_collisionDistance_f;

void NVFlex_init_default_collisionDistance()
{
	default_collisionDistance_f = DAT_142c4b1a0 * default_radius_f;
}
}   // namespace f4m_1429bda20

// @f4 0x1429bda30
// NVFlex::`dynamic initializer for 'default_gravity''   defaults.h:37
namespace f4m_1429bda40 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c20;
extern float default_gravity_f;

void NVFlex_init_default_gravity()
{
	default_gravity_f = DAT_142c66c20 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bda40

// @f4 0x1429bda50
// NVFlex::`dynamic initializer for 'default_maxSpeed''   defaults.h:28
namespace f4m_1429bda60 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c1c;
extern float default_maxSpeed_f;

void NVFlex_init_default_maxSpeed()
{
	default_maxSpeed_f = DAT_142c66c1c * fHk2BSScaleSC;
}
}   // namespace f4m_1429bda60

// @f4 0x1429bda70
// NVFlex::`dynamic initializer for 'default_radius''   defaults.h:20
namespace f4m_1429bda80 {
extern float fHk2BSScaleSC;
extern float DAT_142c54428;
extern float default_radius_f;

void NVFlex_init_default_radius()
{
	default_radius_f = DAT_142c54428 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bda80

// @f4 0x1429bda90
// NVFlex::`dynamic initializer for 'default_sleepThreshold''   defaults.h:32
namespace f4m_1429bdaa0 {
extern float default_radius_f;
extern float DAT_142c56178;
extern float default_sleepThreshold_f;

void NVFlex_init_default_sleepThreshold()
{
	default_sleepThreshold_f = DAT_142c56178 * default_radius_f;
}
}   // namespace f4m_1429bdaa0

// @f4 0x1429bdab0
// NVFlex::`dynamic initializer for 'default_solidRestDistance''   defaults.h:33
namespace f4m_1429bdac0 {
extern float default_radius_f;
extern float default_solidRestDistance_f;

void NVFlex_init_default_solidRestDistance()
{
    default_solidRestDistance_f = default_radius_f;
}
}   // namespace f4m_1429bdac0

// @f4 0x1429bdad0
// NVFlex::`dynamic initializer for 'explosionEvents''   nvflex.cpp:223
namespace f4m_1429bdae0 {
extern unsigned char NVFlex_explosionEvents[];
extern unsigned char DAT_1458e1278[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_explosionEvents();

void NVFlex_init_explosionEvents()
{
    BSTArrayHeapAllocator_ctor(NVFlex_explosionEvents);
    BSTArrayBase_ctor(DAT_1458e1278);
    atexit_f(NVFlex_destroy_explosionEvents);
}
}   // namespace f4m_1429bdae0

// @f4 0x1429bdb00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bdb10 {
extern const float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Static initializer: derives the scaled value from its base and divisor.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_1429bdb10

// @f4 0x1429bdb20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bdb30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bdb30

// @f4 0x1429bdb40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bdb50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bdb50

// @f4 0x1429bdb60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bdb70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bdb70

// @f4 0x1429bdb80
// NVFlex::`dynamic initializer for 'maxSpeed''   nvflex.cpp:177
namespace f4m_1429bdb90 {
extern float default_maxSpeed_f;
extern float NVFlex_maxSpeed;

void NVFlex_init_maxSpeed()
{
    NVFlex_maxSpeed = default_maxSpeed_f;
}
}   // namespace f4m_1429bdb90

// @f4 0x1429bdba0
// NVFlex::`dynamic initializer for 'radius''   nvflex.cpp:178
namespace f4m_1429bdbb0 {
extern float default_radius_f;
extern float NVFlex_radius;

void NVFlex_init_radius()
{
    NVFlex_radius = default_radius_f;
}
}   // namespace f4m_1429bdbb0

// @f4 0x1429bdbc0
// NVFlex::`dynamic initializer for 'sims''   nvflex.cpp:221
namespace f4m_1429bdbd0 {
extern unsigned char NVFlex_sims[];
extern unsigned char DAT_1458e1248[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_sims();

void NVFlex_init_sims()
{
    BSTArrayHeapAllocator_ctor(NVFlex_sims);
    BSTArrayBase_ctor(DAT_1458e1248);
    atexit_f(NVFlex_destroy_sims);
}
}   // namespace f4m_1429bdbd0

// @f4 0x1429bdbf0
// NVFlex::`dynamic initializer for 'sleepThreshold''   nvflex.cpp:180
namespace f4m_1429bdc00 {
extern float default_sleepThreshold_f;
extern float NVFlex_sleepThreshold;

void NVFlex_init_sleepThreshold()
{
    NVFlex_sleepThreshold = default_sleepThreshold_f;
}
}   // namespace f4m_1429bdc00

// @f4 0x1429bdc10
// NVFlex::`dynamic initializer for 'solidRestDistance''   nvflex.cpp:181
namespace f4m_1429bdc20 {
extern float default_solidRestDistance_f;
extern float NVFlex_solidRestDistance;

void NVFlex_init_solidRestDistance()
{
    NVFlex_solidRestDistance = default_solidRestDistance_f;
}
}   // namespace f4m_1429bdc20

// @f4 0x1429bdc30
// NVFlex::`dynamic initializer for 'spawnCritSec''   nvflex.cpp:227
namespace f4m_1429bdc40 {
extern unsigned char NVFlex_spawnCritSec[];
extern unsigned char NVFlex_destroy_spawnCritSec[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void NVFlex_init_spawnCritSec()
{
    InitializeCriticalSection(&NVFlex_spawnCritSec);
    atexit_f((void (*)())&NVFlex_destroy_spawnCritSec);
}
}   // namespace f4m_1429bdc40

// @f4 0x1429bdc60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bdc70 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e1304;
extern "C" float DAT_1458e1308;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e1304 = v;
    DAT_1458e1308 = v;
}
}   // namespace f4m_1429bdc70

// @f4 0x1429bdc90
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bdca0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e12f4;
extern "C" float DAT_1458e12f8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e12f4 = v;
    DAT_1458e12f8 = v;
}
}   // namespace f4m_1429bdca0

// @f4 0x142b60da0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b60db0 {
class BSHandleRefObject142b60db0 {
public:
    virtual ~BSHandleRefObject142b60db0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b60db0 {
    BSHandleRefObject142b60db0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b60db0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b60db0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b60db0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b60db0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b60db0

// @f4 0x142b60e00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b60e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b60e10

// @f4 0x142b60e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b60e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b60e20

// @f4 0x142b60e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b60e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b60e30

// @f4 0x142b60e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b60e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b60e40

// @f4 0x142b60e40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b60e50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b60e50

// @f4 0x142b60e50
// `dynamic atexit destructor for 'NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>::s_instance''
namespace f4m_142b60e60 {
struct RefObject_142b60e60
{
    virtual ~RefObject_142b60e60();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142b60e60* NVFlex_SingletonSDMOpShared_s_instance;

void destroy_s_instance_2()
{
    RefObject_142b60e60* object = NVFlex_SingletonSDMOpShared_s_instance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142b60e60

// @f4 0x142b60eb0
// NVFlex::`dynamic atexit destructor for 'creatureEvents''
namespace f4m_142b60ec0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_creatureEvents;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void NVFlex_destroy_creatureEvents()
{
    if (NVFlex_creatureEvents.heap.data) {
        BSTArray_DestructItems_2(&NVFlex_creatureEvents, 0, NVFlex_creatureEvents.base.size);
        NVFlex_creatureEvents.heap.Deallocate();
        NVFlex_creatureEvents.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_creatureEvents.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_creatureEvents.heap);
}
}   // namespace f4m_142b60ec0

// @f4 0x142b60f10
// NVFlex::`dynamic atexit destructor for 'critSec''
namespace f4m_142b60f20 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NVFlex_critSec;

void NVFlex_destroy_critSec_2()
{
    DeleteCriticalSection(&NVFlex_critSec);
}
}   // namespace f4m_142b60f20

// @f4 0x142b60f20
// NVFlex::`dynamic atexit destructor for 'debrisEvents''
namespace f4m_142b60f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object* NVFlex_debrisEvents;
extern int DAT_1458e1260;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedString_dtor(void*);

void NVFlex_destroy_debrisEvents()
{
    void* value5 = NVFlex_debrisEvents;
    if (NVFlex_debrisEvents != 0)
    {
        void* value4 = NVFlex_debrisEvents;
        if (DAT_1458e1260 != 0)
        {
            int value = DAT_1458e1260;
            void* cur = &NVFlex_debrisEvents->m18;
            unsigned __int64 cur2 = (unsigned int)value;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value4 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&NVFlex_debrisEvents);
        DAT_1458e1260 = 0;
        value5 = value4;
    }
    BSTArrayBase_dtor(&DAT_1458e1260);
    BSTArrayHeapAllocator_dtor(&NVFlex_debrisEvents);
}
}   // namespace f4m_142b60f30

// @f4 0x142b60f90
// NVFlex::`dynamic atexit destructor for 'explosionEvents''
namespace f4m_142b60fa0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_explosionEvents;
void BSTArray_DestructItems_4(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void NVFlex_destroy_explosionEvents()
{
    if (NVFlex_explosionEvents.heap.data) {
        BSTArray_DestructItems_4(&NVFlex_explosionEvents, 0, NVFlex_explosionEvents.base.size);
        NVFlex_explosionEvents.heap.Deallocate();
        NVFlex_explosionEvents.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_explosionEvents.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_explosionEvents.heap);
}
}   // namespace f4m_142b60fa0

// @f4 0x142b60ff0
// NVFlex::`dynamic atexit destructor for 'sims''
namespace f4m_142b61000 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_sims;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void NVFlex_destroy_sims()
{
    if (NVFlex_sims.heap.data) {
        BSTArray_DestructItems(&NVFlex_sims, 0, NVFlex_sims.base.size);
        NVFlex_sims.heap.Deallocate();
        NVFlex_sims.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_sims.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_sims.heap);
}
}   // namespace f4m_142b61000

// @f4 0x142b61050
// NVFlex::`dynamic atexit destructor for 'spawnCritSec''
namespace f4m_142b61060 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION NVFlex_spawnCritSec;

void NVFlex_destroy_spawnCritSec_2()
{
    DeleteCriticalSection(&NVFlex_spawnCritSec);
}
}   // namespace f4m_142b61060
