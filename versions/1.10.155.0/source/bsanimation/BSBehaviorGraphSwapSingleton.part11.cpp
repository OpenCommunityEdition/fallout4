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
