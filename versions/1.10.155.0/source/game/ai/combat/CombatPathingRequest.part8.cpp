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
