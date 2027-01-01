#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <string.h>
#include <windows.h>
#include "Setting.h"
#include <atomic>
#include <xmmintrin.h>
#include <locale.h>

// @f4 0x1416f3210
// BSBehaviorGraphSwapSingleton::~BSBehaviorGraphSwapSingleton   bsbehaviorgraphswapsingleton.cpp:230
namespace f4m_1416f3220 {
uint64_t IBehaviorGraphSymbolSwapSingleton_dtor(uint64_t);
uint64_t IBehaviorGraphSwapSingleton_dtor(uint64_t);

extern unsigned char DAT_142dc17f8[];
extern unsigned char DAT_142dc1818[];
extern uint64_t DAT_145a58600;

uint64_t BSBehaviorGraphSwapSingleton_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142dc17f8);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = reinterpret_cast<uintptr_t>(DAT_142dc1818);
    DAT_145a58600 = 0;
    IBehaviorGraphSymbolSwapSingleton_dtor((arg1 + 8));
    return IBehaviorGraphSwapSingleton_dtor(arg1);
}
}   // namespace f4m_1416f3220

// @f4 0x1416f3260
// BSBehaviorGraphSwapSingleton::InitSDM   bsbehaviorgraphswapsingleton.cpp:234
namespace f4m_1416f3270 {
inline void* operator new(size_t, void* p) throw() { return p; }

class IBehaviorGraphSwapSingleton
{
public:
    virtual ~IBehaviorGraphSwapSingleton();
};

class IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    BSBehaviorGraphSwapSingleton() throw() {}
    virtual ~BSBehaviorGraphSwapSingleton();
    static void InitSDM();
};

extern BSBehaviorGraphSwapSingleton* DAT_145a58600;     // pinstanceS
extern char DAT_145b035a0;                              // cBuffer
extern IBehaviorGraphSwapSingleton* IBehaviorGraphSwapSingleton_pInstance;
extern IBehaviorGraphSymbolSwapSingleton* IBehaviorGraphSymbolSwapSingleton_pInstance;
extern void* DAT_145b03598;
extern char DAT_145b035c0;
void* CleanupQueue_ctor(void* queue);

// src: PC_PDB_2019 0x1416f3270
void BSBehaviorGraphSwapSingleton::InitSDM()
{
    BSBehaviorGraphSwapSingleton* instance = DAT_145a58600;
    if (!instance)
    {
        instance = new (&DAT_145b035a0) BSBehaviorGraphSwapSingleton();
        DAT_145a58600 = instance;
    }
    IBehaviorGraphSwapSingleton_pInstance = instance;
    IBehaviorGraphSymbolSwapSingleton* sym = instance;
    IBehaviorGraphSymbolSwapSingleton_pInstance = sym;
    if (!DAT_145b03598)
        DAT_145b03598 = CleanupQueue_ctor(&DAT_145b035c0);
}
}   // namespace f4m_1416f3270

// @f4 0x1416f32e0
// BSBehaviorGraphSwapSingleton::KillSDM   bsbehaviorgraphswapsingleton.cpp:242
namespace f4m_1416f32f0 {
class DispatchInterface1416f32f0_41 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1416f32f0_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145a58600;
extern uint64_t IBehaviorGraphSwapSingleton_pInstance;
extern uint64_t IBehaviorGraphSymbolSwapSingleton_pInstance;
extern uint64_t DAT_145b03598;

void BSBehaviorGraphSwapSingleton_KillSDM()
{
    const uint64_t value1 = DAT_145a58600;
    IBehaviorGraphSwapSingleton_pInstance = static_cast<uint64_t>(0);
    IBehaviorGraphSymbolSwapSingleton_pInstance = static_cast<uint64_t>(0);
    if (value1 == 0) {
        const uint64_t value4 = DAT_145b03598;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1416f32f0_41*>(value4)->Invoke(0);
        DAT_145b03598 = static_cast<uint64_t>(0);
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1416f32f0_27*>(value1)->Invoke(0);
    DAT_145a58600 = static_cast<uint64_t>(0);
    const uint64_t value7 = DAT_145b03598;
    if (value7 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface1416f32f0_41*>(value7)->Invoke(0);
    DAT_145b03598 = static_cast<uint64_t>(0);
    return;
}
}   // namespace f4m_1416f32f0

// @f4 0x1416f3d40
// BSBehaviorGraphSwapSingleton::ReleaseAllSubGraphs   bsbehaviorgraphswapsingleton.cpp:477
namespace f4m_1416f3d50 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Entry_1416f3d50
{
    char pad00[0x40];
    uint8_t pending;            // 0x40
    uint8_t started;            // 0x41
    char pad42[0x48 - 0x42];

    bool IsActive() const { return pending > 0 || started; }
};

struct ManagedArray
{
    Entry_1416f3d50* entries;   // 0x00
    char pad08[0x10 - 0x08];
    uint32_t count;             // 0x10
    char pad14[0x28 - 0x14];
    BSSpinLock* lock;           // 0x28
};

void DestroyManagedArray(ManagedArray* array);

struct Owner_1416f3d50
{
    char pad00[0x3a0];
    ManagedArray* array;        // 0x3a0
};

struct Processor_1416f3d50
{
    void BSSubBehaviorGraphSingleton_RemoveSubGraph(Entry_1416f3d50* entry) throw();
};
extern Processor_1416f3d50* DAT_145b03590;

struct AutoLock_1416f3d50
{
    BSSpinLock* lock;
    AutoLock_1416f3d50(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~AutoLock_1416f3d50() throw() { if (lock) lock->Unlock(); }
};

uint32_t TryRemoveBehaviorGraphSwap(Owner_1416f3d50* owner, ManagedArray* array, uint32_t index) throw();

struct Manager_1416f3d50
{
    void BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(Owner_1416f3d50* owner);
};

void Manager_1416f3d50::BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(Owner_1416f3d50* owner)
{
    if (owner->array)
    {
        AutoLock_1416f3d50 guard(owner->array->lock);
        for (uint32_t i = 0; i < owner->array->count; )
        {
            if (owner->array->entries[i].IsActive())
            {
                for (uint32_t j = 1; j < owner->array->entries[i].pending; ++j)
                    DAT_145b03590->BSSubBehaviorGraphSingleton_RemoveSubGraph(&owner->array->entries[i]);
                owner->array->entries[i].started = 1;
                if (!(TryRemoveBehaviorGraphSwap(owner, owner->array, i) & 2))
                    ++i;
            }
        }
    }
    ManagedArray* array = owner->array;
    if (array)
    {
        DestroyManagedArray(array);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(array, false);
    }
    owner->array = 0;
}
}   // namespace f4m_1416f3d50

// @f4 0x1416f4150
// BSBehaviorGraphSwapSingleton::GetSubGraphID   bsbehaviorgraphswapsingleton.cpp:543
namespace f4m_1416f4160 {
struct SpinLock
{
    uint32_t owner;
    volatile long depth;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinBudget);

struct SpinLockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            if (depth - 1 == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct QueryKey;
struct QueryResult;

struct RegistryEntry
{
    uint64_t payload[9];
};

bool BehaviorGraphSwapDataRootGraphComparisonFunctor_f(const RegistryEntry* entry, const QueryKey* key);
bool BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(const RegistryEntry* entry, QueryResult* result);

struct EntryRegistry
{
    RegistryEntry* entries;

    RegistryEntry* At(size_t index)
    {
        RegistryEntry* base = entries;
        return base + index;
    }
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
    void* allocator;
    void* owner;
    SpinLock* lock;
};

struct RegistryOwner
{
    uint8_t ownerState[0x3a0];
    EntryRegistry* registry;
};

struct RegistryQuery
{
    bool BSBehaviorGraphSwapSingleton_GetSubGraphID(const RegistryOwner& owner, const QueryKey* key, QueryResult* result);
};

bool RegistryQuery::BSBehaviorGraphSwapSingleton_GetSubGraphID(const RegistryOwner& owner, const QueryKey* key,
    QueryResult* result)
{
    EntryRegistry* registry = owner.registry;
    bool found = false;
    if (registry)
    {
        SpinLockScope scope;
        scope.Enter(registry->lock);
        const uint32_t count = registry->count;
        uint32_t match = uint32_t(-1);
        for (uint32_t index = 0; index < count && match == uint32_t(-1); ++index)
        {
            if (BehaviorGraphSwapDataRootGraphComparisonFunctor_f(registry->At(index), key))
            {
                match = index;
            }
        }
        if (match != uint32_t(-1))
        {
            found = BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(registry->At(match), result);
        }
        scope.Leave();
    }
    return found;
}
}   // namespace f4m_1416f4160

// @f4 0x1416f4240
// BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink   bsbehaviorgraphswapsingleton.cpp:559
namespace f4m_1416f4250 {
struct SwapRelinkData
{
    uint8_t cHeaderData[0x18];      // 0x00
    uint64_t uiTransitionData0;     // 0x18
    uint64_t uiTransitionData1;     // 0x20
    BSSpinLock* pLock;              // 0x28
};

class BShkbAnimationGraph
{
public:
    uint8_t cGraphData[0x3A0];      // 0x000
    SwapRelinkData* pQueuedRelinkData;  // 0x3A0
};

extern "C" void RelinkGlobalTransitions(BShkbAnimationGraph* apGraph, SwapRelinkData* apData, uint64_t* apTransitions);

class BSBehaviorGraphSwapSingleton
{
public:
    bool PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph);
};

// src: PC_PDB_2019 0x1416f4250
bool BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink(BShkbAnimationGraph& arAnimationGraph)
{
    bool bResult = false;
    SwapRelinkData* pData = arAnimationGraph.pQueuedRelinkData;
    if (pData)
    {
        BSAutoLock<BSSpinLock> lock(*pData->pLock);
        RelinkGlobalTransitions(&arAnimationGraph, pData, &pData->uiTransitionData0);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1416f4250

// @f4 0x1416f42e0
// BSBehaviorGraphSwapSingleton::GetInternalEventID   bsbehaviorgraphswapsingleton.cpp:576
namespace f4m_1416f42f0 {
struct A3
{
    uint8_t m_auGap00[0x30];
    void*   m_pField30;
};

struct T
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual int  V5(uint32_t a);
};

extern "C" void* BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(void* a1, void* a2, void* a3);

int BSBehaviorGraphSwapSingleton_GetInternalEventID(void* a1, void* a2, A3* a3, uint32_t a4)
{
    if (a3->m_pField30)
    {
        T* p = (T*)BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(a1, a2, a3);
        if (p)
            return p->V5(a4);
    }
    return a4;
}
}   // namespace f4m_1416f42f0

// @f4 0x1416f4bb0
// BSBehaviorGraphSwapSingleton::GetExternalEventIDImpl   bsbehaviorgraphswapsingleton.cpp:742
namespace f4m_1416f4bc0 {
extern "C" void* BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper(void* self, uint32_t a2, uint32_t a3, uint32_t a4);

// src: reasoned name
typedef uint32_t (*VFunc)(void* self, uint32_t arg);

// src: reasoned name
uint32_t BSBehaviorGraphSwapSingleton_GetExternalEventIDImpl(void* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    void* p = BSBehaviorGraphSwapSingleton_GetEventSymbolMapHelper((char*)self - 8, a2, a3, a4);
    if (p)
        return ((VFunc*)*(void***)p)[4](p, a4);

    return a4;
}
}   // namespace f4m_1416f4bc0

// @f4 0x1416f5210
// `anonymous namespace'::SubGraphCharacterPropertySymbolMap::getExternal   bsbehaviorgraphswapsingleton.cpp:872
namespace f4m_1416f5220 {
// src: PC_PDB_2019 0x1416f5220
// `anonymous namespace'::SubGraphCharacterPropertySymbolMap::getExternal (BSAnimation/BSBehaviorGraphSwapSingleton.cpp):
// maps a sub-graph character property ID to the parent character's ID with the same property name (-1 if none).

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

bool operator==(const BSFixedString& arLHS, const char* apRHS);

extern const char DAT_142c4bb83[];   // ""

// src: Havok (hkStringPtr: the low bit of the pointer is the ownership flag)
struct hkStringPtr
{
    const char* cString() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~(unsigned __int64)1); }

    const char* m_stringAndFlag;
};

// src: Havok (hkArray<hkStringPtr>, reduced)
struct hkStringPtrArray
{
    int getSize() const { return m_size; }
    const hkStringPtr& operator[](int i) const { return m_data[i]; }

    hkStringPtr* m_data;          // 00
    int m_size;                   // 08
    int m_capacityAndFlags;       // 0C
};

// src: Havok (hkbCharacterStringData, reduced)
struct hkbCharacterStringData
{
    char unk00[0x40];
    hkStringPtrArray m_characterPropertyNames;   // 40
};

// src: Havok (hkbCharacterSetup, reduced)
struct hkbCharacterSetup
{
    char unk00[0x68];
    hkbCharacterStringData* m_stringData;        // 68
};

// src: Havok (hkbSymbolIdMap, reduced)
class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual int getExternal(int internalId) const;   // 04
};

// src: Havok (hkbCharacter, reduced)
struct hkbCharacter
{
    char unk00[0xC8];
    hkbCharacterSetup* m_setup;                  // C8
    char unkD0[0x108 - 0xD0];
    hkbSymbolIdMap* m_characterPropertyIdMap;    // 108
};

// src: PC_PDB_2019 (BShkbAnimationGraph, reduced)
struct BShkbAnimationGraph
{
    char unk00[0x248];
    hkbCharacter* pCharacter;                    // 248
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::SubGraphCharacterPropertySymbolMap)
    class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap
    {
    public:
        virtual int getExternal(int aiInternalID) const throw();

        char unk08[0x30 - 0x08];
        BShkbAnimationGraph* pParentGraph;       // 30
        hkbCharacter* pSubGraphCharacter;        // 38
        char unk40[0x48 - 0x40];
        hkbCharacter* pIDMapCharacter;           // 48
    };

    int SubGraphCharacterPropertySymbolMap::getExternal(int aiInternalID) const throw()
    {
        hkbSymbolIdMap* pIdMap = pIDMapCharacter->m_characterPropertyIdMap;
        int iID = pIdMap ? pIdMap->getExternal(aiInternalID) : aiInternalID;

        hkbCharacterSetup* pSubSetup = pSubGraphCharacter->m_setup;
        const char* pName;
        if (pSubSetup && pSubSetup->m_stringData && iID < pSubSetup->m_stringData->m_characterPropertyNames.getSize())
            pName = pSubSetup->m_stringData->m_characterPropertyNames[iID].cString();
        else
            pName = DAT_142c4bb83;
        BSFixedString kName(pName);

        hkbCharacter* pParent = pParentGraph->pCharacter;
        hkbCharacterStringData* pParentData;
        if (pParent && pParent->m_setup)
            pParentData = pParent->m_setup->m_stringData;
        else
            pParentData = 0;
        int iResult = -1;
        for (int i = 0; pParentData && i < pParentData->m_characterPropertyNames.getSize() && iResult == -1; ++i)
        {
            if (kName == pParentData->m_characterPropertyNames[i].cString())
                iResult = i;
        }
        return iResult;
    }
}
}   // namespace f4m_1416f5220

// @f4 0x1416f5410
// `anonymous namespace'::BehaviorGraphSwapDataIdentifierComparisonFunctor   bsbehaviorgraphswapsingleton.cpp:174
namespace f4m_1416f5420 {
class NiObject {
public:
    bool BehaviorGraphSwapDataIdentifierComparisonFunctor_f(const NiObject* other);

    void* vtable;
};

bool NiObject::BehaviorGraphSwapDataIdentifierComparisonFunctor_f(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_1416f5420

// @f4 0x1416f5420
// `anonymous namespace'::BehaviorGraphSwapDataRootGraphComparisonFunctor   bsbehaviorgraphswapsingleton.cpp:182
namespace f4m_1416f5430 {
// The object being compared.  src: reasoned name
struct Member {
    uint8_t m_auGap[0xc0];
    void* m_pTarget;   // 0xc0
};

// A holder whose second pointer is the object under test.  src: reasoned name
struct Holder {
    void* m_pField0;
    Member* m_pMember;  // 0x08
};

// Reports whether the holder's member exists and targets the given object.
// src: reasoned name
bool IsTarget(const Holder* self, const void* target)
{
    Member* member = self->m_pMember;
    return member != NULL && member->m_pTarget == target;
}
}   // namespace f4m_1416f5430

// @f4 0x1416f59a0
// `anonymous namespace'::RetrieveAndSetupSharedData   bsbehaviorgraphswapsingleton.cpp:1164
namespace f4m_1416f59b0 {
struct Inner_1416f59b0
{
    char pad[0x38];
    uint64_t tagged;
};

struct Created_1416f59b0
{
    char pad[0xc0];
    Inner_1416f59b0* inner;
};

struct Request_1416f59b0
{
    char pad[8];
    Created_1416f59b0* created;
};

struct Owner_1416f59b0
{
    bool RetrieveAndSetupSharedData_f(int id, Request_1416f59b0* request, void* target, void* extra, void* arg);
};

extern void* DAT_145b03590;

Created_1416f59b0* BSSubBehaviorGraphSingleton_GetDataIfLoaded(void* pool, Request_1416f59b0* request, void* arg) throw();
void SetupNewSharedData(Owner_1416f59b0* owner, Request_1416f59b0* request) throw();
void SetAnimationSkeletons(Owner_1416f59b0* owner, Created_1416f59b0* created) throw();
void hkbStateMachine_addState(void* target, int id, Inner_1416f59b0* inner, uint64_t tag) throw();

bool Owner_1416f59b0::RetrieveAndSetupSharedData_f(int id, Request_1416f59b0* request, void* target, void* extra, void* arg)
{
    request->created = BSSubBehaviorGraphSingleton_GetDataIfLoaded(DAT_145b03590, request, arg);
    if (!request->created)
        return false;
    SetupNewSharedData(this, request);
    SetAnimationSkeletons(this, request->created);
    Inner_1416f59b0* inner = request->created->inner;
    if (inner && target && extra)
        hkbStateMachine_addState(target, id, inner, inner->tagged & ~1ULL);
    return true;
}
}   // namespace f4m_1416f59b0

// @f4 0x1416f6160
// `anonymous namespace'::CompareBehaviorGraphSwapDataToSubBehaviorRoot   bsbehaviorgraphswapsingleton.cpp:220
namespace f4m_1416f6170 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0xc0];
	unsigned __int64 uc0;
};



unsigned char CompareBehaviorGraphSwapDataToSubBehaviorRoot_f(Object* apThis, unsigned __int64 auiArg1)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (v0->uc0 == auiArg1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1416f6170

// @f4 0x1416f6180
// <lambda_9f609f42a18d705985ccca5b40baa3d7>::<lambda_9f609f42a18d705985ccca5b40baa3d7>   bsbehaviorgraphswapsingleton.cpp:261
namespace f4m_1416f6190 {
void* lambda_9f609f42_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1416f6190

// @f4 0x1416f6190
// <lambda_9f609f42a18d705985ccca5b40baa3d7>::operator()   bsbehaviorgraphswapsingleton.cpp:257
namespace f4m_1416f61a0 {
extern "C" {
void* BShkbAnimationGraph_GetGraphTypeImpl(void* aObject);
void* BSTObjectArena_Reserve(void* aOwner);
extern void* BShkbAnimationGraph_GraphTypeName;
}

int lambda_9f609f42_op_call(void** aOwner, void** aObject)
{
    void* object = *aObject;
    if (object) {
        void* found = BShkbAnimationGraph_GetGraphTypeImpl(object);
        if (*(void**)found == BShkbAnimationGraph_GraphTypeName) {
            void* value = *aObject;
            void* slot = BSTObjectArena_Reserve(*aOwner);
            if (slot) {
                *(void**)slot = value;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1416f61a0

// @f4 0x1416f61f0
// `anonymous namespace'::CalculateStateIndexLookup   bsbehaviorgraphswapsingleton.cpp:976
namespace f4m_1416f6200 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0;
    int md8;
};

struct Object2
{
    uint8_t pad0[0x68];
    int32_t m68;
};

struct Object3
{
    int m0;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0xc0];
    void* mc0;
};

Object3* BSTObjectArena_Reserve_2(void*) throw();
void CalculateStateIndexLookup_f(Object4* apArg1, Object* __restrict apArg2, void* apArg3)
{
    if (apArg2)
    {
        int cur = 1;
        if (apArg2->md8 > cur)
        {
            __int64 cur2 = 8;
            int value6;
            do
            {
                Object2* sub = (Object2*)(*(void**)((uint8_t*)apArg2->md0 + cur2));
                value6 = sub->m68;
                if (value6 > 0)
                {
                    int value4 = value6;
                    Object3* result = (Object3*)BSTObjectArena_Reserve_2(apArg3);
                    if (result)
                    {
                        result->m0 = value4 - 1;
                    }
                    value6 = value4;
                }
                cur2 = cur2 + 8;
                cur = cur + 1;
            } while ((cur) < apArg2->md8);
        }
    }
    else
    {
        unsigned int cur3 = 0;
        if (apArg1->m10 > cur3)
        {
            do
            {
                Object5* sub2 = (Object5*)(((void**)apArg1->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]);
                if ((((void**)apArg1->m0)[((unsigned __int64)(unsigned int)cur3) * 9 + 1]) != 0 && sub2->mc0)
                {
                    Object3* result2 = (Object3*)BSTObjectArena_Reserve_2(apArg3);
                    if (result2 != 0)
                    {
                        result2->m0 = cur3;
                    }
                }
                cur3 = cur3 + 1;
            } while (((unsigned int)(cur3)) < apArg1->m10);
        }
    }
}
}   // namespace f4m_1416f6200

// @f4 0x1416f6c30
// `anonymous namespace'::AddStateMachineTemplateToMap   bsbehaviorgraphswapsingleton.cpp:1107
namespace f4m_1416f6c40 {
class hkbStateMachine;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

struct BSTDefaultScatterTable;

// `anonymous namespace'::AddStateMachineTemplateToMap (the anonymous namespace cannot be named in a matching symbol).
// src: PC_PDB_2019 0x1416f6c40
void AddStateMachineTemplateToMap_f(const BSTHashMap<unsigned short, hkbStateMachine*, BSTDefaultScatterTable>& arStoredMap,
                   hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& arIdToStateMachineTemplateMap)
{
    AddToIdMapFunctor kFunctor = {arIdToStateMachineTemplateMap};
    arStoredMap.ForEachImpl(kFunctor);
}
}   // namespace f4m_1416f6c40

// @f4 0x1416f6cf0
// <lambda_30b19b2aaf7f8f61bd6804fd792f26e0>::operator()   bsbehaviorgraphswapsingleton.cpp:1109
namespace f4m_1416f6d00 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned int, unsigned __int64);

unsigned int lambda_30b19b2a_op_call(Object* apThis, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert(apThis->u0, hkContainerHeapAllocator_s_alloc, (unsigned short)auiArg1, auiArg2);
	return 1;
}
}   // namespace f4m_1416f6d00

// @f4 0x1416f6d30
// <lambda_cfda2a668b2216812b2f75367c9ee202>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1416f6d40 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_cfda2a66_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416f6d40

// @f4 0x1416f6dc0
// <lambda_f72d7ad5025f27a61e92238616f817e0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1416f6dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f72d7ad5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416f6dd0

// @f4 0x1416f6e10
// <lambda_f72d7ad5025f27a61e92238616f817e0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1416f6e20 {
struct Object
{
    const void* dispatch;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct ObjectRegistry
{
    uint8_t storage;
};

struct RegistryOwner
{
    uint8_t ownerState[0x100];
    ObjectRegistry registry;
};

extern RegistryOwner* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(ObjectRegistry* registry, Object* object);

bool lambda_f72d7ad5(Object* const& entry)
{
    RegistryOwner* owner = DAT_1438ccfd0;
    Object* object = entry;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1416f6e20

// @f4 0x1416f6e70
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::Add<int>   bstobjectarena.h:195
namespace f4m_1416f6e80 {
struct Result0;
struct Object;

struct Result0
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_Reserve_2();

unsigned int BSTObjectArena_Add(Object* apThis, unsigned int auiArg1)
{
	Result0* r0 = BSTObjectArena_Reserve_2();
	Result0* v0 = r0;
	if (v0)
	{
	v0->u0 = (unsigned int)auiArg1;
	}
	return apThis->u38 - 1;
}
}   // namespace f4m_1416f6e80

// @f4 0x1416f6ea0
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::Add<BShkbAnimationGraph *>   bstobjectarena.h:195
namespace f4m_1416f6eb0 {
uint64_t BSTObjectArena_Reserve();

uint32_t BSTObjectArena_Add_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    *reinterpret_cast<uint64_t*>(callResult1) = arg2;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_1416f6eb0

// @f4 0x1416f6ed0
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::Add<SubgraphHandle>   bstarray.inl:629
namespace f4m_1416f6ee0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416f6ee0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTSmallArray with 32 bytes of local storage.
struct Unknown1416f6ee0SmallArray {
    Unknown1416f6ee0SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint64_t local[4];
    };
    BSTArrayBase base;
};

// Identifies a loaded behavior subgraph.  src: PC_PDB_2019 SubgraphHandle
struct SubgraphHandle {
    uint64_t ulHandle;
};

namespace {

// A behavior graph waiting to be swapped in.  src: PC_PDB_2019 (anonymous namespace)::BehaviorGraphSwapData (name)
struct BehaviorGraphSwapData {
    BehaviorGraphSwapData(SubgraphHandle aHandle) : Handle(aHandle), unk08(nullptr), unk40(false), unk41(false) {}

    SubgraphHandle Handle;
    void* unk08;
    Unknown1416f6ee0SmallArray unk10;
    bool unk40;
    bool unk41;
};

} // namespace

// BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1416f6ee0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<(anonymous namespace)::BehaviorGraphSwapData, BSTArrayHeapAllocator>::Add<SubgraphHandle>.
    // src: PC_PDB_2019 0x1416f6ee0
    uint32_t BSTArray_Add(SubgraphHandle aP0);
};

uint32_t Unknown1416f6ee0Array::BSTArray_Add(SubgraphHandle aP0)
{
    Unknown1416f6ee0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BehaviorGraphSwapData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BehaviorGraphSwapData*>(data) + index) BehaviorGraphSwapData(aP0);
    }
    return index;
}
}   // namespace f4m_1416f6ee0

// @f4 0x1416f6f70
// IDDQueueCollection::AddToQueue<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNoth   ideferreddeleter.h:479
namespace f4m_1416f6f80 {
class Object;
struct Arg2;

class Object
{

public:
	virtual unsigned char V0();
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int etMemContextS;
void QueueWithOverflow_Push(void*, unsigned __int64);
void CleanupQueue_CleanupNow(Arg2*, unsigned __int64);

void IDDQueueCollection_AddToQueue(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = apThis->V0();
	if ((unsigned char)r0)
	{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x73;
	QueueWithOverflow_Push(&apArg2->k80, auiArg1);
	etMemContextS = v0;
	return;
	}
	CleanupQueue_CleanupNow(apArg2, auiArg1);
}
}   // namespace f4m_1416f6f80

// @f4 0x1416f7070
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::ConstructItems<SubgraphHandle>   bstarray.inl:1352
namespace f4m_1416f7080 {
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

struct SubgraphHandle { unsigned __int64 value; };

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
public:
    BSTSmallArrayHeapAllocator() : capacityAndLocalFlag(0x80000000u) {}
};

namespace {
    struct BehaviorGraphSwapData {
        SubgraphHandle handle;
        unsigned __int64 graph;
        BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<32>> entries;
        unsigned short state;
        explicit BehaviorGraphSwapData(SubgraphHandle handle) : handle(handle), graph(0), state(0) {}
    };
}

template<> template<>
// src: PC_PDB_2019 0x1416f7080
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::ConstructItems<SubgraphHandle>(
    unsigned aiStartIndex, unsigned aiCount, SubgraphHandle aP0)
{
    BehaviorGraphSwapData* next = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BehaviorGraphSwapData(aP0);
}
}   // namespace f4m_1416f7080

// @f4 0x1416f7180
// Find<`anonymous namespace'::BehaviorGraphSwapData,bool __cdecl(A0x73c07e56::BehaviorGraphSwapData const &,SubgraphHandle const &),BSTArrayHeapAllocator,SubgraphHandle>   bstarrayalg.h:197
namespace f4m_1416f7190 {
struct Entry_1416f7190
{
    char data[0x48];
};

struct EntryArray_1416f7190
{
    Entry_1416f7190* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad;
    uint32_t size;              // 0x10
};

typedef bool (*Predicate_1416f7190)(Entry_1416f7190* entry, void* key);

uint32_t Find_f(EntryArray_1416f7190* array, void* key, uint32_t start, Predicate_1416f7190 pred)
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t size = array->size;
    for (uint32_t i = start; i < size && result == 0xFFFFFFFF; ++i)
    {
        Entry_1416f7190* base = array->data;
        if (pred(&base[i], key))
            result = i;
    }
    return result;
}
}   // namespace f4m_1416f7190

// @f4 0x1416f71f0
// Find<`anonymous namespace'::BehaviorGraphSwapData,bool __cdecl(A0x73c07e56::BehaviorGraphSwapData const &,hkbBehaviorGraph const *),BSTArrayHeapAllocator,hkbBehaviorGraph *>   bstarrayalg.h:197
namespace f4m_1416f7200 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7200
unsigned Find_1416f7200(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find_1416f7200<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace f4m_1416f7200

// @f4 0x1416f7260
// Find<`anonymous namespace'::BehaviorGraphSwapData,bool __cdecl(A0x73c07e56::BehaviorGraphSwapData const &,unsigned __int64),BSTArrayHeapAllocator,unsigned __int64>   bstarrayalg.h:197
namespace f4m_1416f7270 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace {
struct BehaviorGraphSwapData {
    unsigned char graphData[72];
};
}

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x1416f7270
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool SwapPredicate(const BehaviorGraphSwapData&, unsigned __int64);
template unsigned Find<BehaviorGraphSwapData, SwapPredicate, BSTArrayHeapAllocator, unsigned __int64>(
    const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>&, const unsigned __int64&, unsigned, SwapPredicate&);
}   // namespace f4m_1416f7270

// @f4 0x1416f73f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1505
namespace f4m_1416f7400 {
class hkbStateMachine;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


// The lambda passed to ForEach (captures the id map by reference): copy every entry into the Havok map.
struct AddToIdMapFunctor
{
    BSContainer::ForEachResult operator()(const unsigned short& arusID, hkbStateMachine* const& arpStateMachine) const
    {
        rIdToStateMachineTemplateMap.insert(arusID, arpStateMachine);
        return BSContainer::kContinue;
    }
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>& rIdToStateMachineTemplateMap;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, hkbStateMachine*, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<AddToIdMapFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x1416f7400
void BSTScatterTableBase_ForEachImpl(const TargetTable* apTable, const AddToIdMapFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_1416f7400

// @f4 0x1416f74a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:342
namespace f4m_1416f74b0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1416f74b0

// @f4 0x1416f75d0
// hkMemoryAllocator::_bufAlloc<int>   hkmemoryallocator.h:187
namespace f4m_1416f75e0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace f4m_1416f75e0

// @f4 0x1416f76d0
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapColl   bstarray.inl:43
namespace f4m_1416f76e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1416f76e0

// @f4 0x1416f7700
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1416f7710 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1416f7710

// @f4 0x1416f7740
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1416f7750 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416f7750

// @f4 0x1416f7780
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1416f7790 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1416f7790

// @f4 0x1416f78c0
// BSTSmallArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,1>::BSTSmallArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,1>   bstsmallarray.inl:129
namespace f4m_1416f78d0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1416f78d0

// @f4 0x1416f7900
// BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>::BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>   bsttuple.h:31
namespace f4m_1416f7910 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void SymbolMapCollection_ctor(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BSTTuple_ctor(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    SymbolMapCollection_ctor(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_1416f7910

// @f4 0x1416f7950
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue<`anonymous namespace'::GlobalTransitionDataQ   ideferreddeleter.h:513
namespace f4m_1416f7960 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142dc1928;   // CleanupQueue vftable
extern void* DAT_145b03598;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor(ItemQueue_140d261c0* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* CleanupQueue_ctor();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::CleanupQueue_ctor()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145b03598 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142dc1928;
    queue.Init();
    if (DAT_145a73d10)
        IDDQueueCollection_RegisterQueue(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_1416f7960

// @f4 0x1416f7a10
// BSTLocklessQueue::ObjMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>::ObjMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>
namespace f4m_1416f7a20 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1416f7a20

// @f4 0x1416f7a30
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>::ObjQueueBase<BSTLockle   bstlocklessqueue.h:386
namespace f4m_1416f7a40 {
struct GlobalTransitionDataQueueItem {
    void* object;

    GlobalTransitionDataQueueItem() : object(0) {}
};

struct GlobalTransitionDataPointerQueue {
    GlobalTransitionDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    GlobalTransitionDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add(GlobalTransitionDataPointerQueue* queue, GlobalTransitionDataQueueItem* item);

// src: Reasoned from the GlobalTransitionDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct GlobalTransitionDataObjectQueue {
    GlobalTransitionDataQueueItem data[64];
    GlobalTransitionDataPointerQueue queued;
    GlobalTransitionDataPointerQueue free;

    GlobalTransitionDataObjectQueue();
};

GlobalTransitionDataObjectQueue::GlobalTransitionDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &data[i]);
}
}   // namespace f4m_1416f7a40

// @f4 0x1416f7c40
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>   bstlocklessqueue.h:193
namespace f4m_1416f7c50 {
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>
// src: PDB 1.10.155
struct GlobalTransitionDataQueue
{
    void* QueueA[128];             // 0x000
    unsigned int uiQueueStart;     // 0x400
    unsigned char pad_0x404[0x7C]; // 0x404
    unsigned int uiQueueFetched;   // 0x480
    unsigned char pad_0x484[0x7C]; // 0x484
    unsigned int uiQueueEnd;       // 0x500
    unsigned char pad_0x504[0x7C]; // 0x504
    unsigned int uiQueueAlloced;   // 0x580
};

// memset  // src: PDB 1.10.155
void memset_f(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::
// PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>  // src: PDB 1.10.155
GlobalTransitionDataQueue* BSTLocklessQueue_PtrMultiProdCons_ctor(GlobalTransitionDataQueue* queue)
{
    memset_f((__int64)queue, 0, 0x400);
    queue->uiQueueStart = 0;
    queue->uiQueueEnd = 0;
    queue->uiQueueFetched = 0;
    queue->uiQueueAlloced = 0;
    return queue;
}
}   // namespace f4m_1416f7c50

// @f4 0x1416f7c80
// QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>::QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>   ideferreddeleter.h:261
namespace f4m_1416f7c90 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor(void* self);

struct _1416f7c90_Base {
    _1416f7c90_Base() { BSTLocklessQueue_ObjQueueBase_ctor(this); }
    uint8_t pad[0xe00];
};

struct _1416f7c90_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _1416f7c90_Lock() : threadId(0), lockCount(0) {}
};

struct _1416f7c90_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _1416f7c90_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _1416f7c90_Cls : public _1416f7c90_Base {
public:
    // src: reasoned name
    _1416f7c90_Cls();
private:
    _1416f7c90_Lock lock_;
    _1416f7c90_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_1416f7c90_Cls::_1416f7c90_Cls() : _1416f7c90_Base(), lock_(), sub_() {}
}   // namespace f4m_1416f7c90

// @f4 0x1416f8040
// BShkbAnimationGraphSwapData::BShkbAnimationGraphSwapData   bsbehaviorgraphswapsingleton.cpp:202
namespace f4m_1416f8050 {
extern void BSTArrayBase_ctor(uint64_t);
extern void BSTArrayHeapAllocator_ctor(void);

struct SwapDataFields {
  uint64_t field18;
  uint64_t field20;
  uint64_t field28;
};

int64_t BShkbAnimationGraphSwapData_ctor(int64_t argument1,uint64_t argument2)
{
  BSTArrayHeapAllocator_ctor();
  BSTArrayBase_ctor((uint64_t)(argument1 + 0x10));
  SwapDataFields* fields = (SwapDataFields*)(argument1 + 0x18);
  uint64_t* tail = (uint64_t*)(argument1 + 0x28);
  fields->field18 = 0;
  fields->field20 = 0;
  *tail = argument2;
  return argument1;
}
}   // namespace f4m_1416f8050

// @f4 0x1416f8080
// `anonymous namespace'::BehaviorGraphSwapData::BehaviorGraphSwapData   bsbehaviorgraphswapsingleton.cpp:134
namespace f4m_1416f8090 {
// Initialises the base record.  src: reasoned name
extern "C" void BSTArrayBase_ctor(void* aField);

// The object being constructed.  src: reasoned name
struct Self
{
    void* m_p0;                  // 0x00
    void* m_p8;                  // 0x08
    unsigned int m_u10;          // 0x10
    char pad014[0x24];
    char m_a38[0x08];            // 0x38
    unsigned char m_b40;         // 0x40
    unsigned char m_b41;         // 0x41
};

// Initialises the object from the source record.
// src: reasoned name
Self* BehaviorGraphSwapData_ctor(Self* self, void* a2)
{
    void* value = *(void**)a2;
    self->m_p8 = NULL;
    void** p0 = &self->m_p0;
    *p0 = value;
    self->m_u10 = 0x80000000;
    BSTArrayBase_ctor(self->m_a38);
    self->m_b40 = 0;
    self->m_b41 = 0;
    return self;
}
}   // namespace f4m_1416f8090

// @f4 0x1416f8310
// `anonymous namespace'::SymbolMapCollection::SymbolMapCollection
namespace f4m_1416f8320 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* SymbolMapCollection_ctor(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        HkAddReference(apArg2->m8);
    }
    apArg1->m8 = apArg2->m8;
    if (apArg2->m10 != 0)
    {
        HkAddReference(apArg2->m10);
    }
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1416f8320

// @f4 0x1416f83d0
// `anonymous namespace'::SymbolMapCollection::SymbolMapCollection
namespace f4m_1416f83e0 {
struct BufferEntry;

struct BufferRange
{
    BufferEntry* begin;
    BufferEntry* end;
    BufferEntry* capacityEnd;

    BufferRange* SymbolMapCollection_ctor_2();
};

BufferRange* BufferRange::SymbolMapCollection_ctor_2()
{
    begin = 0;
    end = 0;
    capacityEnd = 0;
    return this;
}
}   // namespace f4m_1416f83e0

// @f4 0x1416f83f0
// hkbSymbolIdMap::hkbSymbolIdMap
namespace f4m_1416f8400 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
	volatile unsigned int u1c;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	volatile unsigned int u2c;
};
extern void* DAT_142dc1748[];

Object* hkbSymbolIdMap_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dc1748;
	apThis->u1c = 0x80000000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1416f8400

// @f4 0x1416f8430
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::~BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCol   bstarray.inl:155
namespace f4m_1416f8440 {
// src: PC_PDB_2019 0x1416f8440
// BSTArray<BSTTuple<const hkbBehaviorGraph*, (anonymous)::SymbolMapCollection>, BSTSmallArrayHeapAllocator<32> >
// ::~BSTArray() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): destroys the elements, frees the storage and the
// BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is SymbolMapCollection_dtor).
struct SymbolMapCollection1416f8440
{
    ~SymbolMapCollection1416f8440() { SymbolMapCollection_dtor(); }
    void SymbolMapCollection_dtor();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection1416f8440>, BSTSmallArrayHeapAllocator<32> >;
}   // namespace f4m_1416f8440

// @f4 0x1416f84b0
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1416f84c0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_FUN_1416f84c0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_FUN_1416f84c0() throw();

    void BSTArray_DestructItems(uint32_t first, uint32_t count) throw();
};

Array_FUN_1416f84c0::~Array_FUN_1416f84c0() throw()
{
    if (data)
    {
        BSTArray_DestructItems(0, size);
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1416f84c0

// @f4 0x1416f8510
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1416f8520 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1416f8520

// @f4 0x1416f8630
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1416f8640 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_2(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1416f8640

// @f4 0x1416f8750
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_1416f8760 {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	~BSTObjectArena();

	__forceinline void PopPage()
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		this->Deallocate(head);
		head = n;
	}
	__forceinline void Clear()
	{
		for (; size; --size) {
			pBegin->~T();
			++pBegin;
			if (pBegin >= head->items + N)
				PopPage();
		}
		while (head)
			PopPage();
		nextLink = &head;
		tail = 0;
		pEnd = 0;
		pBegin = 0;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416f8760
template <>
GlobalTransitionArena::~BSTObjectArena()
{
	Clear();
	while (freePages) {
		Page* n = freePages->next;
		this->Deallocate(freePages);
		freePages = n;
	}
}
}   // namespace f4m_1416f8760

// @f4 0x1416f8ad0
// QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>::~QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>
namespace f4m_1416f8ae0 {
// QueueWithOverflow_dtor: runs BSTObjectArena_dtor_3 on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner_1416f8ae0 {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_3();
};

struct Object_1416f8ae0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner_1416f8ae0 part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor();
    void QueueWithOverflow_dtor();
};

void Object_1416f8ae0::QueueWithOverflow_dtor()
{
    part.BSTObjectArena_dtor_3();
    BSTLocklessQueue_ObjQueueBase_dtor();
}
}   // namespace f4m_1416f8ae0

// @f4 0x1416f8b00
// hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>::~hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1416f8b10 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement1416f8b10 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate_1416f8b10(hkArray<hkArrayElement1416f8b10>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace f4m_1416f8b10

// @f4 0x1416f8b70
// hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>::~hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1416f8b80 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1416f8b80

// @f4 0x1416f8ba0
// hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::~hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1416f8bb0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1416f8bb0

// @f4 0x1416f8bd0
// hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>::~hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1416f8be0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_3(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1416f8be0

// @f4 0x1416f8c00
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::~hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>   hkrefptr.inl:61
namespace f4m_1416f8c10 {
class hkClass;

class hkReferencedObject1416f8c10 {
public:
    virtual ~hkReferencedObject1416f8c10();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416f8c10 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416f8c10 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416f8c10(hkReferencedObject1416f8c10*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416f8c10* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416f8c10

// @f4 0x1416f8c60
// hkRefPtr<`anonymous namespace'::SubGraphCharacterPropertySymbolMap>::~hkRefPtr<`anonymous namespace'::SubGraphCharacterPropertySymbolMap>   hkrefptr.inl:61
namespace f4m_1416f8c70 {
class hkClass;

class hkReferencedObject1416f8c70 {
public:
    virtual ~hkReferencedObject1416f8c70();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416f8c70 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416f8c70 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416f8c70(hkReferencedObject1416f8c70*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416f8c70* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416f8c70

// @f4 0x1416f8cc0
// hkRefPtr<`anonymous namespace'::SubGraphEventSymbolMap>::~hkRefPtr<`anonymous namespace'::SubGraphEventSymbolMap>   hkrefptr.inl:61
namespace f4m_1416f8cd0 {
class hkClass;

class hkReferencedObject1416f8cd0 {
public:
    virtual ~hkReferencedObject1416f8cd0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416f8cd0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416f8cd0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416f8cd0(hkReferencedObject1416f8cd0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416f8cd0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416f8cd0

// @f4 0x1416f8d20
// hkRefPtr<`anonymous namespace'::SubGraphVariableSymbolMap>::~hkRefPtr<`anonymous namespace'::SubGraphVariableSymbolMap>   hkrefptr.inl:61
namespace f4m_1416f8d30 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1416f8d30

// @f4 0x1416f8d80
// hkRefPtr<hkbStateMachine>::~hkRefPtr<hkbStateMachine>   hkrefptr.inl:61
namespace f4m_1416f8d90 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_2(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1416f8d90

// @f4 0x1416f8de0
// BShkbAnimationGraphSwapData::~BShkbAnimationGraphSwapData
namespace f4m_1416f8df0 {
union RefCountWord {
    volatile long m_packed;
    struct {
        uint16_t m_count;
        uint16_t m_valid;
    };
};
class RefCounted {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    RefCountWord m_word;
};
struct ManagedArray {
    BSTArrayHeapAllocator m_alloc;
    BSTArrayBase m_base;
    RefCounted* m_p18;
    RefCounted* m_p20;
};
extern "C" void BSTArray_DestructItems(void* array, uint32_t begin, uint32_t count);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);

static __forceinline short DecrementRef(RefCountWord* word)
{
    long old, nw;
    do {
        old = word->m_packed;
        nw = (old & 0xFFFF0000l) | ((old - 1) & 0xFFFFl);
    } while (_InterlockedCompareExchange(&word->m_packed, nw, old) != old);
    return (short)(uint16_t)nw;
}

// Releases the two pointers and destroys the array.  src: reasoned name
void DestroyManagedArray(ManagedArray* self)
{
    RefCounted*& slot20 = self->m_p20;
    RefCounted* p20 = slot20;
    if (p20 != NULL && p20->m_word.m_valid != 0) {
        if (DecrementRef(&p20->m_word) == 0)
            p20->Release();
    }
    slot20 = NULL;

    RefCounted*& slot18 = self->m_p18;
    RefCounted* p18 = slot18;
    if (p18 != NULL && p18->m_word.m_valid != 0) {
        if (DecrementRef(&p18->m_word) == 0)
            p18->Release();
    }
    slot18 = NULL;

    if (self->m_alloc.data != NULL) {
        BSTArray_DestructItems(self, 0, self->m_base.size);
        self->m_alloc.Deallocate();
        self->m_base.size = 0;
    }
    BSTArrayBase_dtor(&self->m_base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1416f8df0

// @f4 0x1416f8ec0
// `anonymous namespace'::BehaviorGraphSwapData::~BehaviorGraphSwapData   bsbehaviorgraphswapsingleton.cpp:137
namespace f4m_1416f8ed0 {
uint64_t BSSubBehaviorGraphSingleton_RemoveSubGraph(uint64_t, uint64_t);
uint64_t BSTArray_dtor(uint64_t);

extern uint64_t DAT_145b03590;

uint64_t BehaviorGraphSwapData_dtor(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (value61 > 0) {
        const uint64_t value241 = DAT_145b03590;
        const uint64_t callResult311 = BSSubBehaviorGraphSingleton_RemoveSubGraph(value241, arg1);
    } else {
        const uint8_t value151 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
        if (!(value151 == 0)) {
            const uint64_t value241 = DAT_145b03590;
            const uint64_t callResult311 = BSSubBehaviorGraphSingleton_RemoveSubGraph(value241, arg1);
        }
    }
    return BSTArray_dtor(arg1 + 0x10);
}
}   // namespace f4m_1416f8ed0

// @f4 0x1416f9030
// hkbSymbolIdMap::~hkbSymbolIdMap
namespace f4m_1416f9040 {
class MemoryAllocator {
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char hkContainerHeapAllocator_s_alloc[];

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((MemoryAllocator*)hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

struct SubObject {
    uint8_t bytes[0x10];
};
extern void hkMapBase_clearAndDeallocate(SubObject* s, void* allocator);
extern void hkMapBase_dtor(SubObject* s);

class Holder : public hkBaseObject {
public:
    uint64_t unk08;
    HkArray<uint32_t> values;     // +0x10
    SubObject sub;                // +0x20
};

void hkbSymbolIdMap_dtor(Holder* self)
{
    hkMapBase_clearAndDeallocate(&self->sub, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&self->sub);
    self->values.~HkArray();
    self->hkBaseObject::~hkBaseObject();
}
}   // namespace f4m_1416f9040

// @f4 0x1416f90b0
// hkArrayBase<short>::operator new   hkarray.h:74
namespace f4m_1416f90c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkArrayBase_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416f90c0

// @f4 0x1416f90e0
// hkArrayBase<int>::operator new   hkarray.h:74
namespace f4m_1416f90f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkArrayBase_op_new_2()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416f90f0

// @f4 0x1416f9110
// hkPointerMap<int,short,hkContainerHeapAllocator>::operator new   hkpointermap.h:85
namespace f4m_1416f9120 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416f9120

// @f4 0x1416f9150
// hkbBehaviorGraph::GlobalTransitionData::operator new   hkbbehaviorgraph.h:248
namespace f4m_1416f9160 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraph_GlobalTransitionData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1416f9160

// @f4 0x1416f9180
// hkbSymbolIdMap::operator new   hkbsymbolidmap.h:22
namespace f4m_1416f9190 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbSymbolIdMap_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1416f9190

// @f4 0x1416f91c0
// hkbSymbolIdMap::operator delete   hkbsymbolidmap.h:22
namespace f4m_1416f91d0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbSymbolIdMap_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1416f91d0

// @f4 0x1416f9210
// BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1416f9220 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object2* BSTSmartPointer_op_assign(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg2->m0 != (void*)apArg1->m0)
    {
        void* value3 = apArg2->m0;
        void* value4 = apArg1->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            void* value2 = apArg1->m0;
            HkAddReference(apArg2->m0);
            value3 = value;
            value4 = value2;
        }
        apArg1->m0 = value3;
        if (value4 != 0)
        {
            HkRemoveReference(value4);
        }
    }
    return apArg1;
}
}   // namespace f4m_1416f9220

// @f4 0x1416f92a0
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator=   hkrefptr.inl:73
namespace f4m_1416f92b0 {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject_1416f92b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct hkRefPtr_1416f92b0
{
    void hkRefPtr_op_assign(const hkRefPtr_1416f92b0& other);

    hkReferencedObject_1416f92b0* object;
};

// operator=: takes a reference to the other object, drops the old one.
void hkRefPtr_1416f92b0::hkRefPtr_op_assign(const hkRefPtr_1416f92b0& other)
{
    if (other.object)
        other.object->AddReference();
    if (object)
        object->RemoveReference();
    object = other.object;

}
}   // namespace f4m_1416f92b0

// @f4 0x1416f9340
// hkRefPtr<hkbStateMachine>::operator=   hkrefptr.inl:109
namespace f4m_1416f9350 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1416f9350

// @f4 0x1416f9750
// BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>::`scalar deleting destructor'
namespace f4m_1416f9760 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void SymbolMapCollection_dtor(void*, int);

void* BSTTuple_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    SymbolMapCollection_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1416f9760

// @f4 0x1416f97b0
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::`scalar deleting destructor'
namespace f4m_1416f97c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CleanupQueue_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CleanupQueue_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416f97c0

// @f4 0x1416f9810
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::`scalar deleting destructor'
namespace f4m_1416f9820 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416f9820 {
    hkRefPtr_1416f9820& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1416f9820& hkRefPtr_1416f9820::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_1416f9820

// @f4 0x1416f9880
// BSBehaviorGraphSwapSingleton::`scalar deleting destructor'
namespace f4m_1416f9890 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSBehaviorGraphSwapSingleton (src: RTTI)
struct BSBehaviorGraphSwapSingleton {
    const void* const* vtable;
    const void* const* vtableIBehaviorGraphSymbolSwapSingleton;
};

// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6B@
extern const void* const DAT_142dc17f8[];
// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6BIBehaviorGraphSymbolSwapSingleton@@@
extern const void* const DAT_142dc1818[];
extern void* DAT_145a58600;
void IBehaviorGraphSymbolSwapSingleton_dtor(void* object);
void IBehaviorGraphSwapSingleton_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSBehaviorGraphSwapSingleton vtable)
BSBehaviorGraphSwapSingleton* BSBehaviorGraphSwapSingleton_ScalarDeletingDestructor(BSBehaviorGraphSwapSingleton* object, uint32_t flags)
{
    object->vtable = DAT_142dc17f8;
    object->vtableIBehaviorGraphSymbolSwapSingleton = DAT_142dc1818;
    DAT_145a58600 = 0;
    IBehaviorGraphSymbolSwapSingleton_dtor(&object->vtableIBehaviorGraphSymbolSwapSingleton);
    IBehaviorGraphSwapSingleton_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1416f9890

// @f4 0x1416f9910
// BShkbAnimationGraphSwapData::`scalar deleting destructor'
namespace f4m_1416f9920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BShkbAnimationGraphSwapData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BShkbAnimationGraphSwapData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BShkbAnimationGraphSwapData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416f9920

// @f4 0x1416f9970
// `anonymous namespace'::BehaviorGraphSwapData::`scalar deleting destructor'
namespace f4m_1416f9980 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b03590;
void* BSTArray_dtor(void*);
void* BSSubBehaviorGraphSingleton_RemoveSubGraph(void*, Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BehaviorGraphSwapData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m40 > 0 || apArg1->m41 != 0)
    {
        BSSubBehaviorGraphSingleton_RemoveSubGraph(DAT_145b03590, apArg1);
    }
    BSTArray_dtor(&apArg1->m10);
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
}   // namespace f4m_1416f9980

// @f4 0x1416f99f0
// hkbBehaviorGraph::GlobalTransitionData::`scalar deleting destructor'
namespace f4m_1416f9a00 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbBehaviorGraph_GlobalTransitionData_dtor(hkReferencedObject* self);

void* hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkbBehaviorGraph_GlobalTransitionData_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x60);
    }
    return self;
}
}   // namespace f4m_1416f9a00

// @f4 0x1416f9a50
// IBehaviorGraphSwapSingleton::`scalar deleting destructor'
namespace f4m_1416f9a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void IBehaviorGraphSwapSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IBehaviorGraphSwapSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IBehaviorGraphSwapSingleton_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416f9a60

// @f4 0x1416f9ab0
// IBehaviorGraphSymbolSwapSingleton::`scalar deleting destructor'
namespace f4m_1416f9ac0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void IBehaviorGraphSymbolSwapSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IBehaviorGraphSymbolSwapSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IBehaviorGraphSymbolSwapSingleton_dtor(apArg1, apArg2);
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
}   // namespace f4m_1416f9ac0

// @f4 0x1416f9b10
// `anonymous namespace'::SubGraphCharacterPropertySymbolMap::`scalar deleting destructor'
namespace f4m_1416f9b20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphCharacterPropertySymbolMap_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace f4m_1416f9b20

// @f4 0x1416f9b70
// `anonymous namespace'::SubGraphEventSymbolMap::`scalar deleting destructor'
namespace f4m_1416f9b80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphEventSymbolMap_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace f4m_1416f9b80

// @f4 0x1416f9bd0
// `anonymous namespace'::SubGraphVariableSymbolMap::`scalar deleting destructor'
namespace f4m_1416f9be0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphVariableSymbolMap_scalar_deleting_destructor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace f4m_1416f9be0

// @f4 0x1416f9c30
// hkbSymbolIdMap::`scalar deleting destructor'
namespace f4m_1416f9c40 {
struct Object_1416f9c40;
struct Object2_1416f9c40;
struct Object3_1416f9c40;

struct Object_1416f9c40
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
};

struct Object2_1416f9c40
{
    uint8_t pad0[0x58];
    Object3_1416f9c40* m58; // +0x58
};

struct Object3_1416f9c40
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkbSymbolIdMap_dtor(void*, int);

void* hkbSymbolIdMap_scalar_deleting_destructor(Object_1416f9c40* apArg1, int apArg2)
{
    hkbSymbolIdMap_dtor(apArg1, apArg2);
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2_1416f9c40* result2 = (Object2_1416f9c40*)((Object2_1416f9c40*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace f4m_1416f9c40

// @f4 0x1416f9cc0
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_1416f9cd0 {
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c62ea8[];

// src: PDB 1.10.155
struct SubGraphCharacterPropertySymbolMap;

// src: PDB 1.10.155
struct SymbolMapCollection {
    void* spEventSymbolMap;
    void* spVariableSymbolMap;
    SubGraphCharacterPropertySymbolMap* spCharacterPropertySymbolMap;
};

// src: PDB 1.10.155
struct SymbolMapTuple {
    const void* First;
    SymbolMapCollection Second;
};

extern "C" void SymbolMapCollection_ctor(SymbolMapCollection* dest, const SymbolMapCollection& src);

// src: PDB 1.10.155
struct SmallArrayCore {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    union {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[40];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
struct SymbolMapArray : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
};

uint32_t BSTArray_Add_2(SymbolMapArray* thisPtr, const SymbolMapTuple& value)  // src: PDB 1.10.155
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(thisPtr);
    uint32_t index = thisPtr->BSTArrayBase::AddUninitialized(
        functor, thisPtr->ExtendedBuffer.Core.uiAllocSize, sizeof(SymbolMapTuple));
    *reinterpret_cast<const void**>(&functor) = DAT_142c496c8;
    if (index != 0xFFFFFFFFu)
    {
        SmallArrayCore& core = thisPtr->ExtendedBuffer.Core;
        void* storage = core.uiUsingInternalBuffer ? static_cast<void*>(&core.Buffer) : core.Buffer.pExternal;
        SymbolMapTuple* element = reinterpret_cast<SymbolMapTuple*>(
            static_cast<unsigned char*>(storage) + index * sizeof(SymbolMapTuple));
        if (element != nullptr)
        {
            element->First = value.First;
            SymbolMapCollection_ctor(&element->Second, value.Second);
        }
    }
    return index;
}
}   // namespace f4m_1416f9cd0

// @f4 0x1416f9d60
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1416f9d70 {
void* BSTObjectArena_Reserve_2(void*, void*);

int BSTObjectArena_Add_3(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_1416f9d70

// @f4 0x1416f9d90
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_1416f9da0 {
class Shared_1416f9da0
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref_1416f9da0
{
    Shared_1416f9da0* object;
};

struct Pool_1416fc080
{
    char pad00[0x30];
    int count;                      // 0x30
};

void* PoolAlloc_1416fc080(Pool_1416fc080* pool);

int BSTObjectArena_Add_4(Pool_1416fc080* pool, Ref_1416f9da0* ref)
{
    Ref_1416f9da0* slot = (Ref_1416f9da0*)PoolAlloc_1416fc080(pool);
    if (slot)
    {
        Shared_1416f9da0* p = ref->object;
        if (p)
            p->AddRef();
        slot->object = ref->object;
    }
    return pool->count - 1;
}
}   // namespace f4m_1416f9da0

// @f4 0x1416f9df0
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::Add   ideferreddeleter.h:541
namespace f4m_1416f9e00 {
// CleanupQueue_Add: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_Push(void* object, void* argument);
extern __declspec(thread) int etMemContextS;

void CleanupQueue_Add(char* object, void* argument)
{
    int previous = etMemContextS;
    etMemContextS = 0x73;
    QueueWithOverflow_Push(object + 0x80, argument);
    etMemContextS = previous;
}
}   // namespace f4m_1416f9e00

// @f4 0x1416f9e40
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_1416f9e50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1416f9e50 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1416f9e50(LockFreePointerRing1416f9e50* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1416f9e50

// @f4 0x1416f9f00
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_1416f9f10 {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c62ea8[];

uint64_t BSTArray_AddUninitialized(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c62ea8);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((arg1 + 0x28), reinterpret_cast<uintptr_t>(&localState1), (value1 & ~(1u << 31)), 0x20);
    return callResult1;
}
}   // namespace f4m_1416f9f10

// @f4 0x1416f9f40
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1416f9f50 {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_BehaviorGraphSwapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace f4m_1416f9f50

// @f4 0x1416f9f80
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>::AllocAndProduce   bstlocklessqueue.h:358
namespace f4m_1416f9f90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1416f9f90;
struct Object2_1416f9f90;
struct Object3_1416f9f90;

struct Object_1416f9f90
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2_1416f9f90
{
    void* m0; // +0x0
};

struct Object3_1416f9f90
{
    void* m0; // +0x0
};


void* BSTLocklessQueue_PtrMultiProdCons_Add(void*, Object3_1416f9f90*);
Object3_1416f9f90* BSTLocklessQueue_PtrMultiProdCons_Next(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTrans in the 2019 PC symbols; placeholder name kept (template: BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionD)
bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce(Object_1416f9f90* apArg1, Object2_1416f9f90* apArg2)
{
    Object3_1416f9f90* result = (Object3_1416f9f90*)(BSTLocklessQueue_PtrMultiProdCons_Next(&apArg1->m800, apArg2));
    if (result == 0)
    {
        return 0;
    }
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (result->m0 != 0)
    {
        HkRemoveReference(result->m0);
    }
    result->m0 = apArg2->m0;
    BSTLocklessQueue_PtrMultiProdCons_Add(&apArg1->m200, result);
    return true;
}
}   // namespace f4m_1416f9f90

// @f4 0x1416fa0a0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1416fa0b0 {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin_1416fa0b0();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin_1416fa0b0()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace f4m_1416fa0b0

// @f4 0x1416fa110
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1416fa120 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1416fa120

// @f4 0x1416fa200
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanNextItem   ideferreddeleter.h:634
namespace f4m_1416fa210 {
// src: PC_PDB_2019 0x141719aa0

class hkbBehaviorGraph;

class BSTSmartPointerHavokRefCount {};

union RefCountWord {
    uint32_t value;
    struct Halves {
        uint16_t count;
        uint16_t lockFlag;
    } halves;
};

typedef volatile long InterlockedLong;

class hkbBehaviorGraphImpl {
public:
    void** vtable;
    RefCountWord refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;

    void release()
    {
        hkbBehaviorGraphImpl* graph = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
        if (graph != 0 && graph->refCount.halves.lockFlag != 0) {
            uint32_t newCount = 0;
            for (;;) {
                const uint32_t oldCount = graph->refCount.value;
                newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&graph->refCount.value),
                                                static_cast<long>(newCount), static_cast<long>(oldCount))
                    == static_cast<long>(oldCount))
                    break;
            }
            if ((newCount & 0xffffu) == 0) {
                typedef void(__fastcall* DestroyFn)(hkbBehaviorGraphImpl*);
                hkbBehaviorGraphImpl* target = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
                (reinterpret_cast<DestroyFn>(target->vtable[3]))(target);
            }
        }
    }
};

template <class T, size_t N>
struct QueueWithOverflow {};

class CleanupQueue {
public:
    uint8_t padding[128];
    QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, 64> ItemQueue;

    bool CleanNextItem();
};

bool QueueWithOverflow_Pop(void* queue, void* item);

// src: PC_PDB_2019 0x141719aa0
bool CleanupQueue_CleanNextItem(CleanupQueue* self)
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> topItem;
    topItem.pPtr = 0;
    const bool popped = QueueWithOverflow_Pop(&self->ItemQueue, &topItem);
    topItem.release();
    return popped;
}
}   // namespace f4m_1416fa210

// @f4 0x1416fa290
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupNow   ideferreddeleter.h:553
namespace f4m_1416fa2a0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    };
};

// The no-op policies of a cleanup queue.
class DoNothingCleanupPolicy {
public:
    template <class T> void Cleanup(T& arItem) {}
};
class DoNothingProcessPolicy {
public:
    template <class T> void Process(T& arItem) {}
};
class DoNothingPostCleanupPolicy {
public:
    void PostCleanup() {}
};

namespace {
// The queue policy of the behavior-graph swap singleton: its items are global transition data.
struct GlobalTransitionDataQueuePolicy {
    typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> ItemType;
};
}

// A queue of items to clean up later, built from four policies.
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
class CleanupQueue {
public:
    typedef typename QueuePolicy::ItemType ItemType;

    ProcessPolicy ItemProcessPolicy;
    PostCleanupPolicy ItemPostCleanupPolicy;

private:
    void CleanupNow(const ItemType& aItem);
    __declspec(nothrow) __forceinline void ProcessItem(const ItemType& aItem)
    {
        // An empty item that is then assigned, not a copy: the assignment's release of the old (null) pointer is
        // what leaves the game's padding before the pointer is stored.
        ItemType aprocessedItem;
        aprocessedItem = aItem;
        ItemType& rItem = aprocessedItem;
        ItemProcessPolicy.Process(rItem);
    }
};

// src: PC_PDB_2019 0x1416fa2a0
template <class QueuePolicy, class CleanupPolicy, class ProcessPolicy, class PostCleanupPolicy>
void CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>::CleanupNow(const ItemType& aItem)
{
    MemoryContextScope Context(0x73);
    ProcessItem(aItem);
}

template class CleanupQueue<GlobalTransitionDataQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>;
}   // namespace f4m_1416fa2a0

// @f4 0x1416fa360
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_1416fa370 {
struct ReferencedObject;
struct EntryReferences
{
    ReferencedObject* first;
    ReferencedObject* second;
    ReferencedObject* third;
};

struct ReferenceEntry
{
    uint64_t key;
    EntryReferences references;
};

union ReferenceStorage
{
    ReferenceEntry inlineEntry;
    ReferenceEntry* allocation;
};

struct ReferenceArray
{
    uint32_t capacityAndFlags;
    ReferenceStorage storage;
    uint32_t count;

    ReferenceEntry* Data(uint32_t usesInlineStorage)
    {
        ReferenceEntry* data = &storage.inlineEntry;
        if (!usesInlineStorage)
            data = storage.allocation;
        return data;
    }
};

void SymbolMapCollection_dtor(EntryReferences* references);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ReferenceArray* array);

void BSTArray_Clear(ReferenceArray* array, bool releaseStorage)
{
    const uint32_t usesInlineStorage = array->capacityAndFlags >> 31;
    if (array->Data(usesInlineStorage))
    {
        const uint32_t count = array->count;
        ReferenceEntry* entry = array->Data(usesInlineStorage);
        if (count)
        {
            size_t remaining = count;
            do
            {
                SymbolMapCollection_dtor(&entry->references);
                ++entry;
            }
            while (--remaining);
        }
        if (releaseStorage)
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_1416fa370

// @f4 0x1416fa3f0
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1416fa400 {
// BSTArray_Clear_2: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_Clear_2(bool release);
    void BSTArray_DestructItems(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_Clear_2(bool release)
{
    if (allocator.data)
    {
        BSTArray_DestructItems(0, base.size);
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1416fa400

// @f4 0x1416fa430
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1416fa440 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1416fa440

// @f4 0x1416fa580
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1416fa590 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear_2(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1416fa590

// @f4 0x1416fa6d0
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_1416fa6e0 {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	void Clear(bool abFreeMemory);

	__forceinline void PopPage(bool abFreeMemory)
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		if (abFreeMemory) {
			this->Deallocate(head);
		} else {
			head->next = freePages;
			freePages = head;
		}
		head = n;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416fa6e0
template <>
void GlobalTransitionArena::Clear(bool abFreeMemory)
{
	for (; size; --size) {
		pBegin->~hkRefPtr();
		++pBegin;
		if (pBegin >= head->items + 256)
			PopPage(abFreeMemory);
	}
	while (head)
		PopPage(abFreeMemory);
	nextLink = &head;
	tail = 0;
	pEnd = 0;
	pBegin = 0;
	if (abFreeMemory) {
		while (freePages) {
			Page* n = freePages->next;
			this->Deallocate(freePages);
			freePages = n;
		}
	}
}
}   // namespace f4m_1416fa6e0

// @f4 0x1416fa860
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_1416fa870 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1416fa870

// @f4 0x1416fa8a0
// `anonymous namespace'::BehaviorGraphSwapData::Clear   bsbehaviorgraphswapsingleton.cpp:153
namespace f4m_1416fa8b0 {
// src: PC_PDB_2019 0x1416fa8b0
// void (anonymous)::BehaviorGraphSwapData::Clear() (BSAnimation/BSBehaviorGraphSwapSingleton.cpp): removes the swapped
// sub-graph from the sub-behaviour graph singleton, forgets it, clears the symbol maps and the active flag.

class hkbBehaviorGraph;

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The swap singleton's symbol map set (anonymous namespace in the original; its destructor is SymbolMapCollection_dtor).
struct SymbolMapCollection1416f8440
{
    ~SymbolMapCollection1416f8440() { SymbolMapCollection_dtor(); }
    void SymbolMapCollection_dtor();

    char data[0x18];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

// src: PC_PDB_2019 (BSSubBehaviorGraphSingleton)
class BSSubBehaviorGraphSingleton
{
public:
    void RemoveSubGraph(const SubgraphHandle& arHandle);
};

extern BSSubBehaviorGraphSingleton* DAT_145b03590;   // BSSubBehaviorGraphSingleton::pinstanceS

// The swap data (anonymous namespace in the original; reduced).
struct BehaviorGraphSwapData1416fa8b0
{
    void BehaviorGraphSwapData_Clear();   // Clear

    SubgraphHandle hSubGraph;                                                                            // 00
    void* pGraph;                                                                                         // 08
    BSTArray<BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection1416f8440>, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
    bool bLoaded;                                                                                         // 40
    bool bActive;                                                                                         // 41
};

void BehaviorGraphSwapData1416fa8b0::BehaviorGraphSwapData_Clear()
{
    DAT_145b03590->RemoveSubGraph(hSubGraph);
    hSubGraph.uiHandle = 0;
    pGraph = 0;
    SymbolMapsA.Clear(true);
    bActive = false;
}
}   // namespace f4m_1416fa8b0

// @f4 0x1416fa960
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1416fa970 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for uint (4 bytes, read from the page size).  src: reasoned
struct UintItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<UintItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<UintItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1416fa970

// @f4 0x1416fa9f0
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1416faa00 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1416faa00

// @f4 0x1416faa80
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_1416faa90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};


void* BSTObjectArena_RemoveHeadPage(Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_2(Object* apArg1, unsigned char apArg2)
{
    Object2* value2 = apArg1->m28;
    if (apArg1->m28->m0 != 0)
    {
        void* value = apArg1->m28;
        HkRemoveReference(apArg1->m28->m0);
        value2 = (Object2*)value;
    }
    value2->m0 = 0;
    Object3* value3 = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if ((void*)apArg1->m28 >= (void*)&value3->m800)
    {
        BSTObjectArena_RemoveHeadPage(apArg1, apArg2);
    }
    --apArg1->m30;
}
}   // namespace f4m_1416faa90

// @f4 0x1416fab80
// BSTArray<BSTTuple<hkbBehaviorGraph const *,`anonymous namespace'::SymbolMapCollection>,BSTSmallArrayHeapAllocator<32> >::DestructItems   bstarray.inl:1452
namespace f4m_1416fab90 {
struct SlotEntry_1416fab90
{
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
};

struct SlotArrayHeader_1416fab90
{
    uint32_t flags;                   
    uint32_t unk04;                   
    SlotEntry_1416fab90* heapEntries; 
};

static inline SlotEntry_1416fab90* GetSlotEntries_1416fab90(SlotArrayHeader_1416fab90* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry_1416fab90*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void SymbolMapCollection_dtor(uint64_t* value);

void BSTArray_DestructItems_2(SlotArrayHeader_1416fab90* header, uint32_t index, uint32_t count)
{
    SlotEntry_1416fab90* entry = &GetSlotEntries_1416fab90(header)[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        SymbolMapCollection_dtor(&entry->unk08);
        ++entry;
    }
}
}   // namespace f4m_1416fab90

// @f4 0x1416fabd0
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1416fabe0 {
struct SubgraphHandle {
    uint64_t handleLow;
    uint64_t handleHigh;
};

struct BSSubBehaviorGraphSingleton {
    void RemoveSubGraph(const SubgraphHandle& aHandle);
};

struct SymbolMapEntry {
    uint64_t key;
    uint8_t symbolMap[0x18];
};

struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t pad04;
    SymbolMapEntry* data;
    uint8_t inlineStorage[0x18];
};

extern BSSubBehaviorGraphSingleton* DAT_145b03590;
void SymbolMapCollection_dtor(void* apSymbolMap);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace {
struct BehaviorGraphSwapData {
    SubgraphHandle handle;                      // 0x00
    BSTSmallArrayHeapAllocatorCore allocator;   // 0x10
    BSTArrayBase arrayBase;                     // 0x38
    uint32_t pad3C;                             // 0x3C
    uint8_t swapState;                          // 0x40
    uint8_t swapFlag;                           // 0x41
    uint8_t pad42[6];                           // 0x42

    void Destroy()
    {
        if (swapState > 0 || swapFlag != 0) {
            DAT_145b03590->RemoveSubGraph(handle);
        }
        SymbolMapEntry* block = (allocator.capacityAndFlags >> 31)
            ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
            : allocator.data;
        if (block) {
            uint32_t count = arrayBase.size;
            SymbolMapEntry* entry = (allocator.capacityAndFlags >> 31)
                ? reinterpret_cast<SymbolMapEntry*>(&allocator.data)
                : allocator.data;
            for (uint32_t i = 0; i < count; ++i) {
                SymbolMapCollection_dtor(entry[i].symbolMap);
            }
            allocator.Deallocate();
            arrayBase.size = 0;
        }
        BSTArrayBase_dtor(&arrayBase);
    }
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1416fabe0
void BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BehaviorGraphSwapData* item = static_cast<BehaviorGraphSwapData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        item->Destroy();
        ++item;
    }
}
}   // namespace f4m_1416fabe0

// @f4 0x1416fade0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:301
namespace f4m_1416fadf0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1416fadf0

// @f4 0x1416fae40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:1133
namespace f4m_1416fae50 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(destination, &found->value);
    return result;
}
}   // namespace f4m_1416fae50

// @f4 0x1416faf20
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::GetName   ideferreddeleter.h:579
namespace f4m_1416faf30 {
extern char DAT_142dc1840;

class BGSProcedureRangeExecState
{
public:
    const void* CleanupQueue_GetName() const;
};

const void* BGSProcedureRangeExecState::CleanupQueue_GetName() const
{
    return &DAT_142dc1840;
}
}   // namespace f4m_1416faf30

// @f4 0x1416faf30
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_1416faf40 {
uint32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x500);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x400);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace f4m_1416faf40

// @f4 0x1416faf50
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_1416faf60 {
uint32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x700);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x600);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace f4m_1416faf60

// @f4 0x1416faf70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:171
namespace f4m_1416faf80 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1416faf80

// @f4 0x1416faf90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:171
namespace f4m_1416fafa0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied_2(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1416fafa0

// @f4 0x1416fafb0
// GetPtr   bstsmartpointer.h:74
namespace f4m_1416fafc0 {
__int64 GetPtr_f(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1416fafc0

// @f4 0x1416fafc0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<hkbAnimationBindingWith   bsthashmap.h:394
namespace f4m_1416fafd0 {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTSmartPointer_op_assign(void* target, uint8_t* field);

void BSTHashMapBase_GetValue(void* object, Node* const& node, void* target)
{
    if (node == nullptr)
        return;
    BSTSmartPointer_op_assign(target, &node->unknown008);
}
}   // namespace f4m_1416fafd0

// @f4 0x1416fafe0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<B   bstscattertable.h:1369
namespace f4m_1416faff0 {
struct Node
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTSmartPointer_op_assign(void* target, uint8_t* field);

void BSTScatterTableBase_GetValueImpl(void* object, Node* const& node, void* target)
{
    if (node == nullptr)
        return;
    BSTSmartPointer_op_assign(target, &node->unknown008);
}
}   // namespace f4m_1416faff0

// @f4 0x1416fb000
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems   ideferreddeleter.h:586
namespace f4m_1416fb010 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_1416fb010

// @f4 0x1416fb040
// DoNothingProcessPolicy<`anonymous namespace'::GlobalTransitionDataQueuePolicy>::HasItems   ideferreddeleter.h:410
namespace f4m_1416fb050 {
// Always false (a trivial override).
bool DoNothingProcessPolicy_HasItems()
{
    return false;
}
}   // namespace f4m_1416fb050

// @f4 0x1416fb050
// QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>::HasItems   ideferreddeleter.h:326
namespace f4m_1416fb060 {
// 128-slot ring buffer shared between threads; the indices are volatile shared state.
struct Queue_1416fb060
{
    bool QueueWithOverflow_HasItems() const;

    int Count() const
    {
        int w = writeIndex & 0x7f;
        int r = readIndex & 0x7f;
        return w >= r ? w - r : w - r + 0x80;
    }

    char pad000[0x600];
    volatile uint32_t readIndex;     // 0x600
    char pad604[0x700 - 0x604];
    volatile uint32_t writeIndex;    // 0x700
    char pad704[0xe38 - 0x704];
    uint32_t extra;                  // 0xe38
};

bool Queue_1416fb060::QueueWithOverflow_HasItems() const
{
    bool has = Count() > 0;
    if (!has)
        has = extra != 0;
    return has;
}
}   // namespace f4m_1416fb060

// @f4 0x1416fb090
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:215
namespace f4m_1416fb0a0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_1416fb0a0

// @f4 0x1416fb0b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy   bstscattertable.h:213
namespace f4m_1416fb0c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1416fb0c0

// @f4 0x1416fb0c0
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_1416fb0d0 {
extern unsigned char DAT_145b035c0[];
extern void* DAT_145b03598;
void* CleanupQueue_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145b03598 == 0)
    {
        DAT_145b03598 = CleanupQueue_ctor(DAT_145b035c0);
    }
}
}   // namespace f4m_1416fb0d0

// @f4 0x1416fb130
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBu   bstsingleton.h:101
namespace f4m_1416fb140 {
extern unsigned char DAT_145b035c0[];
extern void* DAT_145b03598;
void* CleanupQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145b03598 == 0)
    {
        DAT_145b03598 = CleanupQueue_ctor(DAT_145b035c0);
    }
}
}   // namespace f4m_1416fb140

// @f4 0x1416fb1a0
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ItemCount   ideferreddeleter.h:595
namespace f4m_1416fb1b0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_1416fb1b0

// @f4 0x1416fb1d0
// DoNothingProcessPolicy<`anonymous namespace'::GlobalTransitionDataQueuePolicy>::ItemCount   ideferreddeleter.h:414
namespace f4m_1416fb1e0 {
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_ItemCount()
{
    return 0;
}
}   // namespace f4m_1416fb1e0

// @f4 0x1416fb1e0
// QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_1416fb1f0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount() const;
};

int Owner::QueueWithOverflow_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_1416fb1f0

// @f4 0x1416fb210
// BSTSingletonSDM<CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416fb220 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b03598;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM() {
    if (DAT_145b03598) {
        DAT_145b03598->Destroy(false);
        DAT_145b03598 = nullptr;
    }
}
}   // namespace f4m_1416fb220

// @f4 0x1416fb240
// BSTSingletonSDM<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416fb250 {
// BSBehaviorGraphSwapSingleton: the singleton object (destroyed through its virtual destructor).
class BSBehaviorGraphSwapSingleton {
public:
    virtual ~BSBehaviorGraphSwapSingleton();
};

extern BSBehaviorGraphSwapSingleton* g_145a58600;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSBehaviorGraphSwapSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDM::KillSDM()
{
    if (g_145a58600) {
        g_145a58600->~BSBehaviorGraphSwapSingleton();
        g_145a58600 = nullptr;
    }
}
}   // namespace f4m_1416fb250

// @f4 0x1416fb270
// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBu   bstsingleton.h:128
namespace f4m_1416fb280 {
struct GlobalService {
    virtual void Destroy(unsigned flags);
};

extern "C" GlobalService* DAT_145b03598;

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_145b03598) {
        DAT_145b03598->Destroy(0);
        DAT_145b03598 = 0;
    }
}
}   // namespace f4m_1416fb280

// @f4 0x1416fb2a0
// BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416fb2b0 {
// BSBehaviorGraphSwapSingleton: the singleton object (destroyed through its virtual destructor).
class BSBehaviorGraphSwapSingleton {
public:
    virtual ~BSBehaviorGraphSwapSingleton();
};

extern BSBehaviorGraphSwapSingleton* g_145a58600;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton,BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>
struct BSBehaviorGraphSwapSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSBehaviorGraphSwapSingletonSDMBase::KillSDM()
{
    if (g_145a58600) {
        g_145a58600->~BSBehaviorGraphSwapSingleton();
        g_145a58600 = nullptr;
    }
}
}   // namespace f4m_1416fb2b0

// @f4 0x1416fb2f0
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1416fb300 {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_BehaviorGraphSwapDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace f4m_1416fb300

// @f4 0x1416fb320
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_1416fb330 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1416fb330 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1416fb330(LockFreePointerRing1416fb330* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1416fb330

// @f4 0x1416fb3d0
// BSTEventSource<BSSubGraphActivationUpdate>::Notify   bstevent.h:207
namespace f4m_1416fb3e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1416fb3e0Functor {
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
        Unknown1416fb3e0Functor functor;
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

class UnknownEvent1416fb3e0;
class Unknown1416fb3e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1416fb3e0 {
public:
    virtual ~UnknownSink1416fb3e0();
    virtual int ProcessEvent(const UnknownEvent1416fb3e0* event, Unknown1416fb3e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1416fb3e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1416fb3e0*> sinks;
    BSTArray<UnknownSink1416fb3e0*> pendingRegisters;
    BSTArray<UnknownSink1416fb3e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent1416fb3e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1416fb3e0::BSTEventSource_Notify(const UnknownEvent1416fb3e0* event)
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
}   // namespace f4m_1416fb3e0

// @f4 0x1416fb730
// QueueWithOverflow<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64>::Pop   ideferreddeleter.h:294
namespace f4m_1416fb740 {
class hkbBehaviorGraph {
public:
    class GlobalTransitionData : public hkReferencedObject {
    public:
        int m_pad[4];
    };
};
typedef hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> TransitionPtr;

extern void *BSTLocklessQueue_PtrMultiProdCons_Next(void *self) throw();
extern void QueueInternals_ClearItem_Run(TransitionPtr &arItem) throw();
extern void BSTLocklessQueue_PtrMultiProdCons_Add(void *self, void *apElement) throw();
extern void BSTObjectArena_ClearFront_2(void *self, bool abFreeMemory) throw();

struct ItemQueueData {
    char m_pad[0x200];
    char m_items[0x600];
    char m_free[0x600];

    __forceinline bool Pop(TransitionPtr &arItem) throw() {
        TransitionPtr *p = static_cast<TransitionPtr *>(BSTLocklessQueue_PtrMultiProdCons_Next(m_items));
        if (p) {
            arItem = *p;
            QueueInternals_ClearItem_Run(*p);
            BSTLocklessQueue_PtrMultiProdCons_Add(m_free, p);
            return true;
        }
        return false;
    }
};
struct ItemArena {
    char m_head[0x28];
    TransitionPtr *m_pBegin;
    unsigned m_size;
    unsigned m_pad;
};

struct QueueWithOverflow {
    ItemQueueData ItemQueue;
    BSSpinLock OverflowLock;
    ItemArena OverflowA;
    bool Pop(TransitionPtr &arItem) throw();
};

// src: PC_PDB_2019 0x1416fb740
bool QueueWithOverflow::Pop(TransitionPtr &arItem) {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.m_size) {
            arItem = *OverflowA.m_pBegin;
            BSTObjectArena_ClearFront_2(&OverflowA, true);
            popped = true;
        }
    }
    return popped;
}
}   // namespace f4m_1416fb740

// @f4 0x1416fb900
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::PostCleanup   ideferreddeleter.h:610
namespace f4m_1416fb910 {
extern __declspec(thread) volatile int etMemContextS;
void CleanupQueue_GlobalTransitionData_TouchMemoryContext() { etMemContextS = etMemContextS; }
}   // namespace f4m_1416fb910

// @f4 0x1416fb920
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::ProcessNextItem   ideferreddeleter.h:622
namespace f4m_1416fb930 {
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem()
{
    return false;
}
}   // namespace f4m_1416fb930

// @f4 0x1416fb930
// DoNothingProcessPolicy<`anonymous namespace'::GlobalTransitionDataQueuePolicy>::ProcessNow   ideferreddeleter.h:398
namespace f4m_1416fb940 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416fb940 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_1416fb940& operator=(const hkRefPtr_1416fb940& other)
    {
        if (other.object)
            other.object->addReference();
        if (object)
            object->removeReference();
        object = other.object;
        return *this;
    }
    hkReferencedObject* object;
};

// src: reasoned name (copy callback: assigns source to destination and reports success; the context is unused)
int AssignHavokReference_1416fb940(void* context, const hkRefPtr_1416fb940& source, hkRefPtr_1416fb940& destination)
{
    destination = source;
    return 0;
}
}   // namespace f4m_1416fb940

// @f4 0x1416fbcf0
// CleanupQueue<`anonymous namespace'::GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::QueueSize   ideferreddeleter.h:603
namespace f4m_1416fbd00 {
// src: reasoned - constant getter
int CleanupQueue_QueueSize()
{
    return 0x40;
}
}   // namespace f4m_1416fbd00

// @f4 0x1416fbd00
// DoNothingProcessPolicy<`anonymous namespace'::GlobalTransitionDataQueuePolicy>::QueueSize   ideferreddeleter.h:418
namespace f4m_1416fbd10 {
// DoNothingProcessPolicy_QueueSize: returns zero.
int DoNothingProcessPolicy_QueueSize()
{
	return 0;
}
}   // namespace f4m_1416fbd10

// @f4 0x1416fbd10
// BSTSmartPointerHavokRefCount<hkbAnimationBindingWithTriggers>::Release   bstsmartpointer.h:509
namespace f4m_1416fbd20 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// src: reasoned name (drops one reference of a Havok object, if any)
void RemoveHavokReference_1416fbd20(hkReferencedObject* object)
{
    if (object)
        object->removeReference();
}
}   // namespace f4m_1416fbd20

// @f4 0x1416fbd50
// BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1416fbd60 {
struct Object;

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

void BSTArray_DestructItems(Object*, uint32_t, uint32_t);
void BSTArrayBase_MoveItems(int*, void*, uint32_t, uint32_t, uint32_t, uint32_t);  // BSTArrayBase::MoveItems (src: f4decomp symbol map)

void BSTArray_RemoveFast(Object* object, uint32_t value, uint32_t count)
{
    uint32_t index;
    uint32_t flags;

    index = object->unknown010 - value - count;
    flags = count;
    if (index < count)
    {
        flags = index;
    }
    BSTArray_DestructItems(object, value, count);
    BSTArrayBase_MoveItems(&object->unknown010, object->unknown000, value, object->unknown010 - flags, flags, 0x48);
    object->unknown010 = object->unknown010 - count;
}
}   // namespace f4m_1416fbd60

// @f4 0x1416fbdd0
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1416fbde0 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_2(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1416fbde0

// @f4 0x1416fbe50
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1416fbe60 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_3(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1416fbe60

// @f4 0x1416fbed0
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1416fbee0 {
struct QueuePage20481416fbee0 {
    void* entries[256];
    QueuePage20481416fbee0* next;
};

struct PagedPointerQueue20481416fbee0 {
    QueuePage20481416fbee0* first;
    QueuePage20481416fbee0** tailLink;
    QueuePage20481416fbee0* last;
    QueuePage20481416fbee0* recycled;
    void** writeCursor;
    QueuePage20481416fbee0* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue20481416fbee0* queue, QueuePage20481416fbee0* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_1416fbee0(PagedPointerQueue20481416fbee0* queue, bool releaseMemory)
{
    QueuePage20481416fbee0* page = queue->first;
    QueuePage20481416fbee0* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage20481416fbee0* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_1416fbee0

// @f4 0x1416fbf50
// BSTObjectArena<unsigned int,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1416fbf60 {
// One 32-entry block of a ChunkedQueue1416fbf60.
struct ChunkedQueueBlock1416fbf60 {
    uint32_t items[32];
    ChunkedQueueBlock1416fbf60* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator1416fbf60 {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue1416fbf60 {
    ChunkedQueueAllocator1416fbf60 allocator;
    ChunkedQueueBlock1416fbf60** tailLink;
    ChunkedQueueBlock1416fbf60* writeBlock;
    ChunkedQueueBlock1416fbf60* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock1416fbf60* headBlock;
    uint32_t count;

    uint32_t* AddEntry_1416fbf60();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue1416fbf60::AddEntry_1416fbf60()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock1416fbf60* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock1416fbf60*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock1416fbf60)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_1416fbf60

// @f4 0x1416fbfe0
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1416fbff0 {
struct PoolBlock_1416fbff0
{
    void* items[32];
    PoolBlock_1416fbff0* next;
};

struct BlockPool_1416fbff0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1416fbff0** tailLink;
    PoolBlock_1416fbff0* current;
    PoolBlock_1416fbff0* freeList;
    void** cursor;
    PoolBlock_1416fbff0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1416fbff0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1416fbff0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1416fbff0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1416fbff0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1416fbff0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1416fbff0

// @f4 0x1416fc070
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_1416fc080 {
struct Pool_1416fc080;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool_1416fc080* pool, unsigned int size);

struct Block_1416fc080
{
    unsigned char data[0x800];
    Block_1416fc080* next;
};

struct Pool_1416fc080
{
    unsigned char pad_0[0x8];
    Block_1416fc080** tail;
    Block_1416fc080* current;
    Block_1416fc080* recycled;
    unsigned char* cursor;
    Block_1416fc080* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1416fc080(Pool_1416fc080* pool)
{
    Block_1416fc080* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x800)
    {
        Block_1416fc080* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1416fc080*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x808);
        }
        if (fresh != 0)
        {
            Block_1416fc080** link = &fresh->next;
            *link = 0;
            Block_1416fc080** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace f4m_1416fc080

// @f4 0x1416fc100
// QueueInternals::ClearItem<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,1>::Run   ideferreddeleter.h:248
namespace f4m_1416fc110 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void QueueInternals_ClearItem_Run(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1416fc110

// @f4 0x1416fc1d0
// hkArrayBase<short>::_append   hkarray.inl:406
namespace f4m_1416fc1e0 {
// hkArrayBase_append: appends a run of 16-bit elements to a Havok array (the SDK's hkArrayBase::_append): the array grows
// first when the new size passes its capacity (to the larger of the new size and twice the capacity, through
// hkArrayUtil::_reserve, hkArrayUtil_reserve), then the elements are copied in and the size grows. Written after the Havok
// 2014.1.0 SDK headers (hkArray.h/.inl, hkArrayUtil.h/.inl, hkBaseTypes.h), whose HK_FORCE_INLINE is __forceinline
// on this compiler; private stand-ins of those classes until include/ has them. The element type is 16-bit plain
// data; which one cannot be told from this code.

typedef unsigned short hkUint16;   // src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

// The SDK's type traits, as far as this plain-data element needs them.
namespace hkTrait
{
    struct TypeIsPod {};

    template <typename T>
    struct IsPodType
    {
        typedef TypeIsPod type;
    };
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl
struct hkArrayUtil
{
    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsPod)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy[i];
        }
    }

    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);   // hkArrayUtil::_reserve
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = int(0x3FFFFFFF),
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    __forceinline int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::hkArrayUtil_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }

    // The SDK's _append.
    void hkArrayBase_append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::hkArrayBase_append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
{
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
    {
        _reserve(alloc, newsize);
    }
    hkArrayUtil::constructWithArray(m_data + m_size, numtoinsert, a, typename hkTrait::IsPodType<T>::type());
    m_size = newsize;
}

template void hkArrayBase<hkUint16>::hkArrayBase_append(hkMemoryAllocator& alloc, const hkUint16* a, int numtoinsert);
}   // namespace f4m_1416fc1e0

// @f4 0x1416fc270
// hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1416fc280 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hkbBehaviorGraph {
public:
    // class key unknown (no RTTI)
    struct StateMachineInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbBehaviorGraph::StateMachineInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1416fc280

// @f4 0x1416fc2c0
// hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_pushBack   hkarray.inl:274
namespace f4m_1416fc2d0 {
struct Elem_1416fc2d0 {
    uint64_t q[6];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct hkArray_1416fc2d0 {
    Elem_1416fc2d0* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_pushBack(void* allocator, const Elem_1416fc2d0* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void hkArray_1416fc2d0::hkArrayBase_pushBack(void* allocator, const Elem_1416fc2d0* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 0x30);
    new (&data[size]) Elem_1416fc2d0(*value);
    ++size;
}
}   // namespace f4m_1416fc2d0

// @f4 0x1416fc340
// hkArrayBase<short>::_reserve   hkarray.inl:76
namespace f4m_1416fc350 {
// Moves the elements of the container into a new block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(void* container, void* source, void* table, int32_t count,
                              int32_t elementSize);

// The table whose capacity word is at 0x0c.  src: reasoned name
struct Table {
    uint8_t pad000[0x0c];
    uint32_t capacityFlags;  // 0x0c
};

// The container being grown: its element count is the first word.  src: reasoned name
struct Container {
    uint32_t count;  // 0x00
};

// Appends one element, doubling the table capacity when it is too small.  src: reasoned name
Container* hkArrayBase_reserve(Table* table, Container* container, void* source, int32_t count)
{
    int32_t capacity = (int32_t)(table->capacityFlags & 0x3fffffff);
    if (capacity < count) {
        int32_t grown = capacity + capacity;
        if (count < grown)
            count = grown;

        hkArrayUtil_reserve(container, source, table, count, 2);
        return container;
    }

    container->count = 0;
    return container;
}
}   // namespace f4m_1416fc350

// @f4 0x1416fc390
// hkArrayBase<int>::_reserveExactly   hkarray.inl:65
namespace f4m_1416fc3a0 {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkArrayBase_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        hkArrayUtil_reserve(arg2, arg3, arg1, arg4, 4);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_1416fc3a0

// @f4 0x1416fc430
// BSTObjectArena<BShkbAnimationGraph *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1416fc440 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1416fc440

// @f4 0x1416fc4d0
// hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1416fc4e0 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element_1416fc4e0
{
    char data[0x30];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArray_clearAndDeallocate(hkArray<Element_1416fc4e0>* array)
{
    array->clearAndDeallocate();
}
}   // namespace f4m_1416fc4e0

// @f4 0x1416fc610
// hkbSymbolIdMap::getExternal   hkbsymbolidmap.inl:10
namespace f4m_1416fc620 {
int hkbSymbolIdMap_getExternal(int64_t argument1,int argument2)
{
  if (argument2 < 0) {
    return argument2;
  }
  return *(int *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument2 * 4);
}
}   // namespace f4m_1416fc620

// @f4 0x1416fc630
// hkbBehaviorGraph::getExternalEventId   hkbbehaviorgraph.inl:160
namespace f4m_1416fc640 {
class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual uint32_t unknown020(uint32_t value);
};

class Object
{
public:
    uint8_t unknown000[0xf0];
    Target* target;
};

uint32_t hkbBehaviorGraph_getExternalEventId(Object* object, uint32_t value)
{
    Target* target = object->target;
    if (target == NULL)
        return value;
    return target->unknown020(value);
}
}   // namespace f4m_1416fc640

// @f4 0x1416fc650
// hkbSymbolIdMap::getInternal   hkbsymbolidmap.inl:20
namespace f4m_1416fc660 {
int64_t hkMapBase_getWithDefault(void* self, int64_t index, int64_t count);

int hkbSymbolIdMap_getInternal(void* self, int index, int64_t count)
{
    if (index < 0)
        return index;

    return (int)hkMapBase_getWithDefault((char*)self + 0x20, index, -1);
}
}   // namespace f4m_1416fc660

// @f4 0x1416fc670
// hkbBehaviorGraph::getInternalEventId   hkbbehaviorgraph.inl:148
namespace f4m_1416fc680 {
struct Node
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint32_t unknown028();
};

struct Object
{
    uint8_t unknown000[0xf0];
    Node* node;
};

uint32_t hkbBehaviorGraph_getInternalEventId(Object* object, uint32_t value)
{
    Node* node = object->node;
    if (node == NULL)
        return value;
    return node->unknown028();
}
}   // namespace f4m_1416fc680

// @f4 0x1416fc690
// hkPointerMap<int,short,hkContainerHeapAllocator>::getIterator   hkpointermap.h:245
namespace f4m_1416fc6a0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace f4m_1416fc6a0

// @f4 0x1416fc6c0
// hkPointerMap<int,short,hkContainerHeapAllocator>::getKey   hkpointermap.h:251
namespace f4m_1416fc6d0 {
uint32_t hkPointerMap_getKey(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))))) * 8));
    return value2;
}
}   // namespace f4m_1416fc6d0

// @f4 0x1416fc6d0
// hkPointerMap<int,short,hkContainerHeapAllocator>::getNext   hkpointermap.h:269
namespace f4m_1416fc6e0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_1416fc6e0

// @f4 0x1416fc710
// hkbStateMachine::getNumStates   hkbstatemachine.inl:235
namespace f4m_1416fc720 {
struct Obj {
    char m_pad[0xd8];
    int m_value;
};

int hkbStateMachine_getNumStates(Obj* self) { return self->m_value; }
}   // namespace f4m_1416fc720

// @f4 0x1416fc720
// hkbBehaviorGraph::getRootGenerator   hkbbehaviorgraph.inl:98
namespace f4m_1416fc730 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* hkbBehaviorGraph_getRootGenerator(Obj* self) { return self->m_value; }
}   // namespace f4m_1416fc730

// @f4 0x1416fc730
// hkArrayBase<hkbStateMachine::StateInfo *>::getSize   hkarray.inl:41
namespace f4m_1416fc740 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc740

// @f4 0x1416fc740
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getSize   hkarray.inl:41
namespace f4m_1416fc750 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc750

// @f4 0x1416fc750
// hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::getSize   hkarray.inl:41
namespace f4m_1416fc760 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc760

// @f4 0x1416fc760
// hkbStateMachine::StateInfo::getStateId   hkbstatemachine.inl:103
namespace f4m_1416fc770 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int hkbStateMachine_StateInfo_getStateId(const UnknownRecord* record)
{
    return record->unk68;
}
}   // namespace f4m_1416fc770

// @f4 0x1416fc770
// hkbStateMachine::getStateInfoByIndex   hkbstatemachine.inl:245
namespace f4m_1416fc780 {
// Forward declarations for Havok Behavior types (not in shared headers yet) // src: PDB 1.10.155

struct hkbStateMachine__StateInfo; // src: PDB 1.10.155

struct hkArrayPtr_StateInfo // src: PDB 1.10.155
{
    hkbStateMachine__StateInfo **m_data;
};

struct hkbStateMachine // src: PDB 1.10.155
{
    char _pad[0xd0];
    const hkbStateMachine__StateInfo **m_states;
};

/* hkbStateMachine::getStateInfoByIndex // src: PDB 1.10.155 */
const hkbStateMachine__StateInfo *hkbStateMachine_getStateInfoByIndex(hkbStateMachine *pThis, int stateIndex)
{
    return pThis->m_states[stateIndex];
}
}   // namespace f4m_1416fc780

// @f4 0x1416fc780
// hkPointerMap<int,short,hkContainerHeapAllocator>::getValue   hkpointermap.h:257
namespace f4m_1416fc790 {
// Reads the 16-bit value at offset 8 of entry `index` in the table the object points to.
uint16_t hkPointerMap_getValue(uint8_t** owner, int index) {
    return *(uint16_t*)(*owner + (int64_t)index * 16 + 8);
}
}   // namespace f4m_1416fc790

// @f4 0x1416fc790
// hkbBehaviorGraph::getVariableIdMap   hkbbehaviorgraph.inl:138
namespace f4m_1416fc7a0 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void* hkbBehaviorGraph_getVariableIdMap(Obj* self) { return self->m_value; }
}   // namespace f4m_1416fc7a0

// @f4 0x1416fc7a0
// hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_1416fc7b0 {
// hkPointerMap_getWithDefault: 8 bytes.
// src: disasm analysis - sign-extend and tail call (member function, second param)
struct SomeClass {
    void hkMapBase_getWithDefault(int64_t);
    void hkPointerMap_getWithDefault(int32_t val);
};

void SomeClass::hkPointerMap_getWithDefault(int32_t val)
{
    this->hkMapBase_getWithDefault(static_cast<int64_t>(val));
}
}   // namespace f4m_1416fc7b0

// @f4 0x1416fc7b0
// hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>::getWithDefault   hkpointermap.h:185
namespace f4m_1416fc7c0 {
__int64 hkMapBase_getWithDefault(void* table, unsigned __int64 key, __int64 defaultValue);

// hkPointerMap_getWithDefault_2: widens the default value to 64 bits and forwards to the lookup.
__int64 hkPointerMap_getWithDefault_2(void* table, unsigned __int64 key, int defaultValue)
{
    return hkMapBase_getWithDefault(table, key, defaultValue);
}
}   // namespace f4m_1416fc7c0

// @f4 0x1416fc7c0
// hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>::insert   hkpointermap.h:150
namespace f4m_1416fc7d0 {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned int, unsigned __int64);

void hkPointerMap_insert(unsigned __int64 auiArg0, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert(auiArg0, hkContainerHeapAllocator_s_alloc, (unsigned short)auiArg1, auiArg2);
}
}   // namespace f4m_1416fc7d0

// @f4 0x1416fc7e0
// hkPointerMap<int,short,hkContainerHeapAllocator>::insert   hkpointermap.h:150
namespace f4m_1416fc7f0 {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_insert_2(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned short auiArg2)
{
	hkMapBase_insert(auiArg0, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)auiArg1), (short)((unsigned short)auiArg2));
}
}   // namespace f4m_1416fc7f0

// @f4 0x1416fc800
// hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator>::insert   hkpointermap.h:150
namespace f4m_1416fc810 {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_insert_3(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert(auiArg0, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)auiArg1), auiArg2);
}
}   // namespace f4m_1416fc810

// @f4 0x1416fc820
// hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>::insert   hkpointermap.h:150
namespace f4m_1416fc830 {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_insert_4(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	hkMapBase_insert(auiArg0, hkContainerHeapAllocator_s_alloc, auiArg1, (int)((unsigned int)auiArg2));
}
}   // namespace f4m_1416fc830

// @f4 0x1416fc840
// hkbStateMachine::isInTransition   hkbstatemachine.inl:266
namespace f4m_1416fc850 {
struct Record_1416fc850
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    int value;
};
unsigned int hkbStateMachine_isInTransition(const Record_1416fc850* record)
{
    return record->value > 0;
}
}   // namespace f4m_1416fc850

// @f4 0x1416fc850
// hkPointerMap<int,short,hkContainerHeapAllocator>::isValid   hkpointermap.h:275
namespace f4m_1416fc860 {
uint64_t hkPointerMap_isValid(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)) <= static_cast<int32_t>(value1));
    return arg2;
}
}   // namespace f4m_1416fc860

// @f4 0x1416fc860
// hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1416fc870 {
struct SixQwordEntry_1416fc870
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct SixQwordEntryArray_1416fc870
{
    SixQwordEntry_1416fc870* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack(SixQwordEntryArray_1416fc870* array, const SixQwordEntry_1416fc870* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    SixQwordEntry_1416fc870* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1416fc870

// @f4 0x1416fc8e0
// hkArray<int,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1416fc8f0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(int));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1416fc8f0

// @f4 0x1416fc930
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416fc940 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fc940

// @f4 0x1416fc9a0
// hkRefPtr<`anonymous namespace'::SubGraphCharacterPropertySymbolMap>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416fc9b0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fc9b0

// @f4 0x1416fca10
// hkRefPtr<`anonymous namespace'::SubGraphEventSymbolMap>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416fca20 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_3(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fca20

// @f4 0x1416fca80
// hkRefPtr<`anonymous namespace'::SubGraphVariableSymbolMap>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416fca90 {
struct ReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct ReferencePointer
{
    ReferencedObject* object;

    void hkRefPtr_setAndDontIncrementRefCount_4(ReferencedObject* replacement);
};

void ReferencePointer::hkRefPtr_setAndDontIncrementRefCount_4(ReferencedObject* replacement)
{
    ReferencedObject* previous = object;
    if (previous && previous != replacement)
        previous->Release();
    object = replacement;
}
}   // namespace f4m_1416fca90

// @f4 0x142ae0fb0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae0fc0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae0fc0
