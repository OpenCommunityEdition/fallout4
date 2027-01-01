#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSPathingLocation.h"
#include <float.h>

// @f4 0x1411ed3d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411ed3e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411ed3e0

// @f4 0x1411ed420
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411ed430 {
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
}   // namespace f4m_1411ed430

// @f4 0x1411ed4a0
// CombatPathingSearchArea::SaveGame   combatpathingrequest.cpp:629
namespace f4m_1411ed4b0 {
struct Target;
struct Source {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

void CombatObjectT_SaveGame(Source* source, Target* target);
void CombatMathUtilities_Save(Target* target, void* data);

// Applies source's data to target.
void CombatPathingSearchArea_SaveGame(Source* source, Target* target) {
    CombatObjectT_SaveGame(source, target);
    CombatMathUtilities_Save(target, source ? source->data : 0);
}
}   // namespace f4m_1411ed4b0

// @f4 0x1411ed4f0
// CombatPathingSearchArea::LoadGame   combatpathingrequest.cpp:637
namespace f4m_1411ed500 {
// The base-class stub.  src: traced callee
extern "C" void CombatObjectT_LoadGame(void* p);

// The path builder.  src: traced callee
extern "C" void CombatMathUtilities_Load(void* a1, void* a2);

// The pathing search area.  src: RTTI (CombatPathingSearchArea)
struct CombatPathingSearchArea {
    uint8_t m_pad000[0x10];
    uint8_t m_field10[4];   // +0x10
};

// Builds the path from the search area.  src: reasoned name
void CombatPathingSearchArea_LoadGame(CombatPathingSearchArea* self, void* a2)
{
    CombatObjectT_LoadGame(self);
    return CombatMathUtilities_Load(a2, self ? (char*)self + 0x10 : (char*)0);
}
}   // namespace f4m_1411ed500

// @f4 0x1411ed540
// CombatPathingSearchArea::GetObjectType   combatpathingrequest.cpp:44
namespace f4m_1411ed550 {
extern uint32_t DAT_145ada644, DAT_145ada640;
extern const char DAT_142d7a270[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingSearchArea; caches the registered type ID.
uint32_t CombatPathingSearchArea_GetObjectType() {
    if (!(DAT_145ada644 & 1)) {
        DAT_145ada644 |= 1;
        return DAT_145ada640 = CombatObjectBase_GenerateClassType(DAT_142d7a270);
    }
    return DAT_145ada640;
}
}   // namespace f4m_1411ed550

// @f4 0x1411ed590
// <lambda_3f9052bf80f578e9eb22b735ccc736d2>::operator()   combatpathingrequest.h:70
namespace f4m_1411ed5a0 {
struct Node_1411ed5a0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411ed5a0* a_node, Node_1411ed5a0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1411ed5a0
{
    Node_1411ed5a0* node;
};

uint32_t lambda_3f9052bf_op_call(NodeRef_1411ed5a0* a_this, Node_1411ed5a0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411ed5a0

// @f4 0x1411ed600
// <lambda_3763d2dd6e8c9375ffa99844776858f3>::operator()   combatpathingrequest.h:71
namespace f4m_1411ed610 {
struct Node_1411ed610
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411ed610* a_node, Node_1411ed610* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1411ed610
{
    Node_1411ed610* node;
};

uint32_t lambda_3763d2dd_op_call(NodeRef_1411ed610* a_this, Node_1411ed610* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411ed610

// @f4 0x1411ed670
// <lambda_1856b3b620f0707cf6117bd8bc4a5821>::operator()   combatpathingrequest.h:72
namespace f4m_1411ed680 {
struct Node_1411ed680
{
    char pad00[2];
    uint8_t kind;       // 0x02
    uint8_t flags;      // 0x03
};

typedef bool (*Handler_1411ed680)(Node_1411ed680* node, Node_1411ed680* other);

extern Handler_1411ed680** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct Holder_1411ed680
{
    Node_1411ed680* node;

    int lambda_1856b3b6_op_call(Node_1411ed680* other);
};

int Holder_1411ed680::lambda_1856b3b6_op_call(Node_1411ed680* other)
{
    if (other->flags & 0x80)
    {
        Node_1411ed680* mine = node;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[other->kind][mine->kind](other, mine);
        if (result != (bool)(other->flags & 1))
            return false;
    }
    return true;
}
}   // namespace f4m_1411ed680

// @f4 0x1411ed6d0
// CombatPathingRequest::CombatPathingRequest   combatpathingrequest.cpp:93
namespace f4m_1411ed6e0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	volatile unsigned __int64 u140;
	volatile unsigned int u148;
	volatile unsigned int u14c;
	volatile unsigned int u150;
	char pad154[0x4];
	volatile unsigned __int64 u158;
	volatile unsigned __int64 u160;
};
extern void* DAT_142d7a298[];
void BSPathingRequest_ctor(Object* apThis);

Object* CombatPathingRequest_ctor(Object* apThis)
{
	BSPathingRequest_ctor(apThis);
	apThis->pVtable = DAT_142d7a298;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u14c = 0x7f7fffff;
	apThis->u150 = 0x7f7fffff;
	apThis->u158 = 0;
	apThis->u160 = 0;
	return apThis;
}
}   // namespace f4m_1411ed6e0

// @f4 0x1411ed730
// CombatPathingRequest::~CombatPathingRequest   combatpathingrequest.cpp:102
namespace f4m_1411ed740 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x150];
    Object3* m158; // +0x158
    Object2* m160; // +0x160
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d7a298[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingSolution_dtor(void*);
void BSPathingRequest_dtor(Object*);

void CombatPathingRequest_dtor(Object* apArg1)
{
    Object2* value = apArg1->m160;
    apArg1->m0 = DAT_142d7a298;
    if (value != 0)
    {
        long count0 = _InterlockedDecrement((long*)&value->m0);
        if (count0 == 0)
        {
            BSPathingSolution_dtor(value);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
    }
    if (apArg1->m158 != 0)
    {
        Object3* value5 = apArg1->m158;
        if (_InterlockedDecrement((long*)&apArg1->m158->m8) == 0)
        {
            value5->vf1();
        }
    }
    BSPathingRequest_dtor(apArg1);
}
}   // namespace f4m_1411ed740

// @f4 0x1411eda20
// CombatPathingRequest::SetupSearch   combatpathingrequest.cpp:182
namespace f4m_1411eda30 {
class CombatPathingRequest;

bool CombatPathingRequest_SetupSearch(const CombatPathingRequest*)
{
    return true;
}
}   // namespace f4m_1411eda30

// @f4 0x1411eda30
// CombatPathingRequest::StartSearch   combatpathingrequest.cpp:35
namespace f4m_1411eda40 {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

bool CombatPathingRequest_StartSearch(const CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*)
{
    return true;
}
}   // namespace f4m_1411eda40

// @f4 0x1411eda40
// CombatPathingRequest::FinishSearch   combatpathingrequest.cpp:36
namespace f4m_1411eda50 {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

bool CombatPathingRequest_FinishSearch(const CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*)
{
    return true;
}
}   // namespace f4m_1411eda50

// @f4 0x1411eda50
// CombatPathingRequest::FinishedPath   combatpathingrequest.cpp:194
namespace f4m_1411eda60 {
struct Entry_1411eda60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct Owner_1411eda60 {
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
    uint8_t unk58[0x2a];
    uint8_t flags82;
    uint8_t flags83;
    uint8_t unk84;
};

struct Source_1411eda60 {
    uint8_t unk00[0x90];
    Entry_1411eda60* entries;
    uint8_t unk98[0x8];
    uint32_t count;
    uint8_t unkA4[0x4];
    uint32_t lastIndex;
};

void BSPathingLocation_op_assign(void* target, Entry_1411eda60* entry);

void CombatPathingRequest_FinishedPath(Owner_1411eda60* owner, Source_1411eda60** source)
{
    if ((owner->flags82 & 2) <= 0)
    {
        return;
    }
    Source_1411eda60* src = *source;
    Entry_1411eda60* entry;
    if (src->count == 0)
    {
        entry = 0;
    }
    else
    {
        entry = &src->entries[src->count - 1];
    }
    uint8_t saved = owner->flags83;
    BSPathingLocation_op_assign(&owner->unk58, entry);
    owner->flags83 = saved;
}
}   // namespace f4m_1411eda60

// @f4 0x1411edac0
// CombatPathingRequest::FinishedSearch   combatpathingrequest.cpp:211
namespace f4m_1411edad0 {
class CombatPathingRequest;

void CombatPathingRequest_FinishedSearch(CombatPathingRequest*)
{
}
}   // namespace f4m_1411edad0

// @f4 0x1411edad0
// CombatPathingRequest::FinishedBuilding   combatpathingrequest.cpp:231
namespace f4m_1411edae0 {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1411edae0 {
    uint8_t unk00[0x144];
    uint32_t flags;
    uint8_t unk148[0x18];
    void* unk160;
};

struct RefCounted_1411edae0 {
    volatile long refCount;
};

extern "C" void CombatPathingRequest_FinishedBuilding(Cls_1411edae0* self, void* other)
{
    self->flags |= 1U;
    if (other == nullptr || *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x48) != 5) {
        self->flags |= 2U;
    }
    void* rbx = self->unk160;
    if (rbx != nullptr) {
        self->unk160 = nullptr;
        RefCounted_1411edae0* rc = static_cast<RefCounted_1411edae0*>(rbx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingSolution_dtor(rbx);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_1411edae0

// @f4 0x1411edb60
// CombatPathingRequest::AddAvoidNode   combatpathingrequest.cpp:141
namespace f4m_1411edb70 {
extern "C" long _InterlockedIncrement(long volatile* value);

struct MemoryManager;
struct SoundDefArray;
struct SoundDefArrayBase;

extern "C" uint32_t DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t flags, uint32_t align);
extern "C" void* BSTArrayHeapAllocator_ctor(void* array);
extern "C" void* BSTArrayBase_ctor(void* array);
extern "C" void BSTArrayRefCounted_DecRefCount(SoundDefArray* object);
extern "C" void* BSTArray_Add(SoundDefArray* array, void* item);

// The base of the reference-counted array; its zero-initializer is a shared helper.
struct SoundDefArrayBase {
    uint32_t size;           // +0x00
};

// The reference-counted array of automatic weapon sound definitions.  src: reasoned name
struct SoundDefArray {
    void* data;              // +0x00
    uint32_t capacity;       // +0x08
    uint32_t unk0c;          // +0x0c
    SoundDefArrayBase base;  // +0x10
    uint32_t unk14;          // +0x14
    long refCount;           // +0x18
    uint32_t unk1c;          // +0x1c
};

// The owner keeps the array behind a reference-counted slot.  src: reasoned name
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90;
    SoundDefArray* array;    // +0x98
};

void* CombatPathingRequest_AddAvoidNode(Owner* owner, void* item)
{
    SoundDefArray* array = owner->array;
    if (!array) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(SoundDefArray), 0, 0);
        SoundDefArray* fresh;
        if (memory) {
            fresh = (SoundDefArray*)memory;
            BSTArrayHeapAllocator_ctor(fresh);
            BSTArrayBase_ctor(&fresh->base);
            fresh->refCount = 0;
            _InterlockedIncrement(&fresh->refCount);
        } else {
            fresh = 0;
        }
        array = fresh;

        SoundDefArray* previous = owner->array;
        if (previous != array) {
            if (array)
                _InterlockedIncrement(&array->refCount);
            owner->array = array;
            if (previous)
                BSTArrayRefCounted_DecRefCount(previous);
        }
        if (array)
            BSTArrayRefCounted_DecRefCount(array);
    }
    return BSTArray_Add(array, item);
}
}   // namespace f4m_1411edb70

// @f4 0x1411edc40
// CombatPathingRequest::GetSpeed   combatpathingrequest.cpp:174
namespace f4m_1411edc50 {
class PathValueContext;

class PathValueSource {
public:
    virtual ~PathValueSource();
    virtual float GetValue() const;
};

extern const float DAT_142c48d60;

// src: reasoned name from forwarding the value query or returning the default.
float QueryPathValueOrDefault(const PathValueContext* context)
{
    PathValueSource* source = *reinterpret_cast<PathValueSource* const*>(
        reinterpret_cast<const unsigned char*>(context) + 0x100);
    if (source) {
        return source->GetValue();
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1411edc50

// @f4 0x1411edc70
// CombatPathingRequest::CopyTo   combatpathingrequest.cpp:329
namespace f4m_1411edc80 {
// src: PC_PDB_2019 0x1411edc80 (declaration types; members are read and written at byte offsets)

uint8_t* BSTSmartPointer_op_assign(uint8_t*, uint8_t*);
uint8_t* CombatPathingSearchArea_Clone(uint8_t*);
void BSPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequest_CopyTo(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    BSPathingRequest_CopyTo(self, a1);
    *(uint32_t*)(a1 + 0x140) = *(uint32_t*)(self + 0x140);
    *(uint32_t*)(a1 + 0x144) = *(uint32_t*)(self + 0x144);
    *(uint32_t*)(a1 + 0x14c) = *(uint32_t*)(self + 0x14c);
    BSTSmartPointer_op_assign((a1 + 0x160), (self + 0x160));
    t0 = *(uint64_t*)(self + 0x158);
    if ((t0 != (uint64_t)0)) {
        r1 = CombatPathingSearchArea_Clone((uint8_t*)t0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(a1 + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(a1 + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
}
}   // namespace f4m_1411edc80

// @f4 0x1411edd10
// CombatPathingRequest::GetBuilderType   combatpathingrequest.cpp:37
namespace f4m_1411edd20 {
class CombatPathingRequestCovered;

int CombatPathingRequest_GetBuilderType(const CombatPathingRequestCovered*)
{
    return 0;
}
}   // namespace f4m_1411edd20

// @f4 0x1411edd20
// CombatPathingRequest::CreateBuilder   combatpathingrequest.cpp:38
namespace f4m_1411edd30 {
class CombatPathingRequest;

int CombatPathingRequest_CreateBuilder(const CombatPathingRequest*)
{
    return 0;
}
}   // namespace f4m_1411edd30

// @f4 0x1411edd30
// CombatPathingRequest::SetUpdatingPath   combatpathingrequest.cpp:345
namespace f4m_1411edd40 {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    unsigned char m160; // +0x160
};

void BSTSmartPointer_op_assign(void*);

void CombatPathingRequest_SetUpdatingPath(Object* apArg1)
{
    BSTSmartPointer_op_assign(&apArg1->m160);
}
}   // namespace f4m_1411edd40

// @f4 0x1411edd50
// CombatPathingRequest::CheckLocationBlocked   combatpathingrequest.cpp:159
namespace f4m_1411edd60 {
// src: PC_PDB_2019 0x1411edd60

namespace {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct PathingBlockTable {
    uint32_t u00;
    uint32_t countA;
    uint32_t countB;
};

struct PathingBlockManager {
    uint8_t u00[0x20];
    PathingBlockTable table;
    uint8_t u2C[0x48 - 0x2C];
    BSSpinLock lock;
};

struct CheckArgs {
    const NiPoint3* location;
    const float* radius;
};

struct CheckFunctor {
    int* result;
    CheckArgs* args;
};
}  // namespace

extern "C" {
extern PathingBlockManager* DAT_145a5cd60;
void BSTScatterTableBase_ForEachImpl(PathingBlockTable*, CheckFunctor*);
}

class CombatPathingRequest {
public:
    bool CheckLocationBlocked(const NiPoint3& arLocation, float afRadius);
};

bool CombatPathingRequest::CheckLocationBlocked(const NiPoint3& arLocation, float afRadius) {
    PathingBlockManager* mgr = DAT_145a5cd60;
    CheckArgs args = {&arLocation, &afRadius};
    PathingBlockTable* table = &mgr->table;
    uint32_t countA = table->countA;
    int notBlocked = 1;
    if (countA != table->countB) {
        LockGuard guard(&mgr->lock);
        CheckFunctor fn = {&notBlocked, &args};
        BSTScatterTableBase_ForEachImpl(table, &fn);
    }
    return notBlocked == 0;
}
}   // namespace f4m_1411edd60

// @f4 0x1411ede00
// CombatPathingRequest::AddAlternatePathStart   combatpathingrequest.cpp:253
namespace f4m_1411ede10 {
struct EntryCollection;

struct CollectionEntry
{
    std::aligned_storage<0x2b, 1>::type entryState;
    unsigned char mode : 2;
    unsigned char reservedFlag : 1;
    unsigned char optionEnabled : 1;
    uint32_t optionData;
    float parameter;
};

void BSPathingRequest_AddOptionalStart(EntryCollection* collection, const CollectionEntry& entry,
                   bool useParameter, float parameter, bool optionEnabled);

void CombatPathingRequest_AddAlternatePathStart(EntryCollection* collection, const CollectionEntry& entry)
{
    BSPathingRequest_AddOptionalStart(collection, entry, entry.mode == 1, entry.parameter, entry.optionEnabled != 0);
}
}   // namespace f4m_1411ede10

// @f4 0x1411ede40
// CombatPathingRequest::AddAlternatePathStarts   combatpathingrequest.cpp:260
namespace f4m_1411ede50 {
struct Entry_1411ede50
{
    char pad00[0x2b];
    uint8_t flags;              // 0x2b
    char pad2c[4];
    float value;                // 0x30
    char pad34[4];
};

struct EntryArray_1411ede50
{
    Entry_1411ede50* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_1411ede50* begin() { return size == 0 ? 0 : data; }
    Entry_1411ede50* end() { return size == 0 ? 0 : data + size; }
};

void BSPathingRequest_AddOptionalStart(void* self, Entry_1411ede50* entry, bool flag, float value, bool extra);

void CombatPathingRequest_AddAlternatePathStarts(void* self, EntryArray_1411ede50* array)
{
    Entry_1411ede50* it = array->begin();
    Entry_1411ede50* last = array->end();
    for (; it != last; ++it)
        BSPathingRequest_AddOptionalStart(self, it, (it->flags & 3) == 1, it->value, (it->flags >> 3) & 1);
}
}   // namespace f4m_1411ede50

// @f4 0x1411eded0
// CombatPathingRequest::AddSearchArea   combatpathingrequest.cpp:270
namespace f4m_1411edee0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct Item {
    uint16_t type;
    uint16_t unk02;
    uint32_t unk04;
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
};

struct ItemArray {
    uint32_t capacity;  // 00, top bit set: items stored inline
    uint32_t unk04;
    Item* heapItems;    // 08
    uint32_t IsInline() const { return capacity >> 31; }
    Item* Data() { return IsInline() ? (Item*)&heapItems : heapItems; }
};

struct Holder {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;  // 08
    uint32_t unk0c;
    ItemArray array;    // 10
};

struct Owner {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    Holder* holder;     // 158
};

Holder* CombatPathingSearchArea_ctor(void* memory) throw();
void CombatMathUtilities_ShapeCollection_RemoveShapes(ItemArray* array, uint16_t type) throw();
uint32_t BSTArray_Add_2(ItemArray* array, void* key) throw();

void CombatPathingRequest_AddSearchArea(Owner* self, void* key, uint16_t type, bool reset)
{
    if (!self->holder) {
        Holder* created = (Holder*)HeapAllocate(0x160);
        if (created)
            created = CombatPathingSearchArea_ctor(created);
        Holder* old = self->holder;
        if (old != created) {
            if (created)
                _InterlockedIncrement((long*)&created->refCount);
            self->holder = created;
            if (old) {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                    old->Destroy();
            }
        }
    } else if (reset) {
        CombatMathUtilities_ShapeCollection_RemoveShapes(&self->holder->array, type);
    }
    Holder* h = self->holder;
    uint32_t index = BSTArray_Add_2(&h->array, key);
    Item* items = h->array.Data();
    items[index].type = type;
}
}   // namespace f4m_1411edee0

// @f4 0x1411ee250
// CombatPathingRequest::RemoveSearchAreas   combatpathingrequest.cpp:321
namespace f4m_1411ee260 {
struct FUN_1411ee260_Part
{
    void CombatMathUtilities_ShapeCollection_RemoveShapes();
};

struct FUN_1411ee260_Data
{
    uint8_t            unk00[0x10];
    FUN_1411ee260_Part part; // 0x10
};

// Reasoned: forwards to the part inside the optional data at 0x158.
struct FUN_1411ee260_Owner
{
    void CombatPathingRequest_RemoveSearchAreas();

    uint8_t             unk000[0x158];
    FUN_1411ee260_Data* data; // 0x158
};

void FUN_1411ee260_Owner::CombatPathingRequest_RemoveSearchAreas()
{
    if (data)
        data->part.CombatMathUtilities_ShapeCollection_RemoveShapes();
}
}   // namespace f4m_1411ee260

// @f4 0x1411ee270
// CombatPathingRequest::Write   combatpathingrequest.cpp:353
namespace f4m_1411ee280 {
class Arg1;
class Object;

class Arg1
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
	virtual unsigned int V16();
	unsigned __int64 u8;
};

class Object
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
	virtual void V16(unsigned __int64);
};

unsigned int PathingStreamSaveGame_GetClassType();
void BSPathingRequest_Write(Object*, Arg1*);

void CombatPathingRequest_Write(Object* apThis, Arg1* apArg1)
{
	unsigned int r0 = apArg1->V16();
	unsigned int v0 = (unsigned int)r0;
	unsigned int r1 = PathingStreamSaveGame_GetClassType();
	if (v0 == (unsigned int)r1)
	{
	apThis->V16(apArg1->u8);
	return;
	}
	BSPathingRequest_Write(apThis, apArg1);
}
}   // namespace f4m_1411ee280

// @f4 0x1411ee2e0
// CombatPathingRequest::Read   combatpathingrequest.cpp:363
namespace f4m_1411ee2f0 {
class Arg1;
class Object;

class Arg1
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
	virtual unsigned int V17();
	unsigned __int64 u8;
};

class Object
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
	virtual void V17(unsigned __int64);
};

unsigned int PathingStreamLoadGame_GetClassType();
void BSPathingRequest_Read(Object*, Arg1*);

void CombatPathingRequest_Read(Object* apThis, Arg1* apArg1)
{
	unsigned int r0 = apArg1->V17();
	unsigned int v0 = (unsigned int)r0;
	unsigned int r1 = PathingStreamLoadGame_GetClassType();
	if (v0 == (unsigned int)r1)
	{
	apThis->V17(apArg1->u8);
	return;
	}
	BSPathingRequest_Read(apThis, apArg1);
}
}   // namespace f4m_1411ee2f0

// @f4 0x1411ee350
// CombatPathingRequest::SaveGame   combatpathingrequest.cpp:373
namespace f4m_1411ee360 {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

struct TESForm {
  char formData[0x20];
};
extern void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer *, TESForm *, unsigned);
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long referenceCount;
  void release() {
    if (!(_InterlockedDecrement(&referenceCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  HandleRef handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
struct ReferenceHandle {
  unsigned value;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ReferenceHandle &, ObjectReference *&);

struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[13];
    void (*writePath)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveGameBuffer *buffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveGameBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);
struct CombatObject;
extern void CombatObjectT_Save(BGSSaveGameBuffer *, CombatObject *);
extern void CombatFlagsT_SaveGame(const void *flags, BGSSaveGameBuffer *);
struct BSPathingStreamWrite;
extern void BSPathingRequest_Write(const void *, PathingStreamSaveGame &);

class BSPathingRequest {
public:
  virtual void Write(BSPathingStreamWrite &) const;
  char requestState[0x138];
};
class CombatPathingRequest : public BSPathingRequest {
public:
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  ReferenceHandle hActor;
  unsigned Flags;
  float fTargetHeight;
  float fSearchRadius;
  float fSearchDistance;
  CombatObject *spSearchArea;
  void *spUpdatingPath;
};
// src: PC_PDB_2019 0x1411ee360
void CombatPathingRequest::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  PathingStreamSaveGame stream;
  PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);
  BSPathingRequest_Write(this, stream);
  {
    ReferenceHandle handle = hActor;
    ObjectReference *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    ResolvedReference resolved(ref);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, resolved.value, 0);
    resolved.release();
  }
  CombatFlagsT_SaveGame(&Flags, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&fTargetHeight, sizeof(fTargetHeight));
  apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius));
  apSaveGameBuffer->SaveData(&fSearchDistance, sizeof(fSearchDistance));
  CombatObjectT_Save(apSaveGameBuffer, spSearchArea);
  stream.methods->writePath(&stream, &spUpdatingPath);
  CombatObjectT_Save(apSaveGameBuffer, 0);
  PathingStreamSaveGame_dtor(&stream);
}
}   // namespace f4m_1411ee360

// @f4 0x1411ee4c0
// CombatPathingRequest::LoadGame   combatpathingrequest.cpp:397
namespace f4m_1411ee4d0 {
class BGSLoadGameBuffer;
class BSPathingRequest;
class BSPathingStreamRead;
class CombatPathingRequest;
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BSPathingRequest {
public:
    virtual void Read(BSPathingStreamRead &);
};
class CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
};

bool BGSLoadGameBuffer_LoadFormID(uint8_t *, uint8_t *);
void CombatFlagsT_LoadGame(uint8_t *, uint8_t *);

uint8_t PathingStreamLoadGame_ctor(uint8_t *, uint8_t *);
void PathingStreamLoadGame_dtor(uint8_t *);
uint8_t * CombatObjectT_Load(uint8_t *);

inline uint32_t decref_20(uint8_t * v1, uint8_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
    }
    return count;
}

// src: PC_PDB_2019 0x1411ee4d0
void CombatPathingRequest::LoadGame(BGSLoadGameBuffer * apLoadGameBuffer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoadGameBuffer;
    uint8_t *v1;
    uint8_t *v2;
    int64_t s18 [2];

    PathingStreamLoadGame_ctor((uint8_t *)s18,a1);
    ((BSPathingRequest *)((uint8_t *)self))->BSPathingRequest::Read(*(BSPathingStreamRead *)((uint8_t *)s18));
    BGSLoadGameBuffer_LoadFormID (a1,(uint8_t *)(self + 0x140));
    CombatFlagsT_LoadGame((uint8_t *)(self + 0x144),a1);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x148), 4, 4);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x14c), 4, 4);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x150), 4, 4);
    v2 = CombatObjectT_Load(a1);
    v1 = *(uint8_t **)(self + 0x158);
    if (v1 != v2) {
        if (v2 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 8));
        }
        *(uint8_t **)(self + 0x158) = v2;
        if (v1 != (uint8_t *)0x0) {
            v2 = v1 + 8;
            decref_20(v1, v2);
        }
    }
    (*(void (**)(int64_t *, uint8_t *))(s18[0] + 0x70))(s18,self + 0x160);
    CombatObjectT_Load(a1);
    PathingStreamLoadGame_dtor((uint8_t *)s18);
    return;
}
}   // namespace f4m_1411ee4d0

// @f4 0x1411ee5c0
// CombatPathingRequestStandard::GetType   combatpathingrequest.cpp:39
namespace f4m_1411ee5d0 {
extern const char DAT_142d7a3c8[];  // "CombatPathingRequestStandard"
extern unsigned DAT_145ada648;
extern unsigned DAT_145ada64c;

extern "C" void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int caseMode, int flags);

// src: PDB 1.10.155 - CombatPathingRequestStandard::GetType
unsigned int CombatPathingRequestStandard_GetType(void* self)
{
    unsigned int guard = DAT_145ada64c;
    if ((guard & 1) == 0) {
        unsigned int aiCRC = 0;
        DAT_145ada64c = guard | 1;
        BSCRC32_GenerateCRC(&aiCRC, DAT_142d7a3c8, 0, 0);
        DAT_145ada648 = aiCRC;
        return aiCRC;
    }
    return DAT_145ada648;
}
}   // namespace f4m_1411ee5d0

// @f4 0x1411ee620
// CombatPathingRequestAdapter::CopyTo   combatpathingrequest.cpp:421
namespace f4m_1411ee630 {
// src: PC_PDB_2019 0x1411ee630 (declaration types; members are read and written at byte offsets)

uint8_t* BSTSmartPointer_op_assign(uint8_t*, uint8_t*);
uint8_t* CombatPathingSearchArea_Clone(uint8_t*);
void BSPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequestAdapter_CopyTo(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    uint64_t t5;
    int32_t r6;
    BSPathingRequest_CopyTo(self, a1);
    *(uint32_t*)(a1 + 0x140) = *(uint32_t*)(self + 0x140);
    *(uint32_t*)(a1 + 0x144) = *(uint32_t*)(self + 0x144);
    *(uint32_t*)(a1 + 0x14c) = *(uint32_t*)(self + 0x14c);
    BSTSmartPointer_op_assign((a1 + 0x160), (self + 0x160));
    t0 = *(uint64_t*)(self + 0x158);
    if ((t0 != (uint64_t)0)) {
        r1 = CombatPathingSearchArea_Clone((uint8_t*)t0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(a1 + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(a1 + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x168);
    t5 = *(uint64_t*)(a1 + 0x168);
    if ((t4 != t5)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(a1 + 0x168) = v2;
        if ((t5 != (uint64_t)0)) {
            r6 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
            if ((r6 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
            }
        }
    }
}
}   // namespace f4m_1411ee630

// @f4 0x1411ee710
// CombatPathingRequestAdapter::GetType   combatpathingrequest.cpp:40
namespace f4m_1411ee720 {
extern unsigned int DAT_145ada654;
extern unsigned int DAT_145ada650;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatPathingRequestAdapter type object's CRC getter (it does not use the object).
struct CombatPathingRequestAdapter_1411ee720 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatPathingRequestAdapter", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatPathingRequestAdapter_1411ee720::GetTypeCRC() const
{
    if (!(DAT_145ada654 & 1))
    {
        DAT_145ada654 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatPathingRequestAdapter", 0, 0);
        DAT_145ada650 = crc;
    }
    return DAT_145ada650;
}
}   // namespace f4m_1411ee720

// @f4 0x1411ee770
// CombatPathingRequestAdapter::SaveGame   combatpathingrequest.cpp:433
namespace f4m_1411ee780 {
class BGSSaveGameBuffer;

class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void WriteObject(void* object);
};

// Stack image of a PathingStreamSaveGame: built and torn down by its out-of-line constructor and destructor.
struct PathingStreamSaveGameData {
    const void* const* vtable;
    BGSSaveGameBuffer* buffer;
};

PathingStreamSaveGameData* PathingStreamSaveGame_ctor(PathingStreamSaveGameData* stream, BGSSaveGameBuffer* buffer);
void PathingStreamSaveGame_dtor(PathingStreamSaveGameData* stream);

class CombatPathingRequestAdapter {
public:
    void* GetRequestData() { return reinterpret_cast<uint8_t*>(this) + 0x168; }
    void CombatPathingRequest_SaveGame(BGSSaveGameBuffer* buffer);
    void CombatPathingRequestAdapter_SaveGame(BGSSaveGameBuffer* buffer);
};

// Saves the base request, then the adapted request data through a pathing stream.
void CombatPathingRequestAdapter::CombatPathingRequestAdapter_SaveGame(BGSSaveGameBuffer* buffer) {
    CombatPathingRequest_SaveGame(buffer);
    PathingStreamSaveGameData stream;
    PathingStreamSaveGame_ctor(&stream, buffer);
    reinterpret_cast<BSPathingStreamWrite*>(&stream)->WriteObject(GetRequestData());
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace f4m_1411ee780

// @f4 0x1411ee7d0
// CombatPathingRequestAdapter::LoadGame   combatpathingrequest.cpp:443
namespace f4m_1411ee7e0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void CombatPathingRequest_LoadGame();
void PathingStreamLoadGame_ctor(uint64_t, uint64_t);
void PathingStreamLoadGame_dtor(uint64_t);

void CombatPathingRequestAdapter_LoadGame(int64_t argument1,uint64_t argument2)

{
  int64_t alStack_18 [2];
  
  CombatPathingRequest_LoadGame();
  PathingStreamLoadGame_ctor((uint64_t)(alStack_18),(uint64_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((alStack_18[0] + 0x68)))((uint64_t)(alStack_18), (uint64_t)(argument1 + 0x168));
  PathingStreamLoadGame_dtor((uint64_t)(alStack_18));
  return;
}
}   // namespace f4m_1411ee7e0

// @f4 0x1411ee830
// CombatPathingRequestMultiGoal::SetupSearch   combatpathingrequest.cpp:487
namespace f4m_1411ee840 {
// CombatPathingRequestMultiGoal virtual function slot 8: unless flag bit 1 is set, marks the path state of the given
// context; always reports success.  src: RTTI (owner class)

struct PathState
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	bool marked;     // 10
};

PathState* CombatNavmeshSearch_GetSearchPolicy(void* a_context);

class CombatPathingRequestMultiGoal  // src: RTTI
{
public:
	bool IsFlag1Set() const { return ((flags >> 1) & 1) != 0; }

	bool CombatPathingRequestMultiGoal_SetupSearch(void* a_context);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint32_t unk140;   // 140
	uint32_t flags;    // 144
};

bool CombatPathingRequestMultiGoal::CombatPathingRequestMultiGoal_SetupSearch(void* a_context)
{
	if (!IsFlag1Set())
		CombatNavmeshSearch_GetSearchPolicy(a_context)->marked = true;
	return true;
}
}   // namespace f4m_1411ee840

// @f4 0x1411eec60
// CombatPathingRequestMultiGoal::GetBuilderType   combatpathingrequest.cpp:42
namespace f4m_1411eec70 {
void CombatPathBuilderUtilities_GetBuilderType();

void CombatPathingRequestMultiGoal_GetBuilderType(void)
{
    CombatPathBuilderUtilities_GetBuilderType();
    return;
}
}   // namespace f4m_1411eec70

// @f4 0x1411eec70
// CombatPathingRequestMultiGoal::CreateBuilder   combatpathingrequest.cpp:43
namespace f4m_1411eec80 {
uint8_t * CombatPathBuilderUtilities_CreateBuilder(uint8_t *, uint8_t *);
uint8_t * CombatPathBuilderUtilities_CreateBuilder_2(uint8_t *, uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint8_t * CombatPathingRequestMultiGoal_CreateBuilder(uint8_t *self, uint8_t *a1)
{
    uint8_t *v1;

    if (((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) && ((!bit_1(*(uint32_t *)(self + 0x144)) || (((uint8_t)self[0x144] & 1) != 0)))) {
        v1 = CombatPathBuilderUtilities_CreateBuilder (self,a1);
        return v1;
    }
    v1 = CombatPathBuilderUtilities_CreateBuilder_2 (self,a1);
    return v1;
}
}   // namespace f4m_1411eec80

// @f4 0x1411eecb0
// CombatPathingRequestMultiGoal::CopyTo   combatpathingrequest.cpp:474
namespace f4m_1411eecc0 {
// src: PC_PDB_2019 0x1411eecc0 (declaration types; members are read and written at byte offsets)

bool BSTArray_CopyTo(uint8_t*, uint8_t*);
uint8_t* BSTSmartPointer_op_assign(uint8_t*, uint8_t*);
uint8_t* CombatPathingSearchArea_Clone(uint8_t*);
void BSPathingRequest_CopyTo(uint8_t*, uint8_t*);

void CombatPathingRequestMultiGoal_CopyTo(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    BSPathingRequest_CopyTo(self, a1);
    *(uint32_t*)(a1 + 0x140) = *(uint32_t*)(self + 0x140);
    *(uint32_t*)(a1 + 0x144) = *(uint32_t*)(self + 0x144);
    *(uint32_t*)(a1 + 0x14c) = *(uint32_t*)(self + 0x14c);
    BSTSmartPointer_op_assign((a1 + 0x160), (self + 0x160));
    t0 = *(uint64_t*)(self + 0x158);
    if ((t0 != (uint64_t)0)) {
        r1 = CombatPathingSearchArea_Clone((uint8_t*)t0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(a1 + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(a1 + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    BSTArray_CopyTo((self + 0x168), (a1 + 0x168));
}
}   // namespace f4m_1411eecc0

// @f4 0x1411eed70
// CombatPathingRequestMultiGoal::GetType   combatpathingrequest.cpp:41
namespace f4m_1411eed80 {
extern unsigned int DAT_145ada65c;
extern unsigned int DAT_145ada658;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatPathingRequestMultiGoal type object's CRC getter (it does not use the object).
struct CombatPathingRequestMultiGoal_1411eed80 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatPathingRequestMultiGoal", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatPathingRequestMultiGoal_1411eed80::GetTypeCRC() const
{
    if (!(DAT_145ada65c & 1))
    {
        DAT_145ada65c |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatPathingRequestMultiGoal", 0, 0);
        DAT_145ada658 = crc;
    }
    return DAT_145ada658;
}
}   // namespace f4m_1411eed80

// @f4 0x1411eedd0
// CombatPathingRequestMultiGoal::SaveGame   combatpathingrequest.cpp:597
namespace f4m_1411eede0 {
__int64 BGSSaveGameBuffer_SaveVariableSizedValue(__int64, int);
void BGSSaveGameBuffer_ExpandBuffer(__int64, int);
void PathingStreamSaveGame_ctor(__int64, __int64);
void PathingStreamSaveGame_dtor(__int64);
void CombatPathingRequest_SaveGame();
void BSPathingLocation_Write(__int64, __int64);

void CombatPathingRequestMultiGoal_SaveGame(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    unsigned int value;
    __int64 count;
    __int64 value2;
    __int64 value3;
    __int64 ptr2;
    unsigned int value4;
    float f;
    unsigned int value5;
    unsigned int value6;
    float f2;
    __int64 ptr3;
    __int64 value7;
    CombatPathingRequest_SaveGame();
    PathingStreamSaveGame_ctor((__int64)&locals, obj2);
    __int64 ptr = obj + 360;
    __int64 index = 0;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x178);
    } else {
        value = (unsigned int)index;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(obj2, value);
    if (value != 0) {
        count = value;
        do {
            value2 = *(__int64*)ptr;
            value3 = (__int64)&locals;
            ptr2 = value2 + index;
            BSPathingLocation_Write(ptr2, value3);
            value4 = *(int*)((char*)obj2 + 0x14);
            f = *(float*)((char*)ptr2 + 0x30);
            value5 = value4 + 4;
            if (value5 > (unsigned int)*(int*)((char*)obj2 + 0x10)) {
                BGSSaveGameBuffer_ExpandBuffer(obj2, value5);
            }
            *(float*)((char*)(__int64)(unsigned int)*(int*)((char*)obj2 + 0x14) + *(__int64*)((char*)obj2 + 8)) = f;
            *(int*)((char*)obj2 + 0x14) = value5;
            value6 = value5 + 4;
            f2 = *(float*)((char*)ptr2 + 0x38);
            if (value6 > (unsigned int)*(int*)((char*)obj2 + 0x10)) {
                BGSSaveGameBuffer_ExpandBuffer(obj2, value6);
            }
            ptr3 = (unsigned int)*(int*)((char*)obj2 + 0x14);
            value7 = *(__int64*)((char*)obj2 + 8);
            index += 64;
            *(float*)((char*)ptr3 + value7) = f2;
            *(int*)((char*)obj2 + 0x14) = value6;
            --count;
        } while (count != 0);
    }
    unsigned int value8 = *(int*)((char*)obj2 + 0x14);
    unsigned int value9 = *(int*)((char*)obj + 0x198);
    unsigned int value10 = value8 + 4;
    if (value10 > (unsigned int)*(int*)((char*)obj2 + 0x10)) {
        BGSSaveGameBuffer_ExpandBuffer(obj2, value10);
    }
    *(int*)((char*)(__int64)(unsigned int)*(int*)((char*)obj2 + 0x14) + *(__int64*)((char*)obj2 + 8)) = value9;
    __int64 value11 = (__int64)&locals;
    *(int*)((char*)obj2 + 0x14) = value10;
    PathingStreamSaveGame_dtor(value11);
}
}   // namespace f4m_1411eede0

// @f4 0x1411eeff0
// CombatPathingRequestBuilder::BuildPath   combatpathingrequest.cpp:53
namespace f4m_1411ef000 {
extern uint8_t DAT_1458cd0a8;
extern uint32_t DAT_1458cd0c8;
extern uint8_t QInstance_2_destroy_instance;

struct Param_1411ef000
{
    void* target;                                  
};

struct RefObject_1411ef000
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual RefObject_1411ef000* unk78(Param_1411ef000* arg) = 0;

    long refCount;                                 
    void* linked;                                  
};

void BSPathManager_ctor(void* table);
void atexit_f(void* table);
RefObject_1411ef000* BSPathManager_GetRequestPathBuilder(void* table, RefObject_1411ef000** slot);
void BSPathManager_SetRequestPathBuilder(void* table, RefObject_1411ef000** slot, RefObject_1411ef000* object);
void BSPathingSolution_CopyTo(void* first, void* second);

static inline void EnsureInitialized_1411ef000()
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        BSPathManager_ctor(&DAT_1458cd0a8);
        atexit_f(&QInstance_2_destroy_instance);
    }
}

static inline void ReleaseReference_1411ef000(RefObject_1411ef000* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

bool CombatPathingRequestBuilder_BuildPath(void* unused, RefObject_1411ef000** slot, Param_1411ef000* param)
{
    RefObject_1411ef000* object = *slot;
    if (object != 0)
        _InterlockedIncrement(&object->refCount);

    EnsureInitialized_1411ef000();

    RefObject_1411ef000* result = BSPathManager_GetRequestPathBuilder(&DAT_1458cd0a8, &object);
    ReleaseReference_1411ef000(object);

    if (result == 0)
    {
        result = (*slot)->unk78(param);

        RefObject_1411ef000* stored = *slot;
        if (stored != 0)
            _InterlockedIncrement(&stored->refCount);

        EnsureInitialized_1411ef000();
        BSPathManager_SetRequestPathBuilder(&DAT_1458cd0a8, &stored, result);
        ReleaseReference_1411ef000(stored);
    }

    const bool changed = result->unk08();
    if (changed && param->target != result->linked)
        BSPathingSolution_CopyTo(result->linked, param->target);

    return changed;
}
}   // namespace f4m_1411ef000

// @f4 0x1411ef1b0
// CombatPathingDebugData::~CombatPathingDebugData   combatpathingrequest.cpp:650
namespace f4m_1411ef1c0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray_1411ef1c0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1411ef1c0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class VirtualRefCounted_1411ef1c0 {
public:
    virtual void* DeleteThis(unsigned flags) throw();
    volatile long refCount;
};

struct StoredRef_1411ef1c0 {
    VirtualRefCounted_1411ef1c0* value;
    ~StoredRef_1411ef1c0() throw()
    {
        VirtualRefCounted_1411ef1c0* p = value;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
};

class CombatBase_FUN_14108a530
{
public:
    virtual ~CombatBase_FUN_14108a530() throw();
};

void ClearArray_f(StoredArray_1411ef1c0* array, bool flag) throw();

// src: RTTI (class name)
class CombatPathingDebugData : public CombatBase_FUN_14108a530
{
public:
    virtual ~CombatPathingDebugData() throw();

    char pad08[8];
    StoredArray_1411ef1c0 array;        // 0x10
    StoredRef_1411ef1c0 ref;            // 0x28
    char pad30[8];
    BSFixedString name;                 // 0x38
};

CombatPathingDebugData::~CombatPathingDebugData() throw()
{
    ClearArray_f(&array, true);
}
}   // namespace f4m_1411ef1c0

// @f4 0x1411ef240
// CombatPathingDebugData::SaveGame   combatpathingrequest.cpp:753
namespace f4m_1411ef250 {
// Engine layouts and member names. src: PDB 1.10.155
struct BGSSaveGameBuffer;
struct CombatPathingDebugData;
struct CombatFlags {
    int flags;
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long refCount;
};
struct BSPathingSolution;

struct PathingRequestPtr {
    BSPathingRequest* pPtr;

    explicit PathingRequestPtr(BSPathingRequest* request) : pPtr(request) {
        if (request)
            _InterlockedIncrement(&request->refCount);
    }

    ~PathingRequestPtr() {
        BSPathingRequest* request = pPtr;
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }
};

struct BSPathingStreamWrite {
    virtual bool DoWriteString(const BSFixedString&) = 0;
    virtual bool DoWriteFloat(float) = 0;
    virtual bool DoWriteUInt64(uint64_t) = 0;
    virtual bool DoWriteInt64(int64_t) = 0;
    virtual bool DoWriteUInt32(uint32_t) = 0;
    virtual bool DoWriteInt32(int) = 0;
    virtual bool DoWriteUInt16(uint16_t) = 0;
    virtual bool DoWriteInt16(int16_t) = 0;
    virtual bool DoWriteUInt8(uint8_t) = 0;
    virtual bool DoWriteChar(char) = 0;
    virtual bool DoWriteBool(bool) = 0;
    virtual bool DoWriteNumericID(uint32_t) = 0;
    virtual bool DoWritePathingRequest(const PathingRequestPtr&) = 0;
    virtual bool DoWritePathingSolution(BSPathingSolution* const&) = 0;
};

struct PathingStreamSaveGame;
extern "C" {
    void CombatFlagsT_SaveGame(CombatFlags*, BGSSaveGameBuffer*);
    void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer*, const char*, bool);
    void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer*, uint32_t);
    void PathingStreamSaveGame_ctor(PathingStreamSaveGame*, BGSSaveGameBuffer*);
    void PathingStreamSaveGame_dtor(PathingStreamSaveGame*);
    void CombatObjectT_SaveGame(CombatPathingDebugData*, BGSSaveGameBuffer*);
    const char* BSFixedString_QString(const BSFixedString*);
}

struct PathingStreamSaveGame {
    const void* vtable;
    BGSSaveGameBuffer* apSaveGameBuffer;

    explicit PathingStreamSaveGame(BGSSaveGameBuffer* buffer) { PathingStreamSaveGame_ctor(this, buffer); }
    ~PathingStreamSaveGame() { PathingStreamSaveGame_dtor(this); }

    BSPathingStreamWrite& Writer() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T* Data() const { return static_cast<const T*>(data); }
};

template <class T>
uint32_t SaveArraySize(BGSSaveGameBuffer* buffer, const BSTArray<T>* array) {
    uint32_t count = array ? array->size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, count);
    return count;
}

struct BSNavmeshInfo {
    uint32_t numericID;
};

struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    uint16_t usTriangle;

    void Write(BSPathingStreamWrite& stream) const {
        uint32_t id = 0;
        if (pNavMeshInfo)
            id = pNavMeshInfo->numericID;
        stream.DoWriteNumericID(id);
        stream.DoWriteUInt16(usTriangle);
    }
};

struct BSNavmeshTriLocation : BSNavmeshTriHandle {
    NiPoint3 Location;

    void Write(BSPathingStreamWrite& stream) const {
        BSNavmeshTriHandle::Write(stream);
        stream.DoWriteFloat(Location.x);
        stream.DoWriteFloat(Location.y);
        stream.DoWriteFloat(Location.z);
    }
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;

    void Write(BSPathingStreamWrite& stream) const {
        BSNavmeshTriHandle::Write(stream);
        stream.DoWriteInt32(iEdgeIndex);
    }
};

struct TrianglePair {
    BSNavmeshTriLocation first;
    BSNavmeshTriLocation second;

    void Write(BSPathingStreamWrite& stream) const {
        first.Write(stream);
        second.Write(stream);
    }
};

struct DebugGoal {
    TrianglePair triangles;
    uint8_t firstFlag;
    uint8_t secondFlag;

    void Write(BSPathingStreamWrite& stream) const {
        triangles.Write(stream);
        stream.DoWriteUInt8(firstFlag);
        stream.DoWriteUInt8(secondFlag);
    }
};

struct CombatPathingDebugData {
    struct PathData {
        BSTArray<TrianglePair> TriangleArray;
        BSTArray<BSNavmeshTriLocation> TrianglePathArray;
        BSTArray<DebugGoal> GoalArray;
        BSTArray<BSNavmeshEdgeHandle> InvalidEdgeArray;
        BSPathingSolution* spPath;
    };

    const void* vtable;
    uint32_t refCount;
    BSTArray<PathData*> PathDataArray;
    BSPathingRequest* spRequest;
    CombatFlags Flags;
    BSFixedString Name;
};

// CombatPathingDebugData::SaveGame. src: PDB 1.10.155
extern "C" void CombatPathingDebugData_SaveGame(CombatPathingDebugData* debugData, BGSSaveGameBuffer* buffer) {
    CombatObjectT_SaveGame(debugData, buffer);
    PathingStreamSaveGame stream(buffer);
    PathingRequestPtr request(debugData->spRequest);
    stream.Writer().DoWritePathingRequest(request);

    const auto* paths = &debugData->PathDataArray;
    const uint32_t pathCount = paths ? debugData->PathDataArray.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, pathCount);
    if (pathCount) {
        size_t pathsLeft = pathCount;
        size_t pathIndex = 0;
        do {
            const auto* data = paths->Data();
            const uint32_t triangleCount = SaveArraySize(buffer, &data[pathIndex]->TriangleArray);
            for (uint32_t index = 0; index < triangleCount; ++index)
                data[pathIndex]->TriangleArray.Data()[index].Write(stream.Writer());

            const auto* trianglePath = data[pathIndex];
            const uint32_t trianglePathCount = &trianglePath->TrianglePathArray ? trianglePath->TrianglePathArray.size : 0;
            BGSSaveGameBuffer_SaveVariableSizedValue(buffer, trianglePathCount);
            for (uint32_t index = 0; index < trianglePathCount; ++index)
                data[pathIndex]->TrianglePathArray.Data()[index].Write(stream.Writer());

            const auto* goals = data[pathIndex];
            const uint32_t goalCount = &goals->GoalArray ? goals->GoalArray.size : 0;
            BGSSaveGameBuffer_SaveVariableSizedValue(buffer, goalCount);
            for (uint32_t index = 0; index < goalCount; ++index)
                data[pathIndex]->GoalArray.Data()[index].Write(stream.Writer());

            const auto* invalidEdges = data[pathIndex];
            const uint32_t invalidEdgeCount = &invalidEdges->InvalidEdgeArray ? invalidEdges->InvalidEdgeArray.size : 0;
            BGSSaveGameBuffer_SaveVariableSizedValue(buffer, invalidEdgeCount);
            for (uint32_t index = 0; index < invalidEdgeCount; ++index)
                data[pathIndex]->InvalidEdgeArray.Data()[index].Write(stream.Writer());

            stream.Writer().DoWritePathingSolution(data[pathIndex++]->spPath);
        } while (--pathsLeft);
    }
    CombatFlagsT_SaveGame(&debugData->Flags, buffer);
    BGSSaveGameBuffer_SaveString(buffer, BSFixedString_QString(&debugData->Name), false);
}
}   // namespace f4m_1411ef250

// @f4 0x1411efd40
// CombatPathingDebugData::GetObjectType   combatpathingrequest.cpp:45
namespace f4m_1411efd50 {
extern uint32_t DAT_145ada664, DAT_145ada660;
extern const char DAT_142d7a598[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingDebugData; caches the registered type ID.
uint32_t CombatPathingDebugData_GetObjectType() {
    if (!(DAT_145ada664 & 1)) {
        DAT_145ada664 |= 1;
        return DAT_145ada660 = CombatObjectBase_GenerateClassType(DAT_142d7a598);
    }
    return DAT_145ada660;
}
}   // namespace f4m_1411efd50

// @f4 0x1411efe80
// <lambda_8f960104141456e33806b512007b9d8c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411efe90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8f960104_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411efe90

// @f4 0x1411eff00
// <lambda_47b6d0e64a63f17ad1e2b8a422966de4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411eff10 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_47b6d0e6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411eff10

// @f4 0x1411eff90
// <lambda_eab367b2a2bb0768d54f5d65b18b99db>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411effa0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_eab367b2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411effa0

// @f4 0x1411effb0
// <lambda_eab367b2a2bb0768d54f5d65b18b99db>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411effc0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_eab367b2(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1411effc0

// @f4 0x1411f0000
// <lambda_ff6b1945acfd2ff4abff99e4e2a9dda7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411f0010 {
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
void BSResource_EntryDBBase_ForceLoadEntry_2(ObjectRegistry* registry, Object* object);

bool lambda_ff6b1945_op_call(void*, Object* const& entry)
{
    Object* object = entry;
    RegistryOwner* owner = DAT_1438ccfd0;
    const uint32_t state = object->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&owner->registry, object);
        (void)object->flags;
    }
    return true;
}
}   // namespace f4m_1411f0010

// @f4 0x1411f0050
// <lambda_ff6b1945acfd2ff4abff99e4e2a9dda7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411f0060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ff6b1945(ManagedObject* const& object)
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
}   // namespace f4m_1411f0060

// @f4 0x1411f00d0
// <lambda_e605f7e88eeafd74738f9b7dda47583c>::operator()   staticavoidnodemanager.h:143
namespace f4m_1411f00e0 {
struct Result {
    uint64_t unknown000;
};

struct Value {
    int unknown000;
};

struct Object {
    Value* unknown000;
    uint64_t unknown008;
};

extern "C" int BSTArray_ForEach(void* context, Result* result);

int lambda_e605f7e8_op_call(Object* object, void* source, void* context)
{
    Result result;
    result.unknown000 = object->unknown008;
    object->unknown000->unknown000 = BSTArray_ForEach(context, &result);
    return object->unknown000->unknown000;
}
}   // namespace f4m_1411f00e0

// @f4 0x1411f0270
// CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>   combatmathutilities.h:342
namespace f4m_1411f0280 {
extern "C" uint32_t BSTArray_Add_2(void* self);

struct FUN_1411f0280_Struct {
    uint32_t flags;
    uint32_t pad04;
    void* data;
};

extern "C" void CombatMathUtilities_ShapeCollection_AddShape(FUN_1411f0280_Struct* self, uint16_t value, uint16_t value2)
{
    uint32_t index = BSTArray_Add_2(self);
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = static_cast<uint8_t*>(self->data);
    }
    uint64_t offset = static_cast<uint64_t>(index) * 0xA0;
    *reinterpret_cast<uint16_t*>(base + offset) = value2;
}
}   // namespace f4m_1411f0280

// @f4 0x1411f02c0
// CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>   combatmathutilities.h:343
namespace f4m_1411f02d0 {
struct ItemArray;

uint32_t BSTArray_Add_2(ItemArray*, void*) throw();

struct GenericShape
{
    uint16_t usID;
    uint8_t field2;
    uint8_t flags;
};

struct CombatFlags
{
    unsigned char value;
};

struct SmallArray
{
    uint32_t size;
    uint32_t pad;

    GenericShape& operator[](uint32_t index)
    {
        uint8_t* base = (size & 0x80000000u)
            ? (uint8_t*)this + 8
            : *(uint8_t**)((uint8_t*)this + 8);
        return *(GenericShape*)(base + (uint64_t)index * 0xa0);
    }
};

struct ShapeCollection
{
    SmallArray ShapeArray;
};

void CombatMathUtilities_ShapeCollection_AddShape_2(ShapeCollection* self, const GenericShape& arShape, uint16_t ausID, CombatFlags aFlags)
{
    uint32_t index = BSTArray_Add_2((ItemArray*)self, (void*)(uintptr_t)&arShape);
    self->ShapeArray[index].usID = ausID;
    self->ShapeArray[index].flags |= aFlags.value;
}
}   // namespace f4m_1411f02d0

// @f4 0x1411f0330
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::AppendTo<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >   bstarray.inl:219
namespace f4m_1411f0340 {
struct SmallEntryArray;

extern const void* DAT_142c496c8[];
extern const void* DAT_142d0ef30[];

struct ArrayAllocator
{
    const void* const* dispatch;
    SmallEntryArray* array;

    ArrayAllocator(SmallEntryArray* owner) : dispatch(DAT_142d0ef30), array(owner) {}
    void Reset() { dispatch = DAT_142c496c8; }
};

struct SmallEntryArray
{
    enum { EntrySize = 0xa0, InlineCapacity = 2 };
    uint32_t capacityAndStorage;
    union
    {
        void* heapStorage;
        unsigned char inlineStorage[InlineCapacity * EntrySize];
    };
    uint32_t count;

    uint32_t Capacity() const { return capacityAndStorage & 0x7fffffff; }

    const unsigned char* Data() const
    {
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return static_cast<const unsigned char*>(heapStorage);
    }

    const unsigned char* Begin() const
    {
        if (!count)
            return 0;
        return Data();
    }

    const unsigned char* End() const
    {
        if (!count)
            return 0;
        return Data() + static_cast<size_t>(count) * EntrySize;
    }
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t required, uint32_t entrySize);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator, uint32_t capacity, uint32_t entrySize);
void BSTArray_ConstructItems(SmallEntryArray* array, uint32_t index, uint32_t count, const unsigned char* source);

bool BSTArray_AppendTo(const SmallEntryArray* source, SmallEntryArray* destination)
{
    uint32_t required = source->count;
    const uint32_t capacity = destination->Capacity();
    required += destination->count;
    if (capacity < required)
    {
        ArrayAllocator allocator(destination);
        if (!BSTArrayBase_SetAllocSize(&destination->count, &allocator, capacity, required, SmallEntryArray::EntrySize))
            return false;
    }

    const unsigned char* entry = source->Begin();
    const unsigned char* end = source->End();
    if (entry == end)
        return true;
    for (; entry != end; entry += SmallEntryArray::EntrySize)
    {
        uint32_t index;
        {
            ArrayAllocator allocator(destination);
            index = BSTArrayBase_AddUninitialized(&destination->count, &allocator, destination->Capacity(), SmallEntryArray::EntrySize);
            allocator.Reset();
        }
        if (index != UINT32_MAX)
            BSTArray_ConstructItems(destination, index, 1, entry);
    }
    return true;
}
}   // namespace f4m_1411f0340

// @f4 0x1411f0470
// ClearArray<CombatPathingDebugData::PathData,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1411f0480 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void CombatPathingDebugData_PathData_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_f(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            CombatPathingDebugData_PathData_dtor(element);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1411f0480

// @f4 0x1411f0540
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::ConstructItems<CombatPathingLocationWeightedGoal const &>   bstarray.inl:1352
namespace f4m_1411f0550 {
void BSPathingLocation_ctor(void* dest, void* src);

struct Entry64
{
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

struct Owner64
{
    Entry64* entries;
};

void BSTArray_ConstructItems_2(Owner64* owner, uint32_t index, uint32_t count, Entry64* source)
{
    Entry64* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            BSPathingLocation_ctor(entry, source);
            entry->unk30 = source->unk30;
            entry->unk38 = source->unk38;
        }
        ++entry;
    }
}
}   // namespace f4m_1411f0550

// @f4 0x1411f05a0
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::CopyTo<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1411f05b0 {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arSource);

    char cData[0x30];
};

struct __declspec(align(8)) GoalWeight_1411f05b0
{
    GoalWeight_1411f05b0& operator=(const GoalWeight_1411f05b0& arSource)
    {
        fValue = arSource.fValue;
        return *this;
    }

    float fValue;
};

class CombatPathingLocationWeightedGoal
{
public:
    BSPathingLocation Location;
    float fWeight;
    GoalWeight_1411f05b0 Goal;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ElementArray64
{
public:
    bool Resize(uint32_t auiSize);
};

template <>
inline bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ElementArray64*>(this)->Resize(auiSize);
}

// src: PC_PDB_2019 0x1411f05b0
template <>
template <>
bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::CopyTo<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>(BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatPathingLocationWeightedGoal)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411f05b0

// @f4 0x1411f0a00
// Find<BSFastNavmeshEdgeHandle,<lambda_f363a52c3e749bdb1b882f0ff0391326>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1411f0a10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1411f0a10(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1411f0a10

// @f4 0x1411f0a50
// Find<BSFastNavmeshEdgeHandle,<lambda_ff35ff260cfde6cdedaf01854403d997>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_1411f0a60 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_1411f0a60(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_1411f0a60

// @f4 0x1411f0cb0
// Find<CombatMathUtilities::GenericShape,<lambda_092256a22e860fc2d79892e3de959eaa>,BSTSmallArrayHeapAllocator<320>,unsigned short>   bstarrayalg.h:197
namespace f4m_1411f0cc0 {
struct Entry_1411f0cc0 {
    uint16_t id;
    char pad[0xa0 - 2];
};

struct Holder_1411f0cc0 {
    uint32_t capacity;     // 0x00: high bit = inline storage
    uint32_t pad04;
    Entry_1411f0cc0* heap; // 0x08
    char pad10[0x148 - 0x10];
    uint32_t size;         // 0x148

    int Find_f(const uint16_t* key, uint32_t start);
};

int Holder_1411f0cc0::Find_f(const uint16_t* key, uint32_t start)
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        Entry_1411f0cc0* data = (capacity & 0x80000000) ? (Entry_1411f0cc0*)&heap : heap;
        if (data[i].id == *key)
            result = i;
    }
    return result;
}
}   // namespace f4m_1411f0cc0

// @f4 0x1411f0d10
// BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<CombatPathingDebugData::PathData> >   bstarray.h:676
namespace f4m_1411f0d20 {
// BSTArray_ForEach_2: destroys every item an array points to with CombatPathingDebugData_PathData_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Item;

void CombatPathingDebugData_PathData_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_2(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            CombatPathingDebugData_PathData_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace f4m_1411f0d20

// @f4 0x1411f0da0
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_1856b3b620f0707cf6117bd8bc4a5821> >   bstarray.h:712
namespace f4m_1411f0db0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_1856b3b620f0707cf6117bd8bc4a5821_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest1856b3b620f0707cf6117bd8bc4a5821 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_1856b3b620f0707cf6117bd8bc4a5821_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_3(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_3<ShapeTest1856b3b620f0707cf6117bd8bc4a5821>(ShapeTest1856b3b620f0707cf6117bd8bc4a5821& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411f0db0

// @f4 0x1411f0e70
// BSTArray<CombatMathUtilities::GenericShape,BSTSmallArrayHeapAllocator<320> >::ForEach<<lambda_3763d2dd6e8c9375ffa99844776858f3> >   bstarray.h:712
namespace f4m_1411f0e80 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_3763d2dd6e8c9375ffa99844776858f3_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest3763d2dd6e8c9375ffa99844776858f3 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::kContinue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::kContinue;
        }
        return BSContainer::kStop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_3763d2dd6e8c9375ffa99844776858f3_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_4(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_4<ShapeTest3763d2dd6e8c9375ffa99844776858f3>(ShapeTest3763d2dd6e8c9375ffa99844776858f3& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1411f0e80

// @f4 0x1411f1000
// BSTHashMapBase<BSTHashMapTraits<BSNavmeshInfo const *,StaticAvoidNodeArray *,BSTDefaultScatterTable<BSNavmeshInfo const *,StaticAvoidNodeArray *> > >::ForEach<<lambda_e605f7e88eeafd74738f9b7dda47583c>   bsthashmap.h:332
namespace f4m_1411f1010 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ForEachImpl(void*);

void BSTHashMapBase_ForEach(Object* apArg1)
{
    BSTScatterTableBase_ForEachImpl(&apArg1->m8);
}
}   // namespace f4m_1411f1010

// @f4 0x1411f1240
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestMultiGoal const >   combatpathbuilder.inl:82
namespace f4m_1411f1250 {
// src: PC_PDB_2019 0x1411f1250 (Game/AI/Combat/CombatPathingRequest.cpp)

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };

    unsigned GenerateCRC(unsigned& crc, const char* __restrict data, ForceCaseMode mode, unsigned len) throw();
}

// uiclassType of CombatPathBuilderStandard / CombatPathBuilderOpen (function-local statics) and their init guards
extern unsigned DAT_145a59514;
extern unsigned DAT_145a59518;
extern unsigned DAT_145a5951c;
extern unsigned DAT_145a59520;

class CombatPathBuilderStandard
{
public:
    static unsigned GetClassType()
    {
        if (!(DAT_145a59518 & 1))
        {
            DAT_145a59518 |= 1;
            unsigned crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
            DAT_145a59514 = crc;
        }
        return DAT_145a59514;
    }
};

class CombatPathBuilderOpen
{
public:
    static unsigned GetClassType()
    {
        if (!(DAT_145a59520 & 1))
        {
            DAT_145a59520 |= 1;
            unsigned crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
            DAT_145a5951c = crc;
        }
        return DAT_145a5951c;
    }
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to its flags at +0x144)
class CombatPathingRequest
{
public:
    unsigned int GetFlags() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x144);
    }

    bool IsPartial() const { return (GetFlags() & 1) != 0; }
    bool IsOpenPartial() const { if (IsOpen() && IsPartial()) return true; return false; }
    bool IsOpenComplete() const { if (IsOpen() && !IsPartial()) return true; return false; }
    bool IsOpen() const { return ((GetFlags() >> 1) & 1) != 0; }
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
};

namespace CombatPathBuilderUtilities
{
    template <class T>
    unsigned int GetBuilderType(T* apRequest)
    {
        if (apRequest->IsOpenPartial() || apRequest->IsOpenComplete())
            return CombatPathBuilderStandard::GetClassType();
        return CombatPathBuilderOpen::GetClassType();
    }

    template unsigned int GetBuilderType<const CombatPathingRequestMultiGoal>(const CombatPathingRequestMultiGoal* apRequest);

}
}   // namespace f4m_1411f1250

// @f4 0x1411f12f0
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestStandard const >   combatpathbuilder.inl:82
namespace f4m_1411f1300 {
struct CombatPathBuilderHost {
    unsigned char unk000[0x144];
    unsigned int flags144;
    int CombatPathBuilderUtilities_GetBuilderType_2();
};

struct CombatPathKey {
    int id;
    CombatPathKey() {}
    CombatPathKey(const CombatPathKey& o) : id(o.id) {}
};

CombatPathKey BSCRC32_GenerateCRC(const char* name, int a, int b);

extern int DAT_145a59514;
extern int DAT_145a59518;

static inline int GetCombatPathKey() {
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        CombatPathKey key = BSCRC32_GenerateCRC("CombatPathBuilderStandard", 0, 0);
        DAT_145a59514 = key.id;
        return key.id;
    }
    return DAT_145a59514;
}

int CombatPathBuilderHost::CombatPathBuilderUtilities_GetBuilderType_2() {
    bool flagged = (flags144 >> 1) & 1;
    int value = flagged ? GetCombatPathKey() : GetCombatPathKey();
    return flagged ? value : value;
}
}   // namespace f4m_1411f1300

// @f4 0x1411f1350
// CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyMultiGoal>   combatpathbuilder.inl:78
namespace f4m_1411f1360 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1411f1360()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1411f1360

// @f4 0x1411f13a0
// CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyMultiGoal>   combatpathbuilder.h:325
namespace f4m_1411f13b0 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
void BSCRC32_GenerateCRC(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyLocationType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC(&typeID, "CombatPathingGoalPolicyLocation", nullptr, nullptr);
        DAT_145a5ce50 = typeID;
    }
    sink->WriteTypeID(DAT_145a5ce50);
}
}   // namespace f4m_1411f13b0

// @f4 0x1411f1420
// BSPathingStreamWrite::Write<BSNavmeshTriLocation>   bspathingstream.h:215
namespace f4m_1411f1430 {
struct FUN_1411f1430_Self {
    void** vtable;
};

struct FUN_1411f1430_Arg {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    float unk10;
    float unk14;
    float unk18;
};

extern "C" bool BSPathingStreamWrite_Write(FUN_1411f1430_Self* self, FUN_1411f1430_Arg* arg)
{
    uint32_t* p = arg->unk00;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    typedef void (*VFunc58)(void*, uint32_t);
    typedef void (*VFunc30)(void*, uint16_t);
    typedef void (*VFunc08)(void*, float);
    void** vtable = self->vtable;
    reinterpret_cast<VFunc58>(vtable[0x58 / 8])(self, value);
    vtable = self->vtable;
    reinterpret_cast<VFunc30>(vtable[0x30 / 8])(self, arg->unk08);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk10);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk14);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk18);
    return true;
}
}   // namespace f4m_1411f1430

// @f4 0x1411f14a0
// AutoRegisterCombatObject<CombatPathingDebugData>::AutoRegisterCombatObject<CombatPathingDebugData>   combatobject.h:106
namespace f4m_1411f14b0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d7a808;
extern char DAT_142d7a848;
extern unsigned int DAT_145ada660;
extern unsigned int DAT_145ada664;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ada664 & 1) == 0) {
        DAT_145ada664 |= 1;
        DAT_145ada660 = CombatObjectBase_GenerateClassType("CombatPathingDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ada660;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d7a808;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d7a848;
    return object;
}
}   // namespace f4m_1411f14b0

// @f4 0x1411f1590
// AutoRegisterCombatObject<CombatPathingSearchArea>::AutoRegisterCombatObject<CombatPathingSearchArea>   combatobject.h:106
namespace f4m_1411f15a0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d7a788;
extern char DAT_142d7a7c8;
extern unsigned int DAT_145ada640;
extern unsigned int DAT_145ada644;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor_2(Registrant* object)
{
    if ((DAT_145ada644 & 1) == 0) {
        DAT_145ada644 |= 1;
        DAT_145ada640 = CombatObjectBase_GenerateClassType("CombatPathingSearchArea");
    }
    unsigned int handle;
    unsigned int id = DAT_145ada640;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d7a788;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d7a7c8;
    return object;
}
}   // namespace f4m_1411f15a0

// @f4 0x1411f1680
// AutoRegisterCreator<CombatPathingDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatPathingDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBas   bstcreatefactory.h:124
namespace f4m_1411f1690 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411f1690

// @f4 0x1411f16d0
// AutoRegisterCreator<CombatPathingRequestAdapter,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<CombatPathingRequestAdapter,BSTSmartPointerPathingFactoryManager<BSPath   bstcreatefactory.h:124
namespace f4m_1411f16e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestAdapter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1411f16e0

// @f4 0x1411f1720
// AutoRegisterCreator<CombatPathingRequestMultiGoal,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<CombatPathingRequestMultiGoal,BSTSmartPointerPathingFactoryManager<BS   bstcreatefactory.h:124
namespace f4m_1411f1730 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d7a6d8[];
extern const void* const DAT_142d7a6f8[];

struct FixedString1411f1730 {
    const char* data;
};

struct FactoryManager1411f1730 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1411f1730* BSTSingletonImplicit_QInstance_2();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString1411f1730& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1411f1730 {
    const void* const* vftable;

    AutoRegisterCreator1411f1730* AutoRegisterCreator_ctor(const FixedString1411f1730& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1411f1730* AutoRegisterCreator1411f1730::AutoRegisterCreator_ctor(const FixedString1411f1730& name)
{
    vftable = DAT_142d7a6d8;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance_2()->factories, name, self);
    vftable = DAT_142d7a6f8;
    return this;
}
}   // namespace f4m_1411f1730

// @f4 0x1411f1770
// AutoRegisterCreator<CombatPathingRequestStandard,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<CombatPathingRequestStandard,BSTSmartPointerPathingFactoryManager<BSPa   bstcreatefactory.h:124
namespace f4m_1411f1780 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1411f1780

// @f4 0x1411f17c0
// AutoRegisterCreator<CombatPathingSearchArea,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatPathingSearchArea,BSTCreateFactoryManager<unsigned int,CombatObjectB   bstcreatefactory.h:124
namespace f4m_1411f17d0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingSearchArea;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411f17d0

// @f4 0x1411f1810
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugDat   bstfactory.h:205
namespace f4m_1411f1820 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingDebugData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1411f1820

// @f4 0x1411f1860
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequ   bstfactory.h:205
namespace f4m_1411f1870 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestAdapter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1411f1870

// @f4 0x1411f18b0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<CombatPathingRe   bstfactory.h:205
namespace f4m_1411f18c0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestMultiGoal;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1411f18c0

// @f4 0x1411f1900
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<CombatPathingReq   bstfactory.h:205
namespace f4m_1411f1910 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_1411f1910

// @f4 0x1411f1950
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchA   bstfactory.h:205
namespace f4m_1411f1960 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingSearchArea;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1411f1960

// @f4 0x1411f19a0
// AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal,CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal,CombatPathingRequestBuilder>   bspathfind.h:553
namespace f4m_1411f19b0 {
class CombatPathingRequestMultiGoal;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_3() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_2(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411f19b0

// @f4 0x1411f1a60
// AutoRegisterPathBuilderFactory<CombatPathingRequestStandard,CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory<CombatPathingRequestStandard,CombatPathingRequestBuilder>   bspathfind.h:553
namespace f4m_1411f1a70 {
class CombatPathingRequestStandard;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_2(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_3() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_2(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411f1a70

// @f4 0x1411f1b20
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_1411f1b30 {
extern const uint8_t DAT_142d7a658;
extern const uint8_t DAT_142d7a698;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_3(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_3(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7a658;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_3(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_3(manager);
    }
    factory->vtable = &DAT_142d7a698;
    return factory;
}
}   // namespace f4m_1411f1b30

// @f4 0x1411f1be0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_1411f1bf0 {
extern const uint8_t DAT_142d7a6d8;
extern const uint8_t DAT_142d7a718;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_3(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_3(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_2(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7a6d8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_3(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_3(manager);
    }
    factory->vtable = &DAT_142d7a718;
    return factory;
}
}   // namespace f4m_1411f1bf0

// @f4 0x1411f1ca0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_1411f1cb0 {
struct PathingFactoryEntry;
struct PathingFactoryTable
{
    PathingFactoryEntry* Entries() const
    {
        const size_t entriesOffset = 0x618;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<PathingFactoryEntry* const*>(storage + entriesOffset);
    }
};

struct PathingFactoryManager
{
    PathingFactoryTable& Factories()
    {
        const size_t factoriesOffset = sizeof(void*);
        return *reinterpret_cast<PathingFactoryTable*>(reinterpret_cast<char*>(this) + factoriesOffset);
    }
};

struct PathingRequestRegistrar
{
    const void* const* dispatch;
    PathingRequestRegistrar* AutoRegisterSmartPtrDerivedPathingType_ctor_3(uint32_t type);
};

extern const void* const DAT_142d7a5d8[];
extern const void* const DAT_142d7a618[];
PathingFactoryManager* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(PathingFactoryTable* table, PathingFactoryEntry* entries, uint32_t hash,
                   const uint32_t* type, PathingRequestRegistrar* const* creator, bool* inserted);
void BSTScatterTableBase_Rehash_3(PathingFactoryTable* table);

PathingRequestRegistrar* PathingRequestRegistrar::AutoRegisterSmartPtrDerivedPathingType_ctor_3(uint32_t type)
{
    dispatch = DAT_142d7a5d8;
    const uint32_t requestType = type;
    PathingRequestRegistrar* creator = this;
    PathingFactoryTable& table = BSTSingletonImplicit_QInstance_2()->Factories();
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, requestType, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_3(&table, table.Entries(), hash, &type, &creator, &inserted))
        BSTScatterTableBase_Rehash_3(&table);
    dispatch = DAT_142d7a618;
    return this;
}
}   // namespace f4m_1411f1cb0

// @f4 0x1411f1d60
// BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>::BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1d70 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1411f1d70

// @f4 0x1411f1d80
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocati   bstarray.inl:43
namespace f4m_1411f1d90 {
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
}   // namespace f4m_1411f1d90

// @f4 0x1411f1da0
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1db0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_3: construct the array allocator and base, then return it.
void* BSTArray_ctor_3(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1db0

// @f4 0x1411f1dc0
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1dd0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1dd0

// @f4 0x1411f1de0
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1df0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_5: construct the array allocator and base, then return it.
void* BSTArray_ctor_5(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1df0

// @f4 0x1411f1e00
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1411f1e10 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1e10

// @f4 0x1411f1f10
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPol   combatpathbuilder.inl:203
namespace f4m_1411f1f20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    Object3* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned short m1e0; // +0x1e0
    uint8_t pad1e2[0x6];
    float m1e8; // +0x1e8
    float m1ec; // +0x1ec
    float m1f0; // +0x1f0
    uint8_t pad1f4[0x4];
    unsigned char m1f8; // +0x1f8
};

struct Object2
{
    Object4* m0; // +0x0
    void* __restrict m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    int m18; // +0x18
    unsigned char m1c; // +0x1c
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    uint8_t pad1c[0x128];
    unsigned int m144; // +0x144
};

struct Object4
{
    uint8_t pad0[0x170];
    void* m170; // +0x170
};

extern unsigned char DAT_142d7a908[];
float CombatTunnelPathController_CalculateTunnelCost(void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingSearchPolicyStandard_Setup(Object2*, void*);

void* CombatNavmeshSearchT_ctor(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    Object2* sub = (Object2*)&apArg1->m1f8;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0x10000;
    sub->m14 = 0;
    sub->m18 = 0;
    sub->m1c = 0;
    Object3* value3 = apArg1->m170;
    apArg1->m0 = DAT_142d7a908;
    unsigned char result2 = value3->vf8(apArg1);
    if (result2 == 0)
    {
        apArg1->m1c8 = 2;
    }
    (&apArg1->m1d0)[0] = apArg1;
    if ((((uint8_t)(apArg1->m170->m144 >> 1) & 1)) == 0)
    {
        float value6 = apArg1->m170->m10;
        float value7;
        value7 = apArg1->m170->m14;
        float value8 = apArg1->m170->m18;
        (&apArg1->m1d8)[0] = 0;
        apArg1->m1e0 = 0xffff;
        apArg1->m1e8 = value6;
        apArg1->m1ec = value7;
        apArg1->m1f0 = value8;
    }
    CombatPathingSearchPolicyStandard_Setup(sub, apArg1);
    auto t1 = sub->m0->m170;
    float result4 = CombatTunnelPathController_CalculateTunnelCost(t1);
    sub->m1c = 0;
    (*(float*)&sub->m18) = result4;
    return apArg1;
}
}   // namespace f4m_1411f1f20

// @f4 0x1411f2010
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_1411f2020 {
// src: PC_PDB_2019 0x1411f2020 (Game/AI/Combat/CombatPathingRequest.cpp)

class CombatPathBuilder;
class CombatNavmeshSearch;

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to what the search setup reads)
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool CheckSearch(CombatNavmeshSearch* apSearch);   // 08 (reasoned name)

    char m_unk08[0x8];
    NiPoint3 Goal;                // 10 (reasoned name: the goal position)
    char m_unk1c[0x144 - 0x1c];
    unsigned int uiFlags;         // 144

    bool GetMultipleGoals() const { return ((uiFlags >> 1) & 1) != 0; }   // reasoned name
};

// src: PC_PDB_2019 (CombatNavmeshSearch, reduced)
class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char m_unk008[0x170 - 0x8];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    char m_unk178[0x1c8 - 0x178];
    int eState;                                                                          // 1c8 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyMultiGoal, reduced)
class CombatPathingGoalPolicyMultiGoal
{
public:
    CombatPathingGoalPolicyMultiGoal() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        CombatPathingRequest* pRequest = apSearch->spRequest.pPtr;
        if (!pRequest->GetMultipleGoals())
        {
            NiPoint3 kGoal = pRequest->Goal;
            pGoalNavmesh = 0;
            usGoalTriangle = 0xffff;
            Goal = kGoal;
        }
    }

    CombatNavmeshSearch* pSearch;   // 00
    void* pGoalNavmesh;             // 08 (reasoned names)
    unsigned short usGoalTriangle;  // 10
    char m_unk12[0x6];
    NiPoint3 Goal;                  // 18
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, reduced)
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pFirst(0), pSecond(0), usCount(0), usStep(1), bDone(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pFirst;            // 00 (reasoned names)
    void* pSecond;           // 08
    unsigned short usCount;  // 10
    unsigned short usStep;   // 12
    bool bDone;              // 14
};

// src: PC_PDB_2019
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw();
    virtual ~CombatNavmeshSearchT();
};

template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw()
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CheckSearch(this))
        eState = 2;
    CombatPathingGoalPolicyMultiGoal::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace f4m_1411f2020

// @f4 0x1411f20f0
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>   combattunnelpath.inl:96
namespace f4m_1411f2100 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatNavmeshSearchT_ctor(ConstructedObject* object);

extern const char DAT_142d7a968;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatNavmeshSearchTunnel_ctor(ConstructedObject* object)
{
    CombatNavmeshSearchT_ctor(object);
    object->vtable = &DAT_142d7a968;
    return object;
}
}   // namespace f4m_1411f2100

// @f4 0x1411f2120
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyMultiGoal,CombatPathingSea   combatpathbuilder.h:175
namespace f4m_1411f2130 {
struct DispatchObject1411f2130 { const void* dispatch; };
extern const char DAT_142d7a868[];
void CombatPathBuilderOpen_ctor(DispatchObject1411f2130* self);

DispatchObject1411f2130* CombatPathBuilderT_ctor(DispatchObject1411f2130* self)
{
    CombatPathBuilderOpen_ctor(self);
    self->dispatch = DAT_142d7a868;
    return self;
}
}   // namespace f4m_1411f2130

// @f4 0x1411f2170
// CombatPathingLocationGoal::CombatPathingLocationGoal
namespace f4m_1411f2180 {
extern "C" {
    void BSPathingLocation_ctor(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* CombatPathingLocationGoal_ctor(TargetObject* self, TargetObject* source) {
    BSPathingLocation_ctor(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}
}   // namespace f4m_1411f2180

// @f4 0x1411f21a0
// CombatPathingLocationGoal::CombatPathingLocationGoal   combatpathingrequest.h:217
namespace f4m_1411f21b0 {
struct Object
{
	char pad00[0x30];
	unsigned int u30;
};
void BSPathingLocation_ctor_2(Object* apThis);

Object* CombatPathingLocationGoal_ctor_2(Object* apThis)
{
	BSPathingLocation_ctor_2(apThis);
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1411f21b0

// @f4 0x1411f21c0
// CombatPathingLocationWeightedGoal::CombatPathingLocationWeightedGoal
namespace f4m_1411f21d0 {
struct Obj_1411f21d0 {
    char base[0x30];
    uint32_t a;
    uint32_t pad34;
    uint32_t b;
};

void BSPathingLocation_ctor(Obj_1411f21d0* self, const Obj_1411f21d0* other) throw();

Obj_1411f21d0* CombatPathingLocationWeightedGoal_ctor(Obj_1411f21d0* self, const Obj_1411f21d0* other) {
    BSPathingLocation_ctor(self, other);
    self->a = other->a;
    self->b = other->b;
    return self;
}
}   // namespace f4m_1411f21d0

// @f4 0x1411f21f0
// CombatPathingLocationWeightedGoal::CombatPathingLocationWeightedGoal   combatpathingrequest.h:228
namespace f4m_1411f2200 {
struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	unsigned int u38;
};
void BSPathingLocation_ctor_2(Object* apThis);

Object* CombatPathingLocationWeightedGoal_ctor_2(Object* apThis)
{
	BSPathingLocation_ctor_2(apThis);
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1411f2200

// @f4 0x1411f2210
// CombatPathingRequestAdapter::CombatPathingRequestAdapter   combatpathingrequest.h:196
namespace f4m_1411f2220 {
extern const unsigned char DAT_142d7a3f8[];

void BSPathingRequest_ctor(void* self);

// src: reasoned - intrusive reference-counted pointer used by pathing requests.
struct PathingPtr
{
    void* ptr;
    PathingPtr& Assign(void* value) { ptr = value; return *this; }
};

// src: reasoned - the actor handle stored in the base request.
struct ActorHandle
{
    unsigned __int64 bits;
    ActorHandle& Assign(unsigned __int64 value) { bits = value; return *this; }
};

// src: PDB 1.10.155
class CombatPathingRequestAdapter
{
public:
    CombatPathingRequestAdapter();

    const void* vftable;
    unsigned char base00[0x138];
    ActorHandle hActor;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    unsigned char pad154[4];
    PathingPtr spSearchArea;
    PathingPtr spUpdatingPath;
    PathingPtr spRequest;
};

// src: PC_PDB_2019 0x1411f2220
CombatPathingRequestAdapter::CombatPathingRequestAdapter()
{
    BSPathingRequest_ctor(this);
    hActor.Assign(0);
    fTargetHeight = 0.0f;
    fSearchRadius = 3.402823466e+38f;
    fSearchDistance = 3.402823466e+38f;
    spSearchArea.Assign(nullptr);
    const void* vtable = (const void*)&DAT_142d7a3f8;
    spUpdatingPath.Assign(nullptr);
    vftable = vtable;
    spRequest.Assign(nullptr);
}
}   // namespace f4m_1411f2220

// @f4 0x1411f2310
// CombatPathingRequestStandard::CombatPathingRequestStandard
namespace f4m_1411f2320 {
// Stand-in for the base request class; its default constructor is BSPathingRequest_ctor.
class CombatPathingRequest_FUN_1424c1f50
{
public:
    CombatPathingRequest_FUN_1424c1f50();
    virtual ~CombatPathingRequest_FUN_1424c1f50();

    char pad008[0x140 - 0x8];
};

struct DistanceRange_1411f2320
{
    float minimum;
    float maximum;

    DistanceRange_1411f2320() : minimum(3.402823466e+38F), maximum(3.402823466e+38F) {}
};

// Intermediate request layer holding the standard request's fields.
class CombatPathingRequestFields_1411f2320 : public CombatPathingRequest_FUN_1424c1f50
{
public:
    CombatPathingRequestFields_1411f2320()
        : target(0), flags(0), goal(0), extra(0)
    {
    }
    virtual ~CombatPathingRequestFields_1411f2320();

    void* target;             // 0x140
    uint32_t flags;           // 0x148
    DistanceRange_1411f2320 distance;   // 0x14C
    void* goal;               // 0x158
    void* extra;              // 0x160
};

// src: RTTI (vtable ??_7CombatPathingRequestStandard@@6B@)
class CombatPathingRequestStandard : public CombatPathingRequestFields_1411f2320
{
public:
    CombatPathingRequestStandard();
    virtual ~CombatPathingRequestStandard();
};

CombatPathingRequestStandard::CombatPathingRequestStandard()
{
}
}   // namespace f4m_1411f2320

// @f4 0x1411f2370
// CombatPathingDebugData::PathData::PathData
namespace f4m_1411f2380 {
struct HeadPart_FUN_141b10fd0 {
    uint8_t data[0x10];
    HeadPart_FUN_141b10fd0();
};

struct TailPart_FUN_141b10d00 {
    uint8_t data[8];
    TailPart_FUN_141b10d00();
};

struct Pair_FUN_1411f2380 {
    HeadPart_FUN_141b10fd0 head;
    TailPart_FUN_141b10d00 tail;
};

struct Quad_FUN_1411f2380 {
    Pair_FUN_1411f2380 pair0;
    Pair_FUN_1411f2380 pair1;
    Pair_FUN_1411f2380 pair2;
    Pair_FUN_1411f2380 pair3;
    void* last;  // +0x60
    Quad_FUN_1411f2380();
};

Quad_FUN_1411f2380::Quad_FUN_1411f2380()
{
    last = 0;
}
}   // namespace f4m_1411f2380

// @f4 0x1411f24f0
// BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>::~BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f2500 {
struct CombatPathingDebugData_PathData;  // CombatPathingDebugData::PathData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatPathingDebugData::PathData*, BSTArrayHeapAllocator>
struct CombatPathingDebugData_PathDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatPathingDebugData_PathDataPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f2500

// @f4 0x1411f2530
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocat   bstarray.inl:155
namespace f4m_1411f2540 {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f2540

// @f4 0x1411f2570
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f2580 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f2580

// @f4 0x1411f25b0
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f25c0 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeHandleArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1411f25c0

// @f4 0x1411f25f0
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::~BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f2600 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct HeapArray
{
    ArrayStorage storage;
    uint32_t count;

    void BSTArray_dtor_5();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void HeapArray::BSTArray_dtor_5()
{
    if (storage.data)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(&storage);
}
}   // namespace f4m_1411f2600

// @f4 0x1411f2630
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::~BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1411f2640 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_6(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1411f2640

// @f4 0x1411f2790
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::~CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyMultiGoal,CombatPathingSe
namespace f4m_1411f27a0 {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderT_dtor(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace f4m_1411f27a0

// @f4 0x1411f27c0
// CombatPathingRequestAdapter::~CombatPathingRequestAdapter
namespace f4m_1411f27d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x168.  src: reasoned name
struct Holder {
    char unknown000[0x168];
    RefObject* object;

    void CombatPathingRequestAdapter_dtor();
};

void CombatPathingRequest_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::CombatPathingRequestAdapter_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    CombatPathingRequest_dtor(this);
}
}   // namespace f4m_1411f27d0

// @f4 0x1411f2800
// CombatPathingRequestMultiGoal::~CombatPathingRequestMultiGoal
namespace f4m_1411f2810 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x168];
    unsigned char m168; // +0x168
    uint8_t pad169[0x17];
    void* m180; // +0x180
    uint8_t pad188[0x8];
    int m190; // +0x190
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void CombatPathingRequest_dtor(Object*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSPathingLocation_dtor(void*);

void CombatPathingRequestMultiGoal_dtor(Object* apArg1)
{
    if (apArg1->m180 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m180);
        apArg1->m190 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m190);
    BSTArrayHeapAllocator_dtor(&apArg1->m180);
    Object2* sub = (Object2*)&apArg1->m168;
    void* value12 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value10 = sub->m0;
        if (sub->m10 != 0)
        {
            int value5 = sub->m10;
            void* value6 = sub->m0;
            void* cur = value6;
            unsigned __int64 cur2 = (unsigned int)value5;
            do
            {
                BSPathingLocation_dtor(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value12 = value10;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    CombatPathingRequest_dtor(apArg1);
}
}   // namespace f4m_1411f2810

// @f4 0x1411f28d0
// CombatPathingDebugData::PathData::~PathData
namespace f4m_1411f28e0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct BSPathingSolution {
    volatile long refCount;
};
void BSPathingSolution_dtor(BSPathingSolution*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct PathArray_1411f28e0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~PathArray_1411f28e0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct PathSolutionPtr_1411f28e0 {
    BSPathingSolution* ptr;
    ~PathSolutionPtr_1411f28e0() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }
};

struct CombatPathingDebugData {
    struct PathData {
        ~PathData() throw();
        PathArray_1411f28e0 TriangleArray;       // 0x00
        PathArray_1411f28e0 TrianglePathArray;   // 0x18
        PathArray_1411f28e0 GoalArray;           // 0x30
        PathArray_1411f28e0 InvalidEdgeArray;    // 0x48
        PathSolutionPtr_1411f28e0 spPath;        // 0x60
    };
};

// src: PC_PDB_2019 0x1411f28e0
CombatPathingDebugData::PathData::~PathData() throw()
{
}
}   // namespace f4m_1411f28e0

// @f4 0x1411f29d0
// CombatPathingLocationGoal::operator=
namespace f4m_1411f29e0 {
// CombatPathingLocationGoal_op_assign: assignment: copies the base part, then the value at +0x30.

struct CopiedRecord
{
    CopiedRecord* CombatPathingLocationGoal_op_assign(const CopiedRecord& a_other);
    void BSPathingLocation_op_assign(const CopiedRecord& a_other);

    unsigned char base[0x30];
    unsigned int value;
};

CopiedRecord* CopiedRecord::CombatPathingLocationGoal_op_assign(const CopiedRecord& a_other)
{
    BSPathingLocation_op_assign(a_other);
    value = a_other.value;
    return this;
}
}   // namespace f4m_1411f29e0

// @f4 0x1411f2a00
// CombatPathingLocationWeightedGoal::operator=
namespace f4m_1411f2a10 {
// Copy assignment: assigns the base part out of line, then copies the two fields this class adds.

struct BaseRecord {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;   // counted reference
    uint16_t unk28;
    uint8_t unk2A;

    BaseRecord& BSPathingLocation_op_assign(const BaseRecord& other);
};

struct Record : BaseRecord {
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;

    Record& CombatPathingLocationWeightedGoal_op_assign(const Record& other);
};

Record& Record::CombatPathingLocationWeightedGoal_op_assign(const Record& other)
{
    BSPathingLocation_op_assign(other);
    unk30 = other.unk30;
    unk38 = other.unk38;
    return *this;
}
}   // namespace f4m_1411f2a10

// @f4 0x1411f2b40
// BSContainer::ArrayElementDeleter<CombatPathingDebugData::PathData>::operator()   bstarrayalg.h:114
namespace f4m_1411f2b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathingDebugData_PathData_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        CombatPathingDebugData_PathData_dtor(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1411f2b50

// @f4 0x1411f2bd0
// AutoRegisterCombatObject<CombatPathingDebugData>::`scalar deleting destructor'
namespace f4m_1411f2be0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCombatObject_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2be0

// @f4 0x1411f2c20
// AutoRegisterCombatObject<CombatPathingSearchArea>::`scalar deleting destructor'
namespace f4m_1411f2c30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

class CombatObjectBase;
class CombatPathingSearchArea;

// Creates objects of a base type.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// Creator registered for one combat object class.  src: RTTI
template <class T>
class AutoRegisterCombatObject : public IBSTCreator<CombatObjectBase>
{
public:
    ~AutoRegisterCombatObject() {}
    CombatObjectBase* Create();
};

typedef AutoRegisterCombatObject<CombatPathingSearchArea> SearchAreaCreator;

// Deleting destructor of the combat pathing search area creator.
SearchAreaCreator* AutoRegisterCombatObject_scalar_deleting_destructor_2(SearchAreaCreator* creator, uint32_t flags)
{
    creator->SearchAreaCreator::~SearchAreaCreator();
    if (flags & 1)
        GameHeapFree(creator);
    return creator;
}
}   // namespace f4m_1411f2c30

// @f4 0x1411f2c70
// AutoRegisterCreator<CombatPathingDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411f2c80 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathingDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411f2c80

// @f4 0x1411f2cc0
// AutoRegisterCreator<CombatPathingRequestAdapter,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1411f2cd0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestAdapter_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f2cd0

// @f4 0x1411f2d10
// AutoRegisterCreator<CombatPathingRequestMultiGoal,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1411f2d20 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestMultiGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestMultiGoal_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411f2d20

// @f4 0x1411f2d60
// AutoRegisterCreator<CombatPathingRequestStandard,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1411f2d70 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f2d70

// @f4 0x1411f2db0
// AutoRegisterCreator<CombatPathingSearchArea,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411f2dc0 {
// AutoRegisterCreator<CombatPathingSearchArea,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'  // src: PDB 1.10.155
// Restores the creator's vftable and, when the delete flag is set, frees it through the memory manager.

struct AutoRegisterCreator
{
    const void* vftable;  // +0x00
};

extern const unsigned char DAT_142d096b8[];  // IBSTCreator<CombatObjectBase>::`vftable'
extern unsigned char DAT_1438cc980[];        // memory manager initialization buffer
extern unsigned int DAT_1438cce00;           // memory manager initialization fence

extern void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState

AutoRegisterCreator* AutoRegisterCreator_scalar_deleting_destructor(AutoRegisterCreator* self, int flags)
{
    self->vftable = DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1411f2dc0

// @f4 0x1411f2e00
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411f2e10 {
extern const unsigned char DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void MemoryManager_Deallocate(unsigned char* a1, void* a2, bool a3);
extern void MemoryManager_UpdateInitState(unsigned char* a1, unsigned* a2);

// Scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<
// CombatPathingDebugData, CombatObjectBase>, BSTCreateFactoryManager<
// unsigned int, CombatObjectBase, 512> >  // src: PDB 1.10.155
struct CombatFactoryRegistrar {
    const unsigned char* vftable;
};

CombatFactoryRegistrar* AutoRegisterFactory_scalar_deleting_destructor(CombatFactoryRegistrar* self, char flags)
{
    self->vftable = DAT_142d096b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1411f2e10

// @f4 0x1411f2e50
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1411f2e60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2e60

// @f4 0x1411f2ea0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1411f2eb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2eb0

// @f4 0x1411f2ef0
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_1411f2f00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_destructor_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2f00

// @f4 0x1411f2f40
// AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1411f2f50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_destructor_5(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2f50

// @f4 0x1411f2f90
// AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal,CombatPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_1411f2fa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2fa0

// @f4 0x1411f2fe0
// AutoRegisterPathBuilderFactory<CombatPathingRequestStandard,CombatPathingRequestBuilder>::`scalar deleting destructor'
namespace f4m_1411f2ff0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_destructor_2(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2ff0

// @f4 0x1411f3030
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1411f3040 {
// AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor: scalar deleting destructor for
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64>
// // src: PDB 1.10.155

extern const unsigned char DAT_142c69d18[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void MemoryManager_Deallocate(void* a1, void* a2, bool a3);
extern "C" void MemoryManager_UpdateInitState(void* a1, unsigned* a2);

struct PathingFactoryHolder
{
    const unsigned char* vftable; // 0x0
};

PathingFactoryHolder* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(PathingFactoryHolder* thisPtr, char flags)
{
    thisPtr->vftable = DAT_142c69d18;
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1411f3040

// @f4 0x1411f3080
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1411f3090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f3090

// @f4 0x1411f30d0
// AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_1411f30e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor_3(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f30e0

// @f4 0x1411f3120
// BSTDerivedCreator<CombatPathingDebugData,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1411f3130 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathingDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f3130

// @f4 0x1411f3170
// BSTDerivedCreator<CombatPathingRequestAdapter,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1411f3180 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestAdapter_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f3180

// @f4 0x1411f31c0
// BSTDerivedCreator<CombatPathingRequestMultiGoal,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1411f31d0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestMultiGoal_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f31d0

// @f4 0x1411f3210
// BSTDerivedCreator<CombatPathingRequestStandard,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_1411f3220 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f3220

// @f4 0x1411f3260
// BSTDerivedCreator<CombatPathingSearchArea,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1411f3270 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class SearchAreaCreator : public IBSTCreator<CombatObjectBase>
{
public:
    SearchAreaCreator* BSTDerivedCreator_scalar_deleting_destructor(uint32_t deleteFlags);
};

SearchAreaCreator* SearchAreaCreator::BSTDerivedCreator_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411f3270

// @f4 0x1411f32b0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::`scalar deleting destructor'
namespace f4m_1411f32c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f32c0

// @f4 0x1411f3310
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411f3320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f3320

// @f4 0x1411f3370
// CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411f3380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchTunnel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f3380

// @f4 0x1411f33d0
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'
namespace f4m_1411f33e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411f33e0

// @f4 0x1411f3440
// CombatPathingDebugData::`scalar deleting destructor'
namespace f4m_1411f3450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathingDebugData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingDebugData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathingDebugData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f3450

// @f4 0x1411f34a0
// CombatPathingLocationWeightedGoal::`scalar deleting destructor'
namespace f4m_1411f34b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* CombatPathingLocationWeightedGoal_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f34b0

// @f4 0x1411f3500
// CombatPathingRequest::`scalar deleting destructor'
namespace f4m_1411f3510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequest_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathingRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f3510

// @f4 0x1411f3560
// CombatPathingRequestAdapter::`scalar deleting destructor'
namespace f4m_1411f3570 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x168];
    Object2* m168; // +0x168
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* CombatPathingRequest_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestAdapter_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m168 != 0)
    {
        Object2* value = apArg1->m168;
        if (_InterlockedDecrement((long*)&apArg1->m168->m8) == 0)
        {
            value->vf0(1);
        }
    }
    CombatPathingRequest_dtor(apArg1);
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
}   // namespace f4m_1411f3570

// @f4 0x1411f35e0
// CombatPathingRequestMultiGoal::`scalar deleting destructor'
namespace f4m_1411f35f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PathRequest
{
    void CombatPathingRequestMultiGoal_dtor();
    PathRequest* CombatPathingRequestMultiGoal_scalar_deleting_destructor(uint32_t flags);
};

PathRequest* PathRequest::CombatPathingRequestMultiGoal_scalar_deleting_destructor(uint32_t flags)
{
    CombatPathingRequestMultiGoal_dtor();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411f35f0

// @f4 0x1411f3640
// CombatPathingRequestStandard::`scalar deleting destructor'
namespace f4m_1411f3650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestStandard_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathingRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f3650

// @f4 0x1411f36a0
// CombatPathingDebugData::PathData::`scalar deleting destructor'
namespace f4m_1411f36b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPathingDebugData_PathData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingDebugData_PathData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPathingDebugData_PathData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1411f36b0

// @f4 0x1411f3720
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1411f3730 {
struct AllocatorVtable;
extern const AllocatorVtable DAT_142c4a948;
extern const AllocatorVtable DAT_142c496c8;

struct AllocatorFunctor
{
    const AllocatorVtable* dispatch;
    void* allocator;
};

struct EntryCore
{
    uint32_t id;
    uint32_t flags;
    uint32_t type;
    void* owner;
    void* context;
    void* resource;
    uint16_t category;
    uint8_t priority;
    bool enabled;
};

EntryCore* BSPathingLocation_ctor(EntryCore* destination, const EntryCore* source);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, AllocatorFunctor* allocator, uint32_t capacity, uint32_t stride);

struct Entry : EntryCore
{
    uint32_t index;
    uint32_t slot;
    uint32_t frame;
    uint32_t sequence;

    Entry(const Entry& other) throw()
    {
        BSPathingLocation_ctor(this, &other);
        index = other.index;
        frame = other.frame;
    }
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_Add_3(const Entry& entry);
};

uint32_t EntryArray::BSTArray_Add_3(const Entry& entry)
{
    AllocatorFunctor allocator = { &DAT_142c4a948, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, capacity, sizeof(Entry));
    allocator.dispatch = &DAT_142c496c8;

    if (index != UINT32_MAX)
        new (entries + index) Entry(entry);
    return index;
}
}   // namespace f4m_1411f3730

// @f4 0x1411f4220
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1411f4230 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411f4230

// @f4 0x1411f4280
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::AddStartNodes   combatpathbuilder.inl:229
namespace f4m_1411f4290 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_2(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411f4290

// @f4 0x1411f4570
// BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f4580 {
struct CombatPathingDebugData_PathData;  // CombatPathingDebugData::PathData

// BSTArray<CombatPathingDebugData::PathData*, BSTArrayHeapAllocator>
struct CombatPathingDebugData_PathDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatPathingDebugData_PathDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4580

// @f4 0x1411f45a0
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f45b0 {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f45b0

// @f4 0x1411f45d0
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f45e0 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f45e0

// @f4 0x1411f4600
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f4610 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeHandleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4610

// @f4 0x1411f4630
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f4640 {
struct BSNavmeshTriLocation;  // BSNavmeshTriLocation

// BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4640

// @f4 0x1411f4660
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f4670 {
struct ArrayEntry {
    uint64_t storage[7];
    void BSPathingLocation_dtor();
};

struct EntryArray {
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear(bool releaseStorage);
};

void EntryArray::BSTArray_Clear(bool releaseStorage)
{
    ArrayEntry* entry = entries;
    if (entry) {
        uint32_t entryCount = count;
        if (entryCount) {
            size_t remaining = entryCount;
            do {
                entry->BSPathingLocation_dtor();
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate();
        count = 0;
    }
}
}   // namespace f4m_1411f4670

// @f4 0x1411f46d0
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1411f46e0 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1411f46e0

// @f4 0x1411f48d0
// BSTDerivedCreator<CombatPathingRequestAdapter,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1411f48e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI
class BSPathingRequest
{
public:
    virtual void Dummy0();
    char pad08[0x140 - 8];
};

class BSPathingRequest_FUN_1424c1f50
{
public:
    BSPathingRequest_FUN_1424c1f50() throw();
    virtual void Dummy0();
    char pad08[0x140 - 8];
};

struct Ptr_1411f48e0 { Ptr_1411f48e0() throw() : p(0) {} void* p; };

struct Limits_1411f48e0 { Limits_1411f48e0() throw() : lo(3.402823466e+38f), hi(3.402823466e+38f) {} float lo; float hi; };

class __declspec(novtable) Mid_1411f48e0 : public BSPathingRequest_FUN_1424c1f50
{
public:
    Mid_1411f48e0() throw()
        : field140(0), field148(0), field158(0), field160(0) {}
    void* field140;
    uint32_t field148;
    Limits_1411f48e0 limits;
    void* field158;
    void* field160;
};

// src: RTTI (vtable ??_7CombatPathingRequestAdapter@@6B@)
class CombatPathingRequestAdapter : public Mid_1411f48e0
{
public:
    CombatPathingRequestAdapter() throw() {}
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    virtual void Dummy0();

    Ptr_1411f48e0 field168;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* BSTDerivedCreator_Create();
};

template <>
BSPathingRequest* BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::BSTDerivedCreator_Create()
{
    return (BSPathingRequest*)new CombatPathingRequestAdapter();
}
}   // namespace f4m_1411f48e0

// @f4 0x1411f4970
// BSTDerivedCreator<CombatPathingRequestMultiGoal,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1411f4980 {
class MemoryManager;
class CombatPathingRequestMultiGoal;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern CombatPathingRequestMultiGoal* CombatPathingRequestMultiGoal_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual CombatPathingRequestMultiGoal* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
CombatPathingRequestMultiGoal* BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x1a0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return CombatPathingRequestMultiGoal_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1411f4980

// @f4 0x1411f49c0
// BSTDerivedCreator<CombatPathingRequestStandard,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_1411f49d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class IMovementParameters;
class BSPathingAvoidNodeArray;
class BSPathingStart;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingRequest;
extern void BSPathingRequest_ctor(BSPathingRequest*) throw();
struct __declspec(novtable) BSPathingRequest {
    BSPathingRequest() { BSPathingRequest_ctor(this); }
    virtual ~BSPathingRequest();
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};


class CombatPathingSearchArea;
class BSPathingSolution;

class Actor;
template<unsigned Bits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class H> class BSPointerHandle { H handle; };
template<class T> class CombatFlagsT {
    T value;
public:
    CombatFlagsT() : value(0) {}
};
template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
};

class __declspec(novtable) CombatPathingRequest : public BSPathingRequest {
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight, fSearchRadius, fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;
    CombatPathingRequest()
        : fTargetHeight(0.0f), fSearchRadius(FLT_MAX), fSearchDistance(FLT_MAX) {}
};
class CombatPathingRequestStandard : public CombatPathingRequest {
public:
    virtual ~CombatPathingRequestStandard();
};
template<class T> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};
template<class D, class B> class BSTDerivedCreator : public IBSTCreator<B> {
public:
    virtual B* Create() const;
};

template<>
// src: PC_PDB_2019 0x1411f49d0
BSPathingRequest* BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(CombatPathingRequestStandard), 0, false);
    return new (storage) CombatPathingRequestStandard;
}
}   // namespace f4m_1411f49d0

// @f4 0x1411f4af0
// CombatPathingRequestStandard::CreateBuilder   combatpathingrequest.h:184
namespace f4m_1411f4b00 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CombatPathingRequestStandard_CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_3(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CombatPathingRequestStandard_CreateBuilder(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_3(this, arg1);
    return CombatPathBuilderUtilities_CreateBuilder_3(this, arg1);
}
}   // namespace f4m_1411f4b00

// @f4 0x1411f4b00
// CombatPathBuilderT<CombatPathBuilderOpen,CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::CreateNavmeshSearch   combatpathbuilder.inl:162
namespace f4m_1411f4b10 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>
extern char DAT_142d7a968;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411f4b10
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411f4b10
{
    void* vtbl;
    Owner_FUN_1411f4b10* owner;
};

struct Search_FUN_1411f4b10
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor(void* memory, PathBuilder_FUN_1411f4b10* builder, Owner_FUN_1411f4b10** owner);
Search_FUN_1411f4b10* CombatNavmeshSearchT_ctor_2(void* memory, PathBuilder_FUN_1411f4b10* builder, Owner_FUN_1411f4b10** owner);

Search_FUN_1411f4b10* CombatPathBuilderT_CreateNavmeshSearch(PathBuilder_FUN_1411f4b10* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x210, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_2(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411f4b10* search = (Search_FUN_1411f4b10*)MemoryManager_Allocate(&DAT_1438cc980, 0x218, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor(search, self, &self->owner);
                search->vtbl = &DAT_142d7a968;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411f4b10

// @f4 0x1411f5380
// BSTDerivedCreator<CombatPathingDebugData,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411f5390 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411f5390
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411f53a0
// BSTDerivedCreator<CombatPathingRequestAdapter,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411f53b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_2(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411f53b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f53c0
// BSTDerivedCreator<CombatPathingRequestMultiGoal,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411f53d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_3(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411f53d0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f53e0
// BSTDerivedCreator<CombatPathingRequestStandard,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1411f53f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_4(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1411f53f0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411f5400
// BSTDerivedCreator<CombatPathingSearchArea,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411f5410 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_5(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411f5410
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411f5420
// BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5430 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1411f5430

// @f4 0x1411f5430
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5440 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_1411f5440

// @f4 0x1411f5440
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5450 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_1411f5450

// @f4 0x1411f5450
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5460 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_1411f5460

// @f4 0x1411f5460
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5470 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_1411f5470

// @f4 0x1411f5470
// BSTArray<BSPathingStart,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f5480 {
// BSPathingStart (56 bytes)
struct BSPathingStart {
    // BSPathingStart::~BSPathingStart  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[56];
};

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingStartArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingStart* item = &static_cast<BSPathingStart*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace f4m_1411f5480

// @f4 0x1411f54b0
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1411f54c0 {
struct Element;
void BSPathingLocation_dtor(Element* element) throw();

// A 0x40-byte element with its own destructor.
struct Element {
    ~Element() { BSPathingLocation_dtor(this); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct ElementArray {
    void BSTArray_DestructItems_6(uint32_t start, uint32_t count);

    Element* data;
};

// Destroys `count` elements starting at index `start`.
void ElementArray::BSTArray_DestructItems_6(uint32_t start, uint32_t count)
{
    Element* elements = &data[start];
    for (uint32_t i = 0; i < count; ++i) {
        elements[i].~Element();
    }
}
}   // namespace f4m_1411f54c0

// @f4 0x1411f54f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411f5500 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1411f5500

// @f4 0x1411f5520
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411f5530 {
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool F10(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_2(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->F10(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace f4m_1411f5530

// @f4 0x1411f5550
// CombatPathingRequestStandard::GetBuilderType   combatpathingrequest.h:183
namespace f4m_1411f5560 {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x1411f5560

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char DAT_142d090b8[];  // "CombatPathBuilderStandard"
extern unsigned int DAT_145a59514;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int DAT_145a59518;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            BSCRC32_GenerateCRC(&uiFirstClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            BSCRC32_GenerateCRC(&uiLastClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((DAT_145a59518 & 1) == 0)
        {
            DAT_145a59518 |= 1;
            BSCRC32_GenerateCRC(&uiNoneClassType, DAT_142d090b8, 0, 0);
            DAT_145a59514 = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return DAT_145a59514;
}
}   // namespace f4m_1411f5560

// @f4 0x1411f5630
// CombatPathingDebugData::GetClassType   combatpathingrequest.h:326
namespace f4m_1411f5640 {
extern uint32_t DAT_145ada664, DAT_145ada660;
extern const char DAT_142d7a598[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingDebugData; caches the registered type ID.
uint32_t CombatPathingDebugData_GetClassType() {
    if (!(DAT_145ada664 & 1)) {
        DAT_145ada664 |= 1;
        return DAT_145ada660 = CombatObjectBase_GenerateClassType(DAT_142d7a598);
    }
    return DAT_145ada660;
}
}   // namespace f4m_1411f5640

// @f4 0x1411f5670
// CombatPathingRequestAdapter::GetClassType   combatpathingrequest.h:203
namespace f4m_1411f5680 {
extern unsigned int DAT_145ada654;
extern unsigned int DAT_145ada650;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingRequestAdapter", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingRequestAdapter()
{
    if (!(DAT_145ada654 & 1))
    {
        DAT_145ada654 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatPathingRequestAdapter", 0, 0);
        DAT_145ada650 = crc;
    }
    return DAT_145ada650;
}
}   // namespace f4m_1411f5680

// @f4 0x1411f56c0
// CombatPathingRequestMultiGoal::GetClassType   combatpathingrequest.h:255
namespace f4m_1411f56d0 {
extern unsigned int DAT_145ada65c;
extern unsigned int DAT_145ada658;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingRequestMultiGoal", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingRequestMultiGoal()
{
    if (!(DAT_145ada65c & 1))
    {
        DAT_145ada65c |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatPathingRequestMultiGoal", 0, 0);
        DAT_145ada658 = crc;
    }
    return DAT_145ada658;
}
}   // namespace f4m_1411f56d0

// @f4 0x1411f5710
// CombatPathingRequestStandard::GetClassType   combatpathingrequest.h:186
namespace f4m_1411f5720 {
extern uint32_t DAT_145ada64c;
extern uint32_t DAT_145ada648;

void BSCRC32_GenerateCRC(uint32_t* hash, const char* text, uint32_t length, uint32_t seed);

// Type identifier of the standard combat pathing request: the hash of its name, computed on first use.
uint32_t CombatPathingRequestStandard_GetClassType()
{
    if (!(DAT_145ada64c & 1))
    {
        DAT_145ada64c |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC(&hash, "CombatPathingRequestStandard", 0, 0);
        DAT_145ada648 = hash;
    }
    return DAT_145ada648;
}
}   // namespace f4m_1411f5720

// @f4 0x1411f5760
// CombatPathingSearchArea::GetClassType   combatpathingrequest.h:80
namespace f4m_1411f5770 {
extern uint32_t DAT_145ada644, DAT_145ada640;
extern const char DAT_142d7a270[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingSearchArea; caches the registered type ID.
uint32_t CombatPathingSearchArea_GetClassType() {
    if (!(DAT_145ada644 & 1)) {
        DAT_145ada644 |= 1;
        return DAT_145ada640 = CombatObjectBase_GenerateClassType(DAT_142d7a270);
    }
    return DAT_145ada640;
}
}   // namespace f4m_1411f5770

// @f4 0x1411f57a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1411f57b0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0eb90[];
extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
}

void* CombatNavmeshSearchT_GetGoalPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0eb90, 0, 0);
        val = tmp;
        DAT_145a5ce50 = val;
    } else {
        val = DAT_145a5ce50;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411f57b0

// @f4 0x1411f5820
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::GetGoalPolicy   combatpathbuilder.inl:554
namespace f4m_1411f5830 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0eb90[];
extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
}

void* CombatNavmeshSearchT_GetGoalPolicy_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0eb90, 0, 0);
        val = tmp;
        DAT_145a5ce50 = val;
    } else {
        val = DAT_145a5ce50;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411f5830

// @f4 0x1411f6470
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1411f6480 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace f4m_1411f6480

// @f4 0x1411f64f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::GetSearchPolicy   combatpathbuilder.inl:563
namespace f4m_1411f6500 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* CombatNavmeshSearchT_GetSearchPolicy_2(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace f4m_1411f6500

// @f4 0x1411f65c0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1411f65d0 {
namespace ig_1411f65d0 {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace ig_1411f65d0

extern "C" void CombatNavmeshSearch_AddWaypoint(ig_1411f65d0::Search* self, ig_1411f65d0::Node* node);
extern "C" void AStarSearch_BuildPathStart(ig_1411f65d0::Search* self);

extern "C" bool CombatNavmeshSearchT_IsGoalNode(ig_1411f65d0::Search* self, ig_1411f65d0::Node* node) {
    uint32_t res = static_cast<uint8_t>((node->navmesh == self->goalNavmesh && node->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart(self);
    } else if (res == 2) {
        self->bestGoal = node;
    }
    return res == 1;
}
}   // namespace f4m_1411f65d0

// @f4 0x1411f6630
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_1411f6640 {
struct HandleEvent
{
    uint64_t unk00;
    void* owner;
    uint16_t index;
};

struct EventTracker
{
    uint8_t unk000[0x1c0];
    const HandleEvent* pending;
    uint8_t unk1c8[0x10];
    void* owner;
    uint16_t index;

    bool IsTracked(const HandleEvent* event) const { return event->owner == owner && event->index == index; }

    void CombatNavmeshSearch_AddWaypoint(const HandleEvent* event);
    void AStarSearch_BuildPathStart();
    bool CombatNavmeshSearchT_IsGoalNode_2(const HandleEvent* event);
};

// Classifies the event against the tracked owner/index pair and reacts to the result.
bool EventTracker::CombatNavmeshSearchT_IsGoalNode_2(const HandleEvent* event)
{
    int kind = IsTracked(event);
    if (kind == 5) {
        CombatNavmeshSearch_AddWaypoint(event);
        AStarSearch_BuildPathStart();
    } else if (kind == 2) {
        pending = event;
    }
    return kind == 1;
}
}   // namespace f4m_1411f6640

// @f4 0x1411f6750
// BSPathingStream::Trait<BSNavmeshTriLocation>::Read   bspathingstreamhelper.h:150
namespace f4m_1411f6760 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual __int64 Unk_02(int);
};
typedef void (*Callback)(__int64, __int64);
typedef unsigned char (*Callback2)(__int64, __int64);

extern __int64 DAT_145a05f90;

unsigned char BSPathingStream_Trait_Read(__int64 obj, __int64 obj2)
{
    int value2;
    __int64 ptr;
    *(__int64*)obj;
    __int64 value = (__int64)&value2;
    value2 = 0;
    ((VObject*)obj)->Unk_0C(value);
    unsigned int value3 = value2;
    if (value3 != 0) {
        ptr = DAT_145a05f90;
        *(__int64*)ptr;
        *(__int64*)obj2 = ((VObject2*)ptr)->Unk_02((int)value3);
    } else {
        *(int*)obj2 = 0;
        *(int*)((char*)obj2 + 4) = 0;
    }
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x30))(obj, obj2 + 8);
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 8))(obj, obj2 + 16);
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 8))(obj, obj2 + 20);
    ((Callback2)*(__int64*)((char*)*(__int64*)obj + 8))(obj, obj2 + 24);
    return 1;
}
}   // namespace f4m_1411f6760

// @f4 0x1411f6820
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411f6830 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_4(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_4(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_4(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyMultiGoal {
public:
    uint8_t unk00[0x18];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411f6830
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411f6830

// @f4 0x1411f6ad0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411f6ae0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_4(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_4(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_4(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyMultiGoal {
public:
    uint8_t unk00[0x18];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411f6ae0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411f6ae0

// @f4 0x1411f6fd0
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1411f6fe0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_1411f6fe0

// @f4 0x1411f7050
// BSTArray<CombatPathingDebugData::PathData *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f7060 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1411f7060 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_1411f7060* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1411f7060

// @f4 0x1411f70e0
// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<unsigned char,unsigned char> >,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f70f0 {
struct Array
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;
};

bool BSTArrayHeapAllocator_Allocate(Array* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(Array* array, uint32_t capacity, uint32_t size,
                  uint32_t start, uint32_t offset, uint32_t entrySize);

bool BSTArray_SetSize_2(Array* array, uint32_t requestedSize)
{
    const uint32_t entrySize = 0x48;
    bool success = true;
    if (!requestedSize)
    {
        if (array->entries)
            array->size = requestedSize;
    }
    else
    {
        const uint32_t size = array->size;
        if (requestedSize == size)
        {
            success = requestedSize == size;
        }
        else if (requestedSize > array->capacity)
        {
            if (!array->capacity)
                success = BSTArrayHeapAllocator_Allocate(array, requestedSize, entrySize);
            else
                success = BSTArrayHeapAllocator_Reallocate(array, requestedSize, size, 0, 0, entrySize);
        }
    }
    if (success)
        array->size = requestedSize;
    return success;
}
}   // namespace f4m_1411f70f0

// @f4 0x1411f7170
// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f7180 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 64  /* sizeof(BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 64  /* sizeof(BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411f7180

// @f4 0x1411f7200
// BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f7210 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSFastNavmeshTriLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(BSFastNavmeshTriLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(BSFastNavmeshTriLocation) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411f7210

// @f4 0x1411f7290
// BSTArray<BSNavmeshEdgeHandle,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f72a0 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshEdgeHandleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 24  /* sizeof(BSNavmeshEdgeHandle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(BSNavmeshEdgeHandle) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411f72a0

// @f4 0x1411f7320
// BSTArray<BSNavmeshTriLocation,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f7330 {
struct RecordArray;
bool BSTArrayHeapAllocator_Allocate(RecordArray* array, uint32_t capacity, uint32_t elementSize);
bool BSTArrayHeapAllocator_Reallocate(RecordArray* array, uint32_t capacity, uint32_t usedCount, uint32_t first,
                   uint32_t last, uint32_t elementSize);

struct RecordArray
{
    void* data;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    bool BSTArray_SetSize_3(uint32_t newSize);
};

// Sets the element count, growing the allocation when it is too small.
bool RecordArray::BSTArray_SetSize_3(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            size = newSize;
        }
    }
    else if (newSize == size)
    {
        ok = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, 0x20);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 0x20);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_1411f7330

// @f4 0x1411f73b0
// BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1411f73c0 {
struct Element64 {
    char bytes[0x40];
};

struct ElementArray64;

void BSPathingLocation_dtor(Element64* element);
void BSTArray_ConstructDefaultItems(ElementArray64* self, uint32_t index, uint32_t count);
void BSTArray_DestructItems_6(ElementArray64* self, uint32_t index, uint32_t count);
bool BSTArrayHeapAllocator_Allocate(ElementArray64* self, uint32_t newCapacity, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(ElementArray64* self, uint32_t newCapacity, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);

struct ElementArray64 {
    Element64* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    bool Resize(uint32_t newSize);
};

bool ElementArray64::Resize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        Element64* it = data;
        if (it) {
            uint32_t count = size;
            if (count != 0) {
                uint64_t remaining = count;
                do {
                    BSPathingLocation_dtor(it);
                    ++it;
                    --remaining;
                } while (remaining != 0);
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else {
        if (newSize > capacity) {
            if (capacity == 0) {
                ok = BSTArrayHeapAllocator_Allocate(this, newSize, 0x40);
            } else {
                ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 0x40);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems(this, size, newSize - size);
            }
        } else if (newSize < size) {
            BSTArray_DestructItems_6(this, newSize, size - newSize);
        } else {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1411f73c0

// @f4 0x1411f74a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1411f74b0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411f74b0

// @f4 0x1411f74f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1411f7500 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_2(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_1411f7500

// @f4 0x1411f7540
// BSPathingStream::Trait<BSNavmeshTriLocation>::Write   bspathingstreamhelper.h:144
namespace f4m_1411f7550 {
struct FUN_1411f1430_Self {
    void** vtable;
};

struct FUN_1411f1430_Arg {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    float unk10;
    float unk14;
    float unk18;
};

extern "C" bool BSPathingStream_Trait_Write(FUN_1411f1430_Self* self, FUN_1411f1430_Arg* arg)
{
    uint32_t* p = arg->unk00;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    typedef void (*VFunc58)(void*, uint32_t);
    typedef void (*VFunc30)(void*, uint16_t);
    typedef void (*VFunc08)(void*, float);
    void** vtable = self->vtable;
    reinterpret_cast<VFunc58>(vtable[0x58 / 8])(self, value);
    vtable = self->vtable;
    reinterpret_cast<VFunc30>(vtable[0x30 / 8])(self, arg->unk08);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk10);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk14);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk18);
    return true;
}
}   // namespace f4m_1411f7550

// @f4 0x142ac0710
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac0720 {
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
}   // namespace f4m_142ac0720

// @f4 0x142ac0740
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac0750 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac0750

// @f4 0x142ac0750
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac0760 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac0760

// @f4 0x142ac0760
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac0770 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac0770

// @f4 0x142ac0770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac0780 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac0780

// @f4 0x142ac0780
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac0790 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac0790

// @f4 0x142ac07a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac07b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac07b0

// @f4 0x142ac07c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac07d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac07d0

// @f4 0x142ac07d0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestAdapter''   combatpathingrequest.cpp:79
namespace f4m_142ac07e0 {
extern int DAT_145ada654;
extern int DAT_145ada650;
extern unsigned char DAT_145ada5e8[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestAdapter();

void init_autoRegisterCombatPathingRequestAdapter()
{
    if ((DAT_145ada654 & 1) == 0)
    {
        DAT_145ada654 = DAT_145ada654 | 1;
        int local = 0;
        BSCRC32_GenerateCRC(&local, "CombatPathingRequestAdapter", 0, 0);
        DAT_145ada650 = local;
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145ada5e8, DAT_145ada650);
    atexit_f(destroy_autoRegisterCombatPathingRequestAdapter);
}
}   // namespace f4m_142ac07e0

// @f4 0x142ac0840
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestMultiGoal''   combatpathingrequest.cpp:80
namespace f4m_142ac0850 {
extern int DAT_145ada658;
extern int DAT_145ada65c;
extern unsigned char DAT_145ada5f0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_2(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestMultiGoal();

void init_autoRegisterCombatPathingRequestMultiGoal()
{
    int value;
    {
        int tmp;
        if ((DAT_145ada65c & 1) == 0)
        {
            tmp = 0;
            DAT_145ada65c = DAT_145ada65c | 1;
            BSCRC32_GenerateCRC(&tmp, "CombatPathingRequestMultiGoal", 0, 0);
            DAT_145ada658 = tmp;
            value = tmp;
        }
        else
        {
            value = DAT_145ada658;
        }
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_2(DAT_145ada5f0, value);
    atexit_f(destroy_autoRegisterCombatPathingRequestMultiGoal);
}
}   // namespace f4m_142ac0850

// @f4 0x142ac08b0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestMultiGoalBuilder''   combatpathingrequest.cpp:84
namespace f4m_142ac08c0 {
extern int DAT_145ada658;
extern int DAT_145ada65c;
extern unsigned char DAT_145ada600[];
void AutoRegisterPathBuilderFactory_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestMultiGoalBuilder();

void init_autoRegisterCombatPathingRequestMultiGoalBuilder()
{
    int value;
    {
        int tmp;
        if ((DAT_145ada65c & 1) == 0)
        {
            tmp = 0;
            DAT_145ada65c = DAT_145ada65c | 1;
            BSCRC32_GenerateCRC(&tmp, "CombatPathingRequestMultiGoal", 0, 0);
            DAT_145ada658 = tmp;
            value = tmp;
        }
        else
        {
            value = DAT_145ada658;
        }
    }
    AutoRegisterPathBuilderFactory_ctor(DAT_145ada600, value);
    atexit_f(destroy_autoRegisterCombatPathingRequestMultiGoalBuilder);
}
}   // namespace f4m_142ac08c0

// @f4 0x142ac0920
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestStandard''   combatpathingrequest.cpp:78
namespace f4m_142ac0930 {
// The cached name id and its one-time-init state.  src: reasoned name
extern "C" int DAT_145ada648;
extern "C" unsigned int DAT_145ada64c;

// The table the id is registered in.  src: reasoned name
extern "C" char DAT_145ada5e0[];

// The request name and the name record's address.  src: string in the executable
extern "C" char DAT_142d7a3c8[];  // "CombatPathingRequestStandard"
extern "C" char destroy_autoRegisterCombatPathingRequestStandard[];

// Resolves a named request id.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Registers the id in the table.  src: reasoned name
extern "C" void AutoRegisterSmartPtrDerivedPathingType_ctor_3(void* aTable, int aId);

// The registration entry point.  src: reasoned name
extern "C" void atexit_f(void* aName);

// Registers the standard combat-pathing request.
// src: reasoned name
void init_autoRegisterCombatPathingRequestStandard()
{
    int id;
    if ((DAT_145ada64c & 1) == 0)
    {
        DAT_145ada64c |= 1;
        int value = 0;
        BSCRC32_GenerateCRC(&value, DAT_142d7a3c8, 0, 0);
        DAT_145ada648 = value;
        id = value;
    }
    else
    {
        id = DAT_145ada648;
    }

    AutoRegisterSmartPtrDerivedPathingType_ctor_3(DAT_145ada5e0, id);
    atexit_f(destroy_autoRegisterCombatPathingRequestStandard);
}
}   // namespace f4m_142ac0930

// @f4 0x142ac0990
// `anonymous namespace'::`dynamic initializer for 'autoRegisterCombatPathingRequestStandardBuilder''   combatpathingrequest.cpp:83
namespace f4m_142ac09a0 {
extern int DAT_145ada648;
extern int DAT_145ada64c;
extern unsigned char DAT_145ada5f8[];
void AutoRegisterPathBuilderFactory_ctor_2(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterCombatPathingRequestStandardBuilder();

void init_autoRegisterCombatPathingRequestStandardBuilder()
{
    int value;
    {
        int tmp;
        if ((DAT_145ada64c & 1) == 0)
        {
            tmp = 0;
            DAT_145ada64c = DAT_145ada64c | 1;
            BSCRC32_GenerateCRC(&tmp, "CombatPathingRequestStandard", 0, 0);
            DAT_145ada648 = tmp;
            value = tmp;
        }
        else
        {
            value = DAT_145ada648;
        }
    }
    AutoRegisterPathBuilderFactory_ctor_2(DAT_145ada5f8, value);
    atexit_f(destroy_autoRegisterCombatPathingRequestStandardBuilder);
}
}   // namespace f4m_142ac09a0

// @f4 0x142ac0a00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac0a10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac0a10

// @f4 0x142ac0a20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac0a30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac0a30

// @f4 0x142ac0a40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac0a50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac0a50

// @f4 0x142ac0a60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac0a70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac0a70

// @f4 0x142ac0a80
// `anonymous namespace'::`dynamic initializer for 'registerCombatPathingDebugData''   combatpathingrequest.cpp:88
namespace f4m_142ac0a90 {
extern unsigned char DAT_145ada610[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatPathingDebugData();

void init_registerCombatPathingDebugData()
{
    AutoRegisterCombatObject_ctor(DAT_145ada610);
    atexit_f(destroy_registerCombatPathingDebugData);
}
}   // namespace f4m_142ac0a90

// @f4 0x142ac0aa0
// `anonymous namespace'::`dynamic initializer for 'registerCombatPathingSearchArea''   combatpathingrequest.cpp:87
namespace f4m_142ac0ab0 {
extern unsigned char DAT_145ada608[];
void AutoRegisterCombatObject_ctor_2(void*);
void atexit_f(void (*)());
void destroy_registerCombatPathingSearchArea();

void init_registerCombatPathingSearchArea()
{
    AutoRegisterCombatObject_ctor_2(DAT_145ada608);
    atexit_f(destroy_registerCombatPathingSearchArea);
}
}   // namespace f4m_142ac0ab0

// @f4 0x142ac0ac0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac0ad0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada634;
extern float DAT_145ada638;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada634 = fBS2HkScaleSC_f;
	DAT_145ada638 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac0ad0

// @f4 0x142ac0af0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac0b00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada624;
extern float DAT_145ada628;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada624 = fHk2BSScaleSC;
	DAT_145ada628 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac0b00

// @f4 0x142bed990
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bed9a0 {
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
void DestroyNiPtrArray_142bed9a0() {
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
}   // namespace f4m_142bed9a0

// @f4 0x142bed9f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beda00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beda00

// @f4 0x142beda00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beda10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beda10

// @f4 0x142beda10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beda20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beda20

// @f4 0x142beda20
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestAdapter''
namespace f4m_142beda30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145ada5e8;

void destroy_autoRegisterCombatPathingRequestAdapter()
{
    DAT_145ada5e8 = &DAT_142c69d18;
}
}   // namespace f4m_142beda30

// @f4 0x142beda30
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestMultiGoal''
namespace f4m_142beda40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145ada5f0;

void destroy_autoRegisterCombatPathingRequestMultiGoal()
{
    DAT_145ada5f0 = &DAT_142c69d18;
}
}   // namespace f4m_142beda40

// @f4 0x142beda40
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestMultiGoalBuilder''
namespace f4m_142beda50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145ada600;

void destroy_autoRegisterCombatPathingRequestMultiGoalBuilder()
{
    DAT_145ada600 = &DAT_142c69d00;
}
}   // namespace f4m_142beda50

// @f4 0x142beda50
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestStandard''
namespace f4m_142beda60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145ada5e0;

void destroy_autoRegisterCombatPathingRequestStandard_2()
{
    DAT_145ada5e0 = &DAT_142c69d18;
}
}   // namespace f4m_142beda60

// @f4 0x142beda60
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterCombatPathingRequestStandardBuilder''
namespace f4m_142beda70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* DAT_145ada5f8;

void destroy_autoRegisterCombatPathingRequestStandardBuilder()
{
    DAT_145ada5f8 = &DAT_142c69d00;
}
}   // namespace f4m_142beda70

// @f4 0x142beda70
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPathingDebugData''
namespace f4m_142beda80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada610;

void destroy_registerCombatPathingDebugData()
{
    DAT_145ada610 = &DAT_142d096b8;
}
}   // namespace f4m_142beda80

// @f4 0x142beda80
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPathingSearchArea''
namespace f4m_142beda90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ada608;

void destroy_registerCombatPathingSearchArea()
{
    DAT_145ada608 = &DAT_142d096b8;
}
}   // namespace f4m_142beda90
