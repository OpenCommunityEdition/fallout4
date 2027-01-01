#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x140e0e9f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e0ea00 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e0ea00

// @f4 0x140e0ea40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e0ea50 {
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
}   // namespace f4m_140e0ea50

// @f4 0x140e0f6e0
// Actor::IsMountable   actor_interaction.cpp:434
namespace f4m_140e0f6f0 {
extern float DAT_14371c488;  // maximum mount distance

class TESObjectREFR
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabledRefs, bool abIgnoreWorldspace, bool abIgnoreZ) const;
};

class Actor : public TESObjectREFR
{
public:
	virtual bool IsDead(bool abNotEssential) const;  // 600

	bool IsMountable(const Actor* apMount, bool abInstant);
	bool SeatAvailableOnMount(const Actor* apMount) const;

	bool CanBeMounted() const { return ((uiBoolBits >> 1) & 1) != 0; }
	bool IsOnMount() const { return ((uiBoolBits >> 3) & 1) != 0; }
	uint32_t GetSitSleepState() const { return (uiFlags130 >> 14) & 7; }

	uint8_t unk008[0x128];
	uint32_t uiFlags130;   // 130
	uint8_t unk134[0x308];
	uint32_t uiBoolBits;   // 43C
};

// src: PC_PDB_2019 0x140e0f6f0
bool Actor::IsMountable(const Actor* apMount, bool abInstant)
{
	if (apMount && apMount->CanBeMounted() && !apMount->IsDead(false)) {
		const uint32_t uiState = apMount->GetSitSleepState();
		if ((uiState == 0 || uiState == 5 || abInstant) && SeatAvailableOnMount(apMount) && !IsOnMount()) {
			if (!abInstant) {
				const float fMax = DAT_14371c488;
				if (apMount->GetDistanceSqFromReference(this, false, false, true) > fMax * fMax)
					return false;
			}
			return true;
		}
	}
	return false;
}
}   // namespace f4m_140e0f6f0

// @f4 0x140e0f7c0
// Actor::IsDismountable   actor_interaction.cpp:443
namespace f4m_140e0f7d0 {
// src: PC_PDB_2019 0x140e0f7d0
struct ActorFlags
{
    unsigned : 14;
    unsigned mode : 3;
    unsigned : 15;
};
struct Actor
{
    unsigned char unknown[0x130];
    union { ActorFlags bits; volatile unsigned raw; } flags;
};

bool IsDismountable(Actor* self)
{
    unsigned mode = self->flags.bits.mode;
    bool yes = false;
    if (mode == 0 || mode == 5) yes = true;
    else if ((self->flags.raw & 0x1c000) == 0xc000) yes = true;
    return yes;
}
}   // namespace f4m_140e0f7d0

// @f4 0x140e0f8d0
// Actor::GetControllingActor   actor_interaction.cpp:396
namespace f4m_140e0f8e0 {
// addr: 0x140e0f8e0
// src: reasoned, PC_PDB_2019 0x140e0f8e0

struct BSHandleRefObject_140e0f8e0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct Actor_140e0f8e0;

struct RefrInteraction_140e0f8e0
{
    virtual void Destroy(unsigned int flags) throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual int GetType() const throw();
    volatile long m_refCount;

};

struct NiPointer_140e0f8e0
{
    Actor_140e0f8e0* m_pObject;
    NiPointer_140e0f8e0() throw() : m_pObject(0) {}
    ~NiPointer_140e0f8e0() throw();
    operator Actor_140e0f8e0*() const throw() { return m_pObject; }
};

struct BSTSmartPointer_140e0f8e0
{
    RefrInteraction_140e0f8e0* m_ptr;
    BSTSmartPointer_140e0f8e0() throw() : m_ptr(0) {}
    ~BSTSmartPointer_140e0f8e0() throw()
    {
        RefrInteraction_140e0f8e0* released = m_ptr;
        if (released && _InterlockedDecrement(&released->m_refCount) == 0)
            released->Destroy(1);
    }
    operator bool() const throw() { return m_ptr != 0; }
    RefrInteraction_140e0f8e0* operator->() const throw() { return m_ptr; }
};

struct Actor_140e0f8e0
{
    char pad00[0x20];
    BSHandleRefObject_140e0f8e0 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_140e0f8e0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }

    Actor_140e0f8e0* Actor_GetControllingActor() throw();
};

bool TESObjectREFR_GetInteraction(const Actor_140e0f8e0* refr, BSTSmartPointer_140e0f8e0& interaction) throw();
bool RefrInteraction_GetTargetAsActor(const RefrInteraction_140e0f8e0* interaction, NiPointer_140e0f8e0& actor) throw();

inline NiPointer_140e0f8e0::~NiPointer_140e0f8e0() throw()
{
    if (m_pObject)
        m_pObject->DecRefCount();
}

Actor_140e0f8e0* Actor_140e0f8e0::Actor_GetControllingActor() throw()
{
    NiPointer_140e0f8e0 spmount;
    BSTSmartPointer_140e0f8e0 spinteraction;
    if (TESObjectREFR_GetInteraction(this, spinteraction) && spinteraction && spinteraction->GetType() != 1)
        RefrInteraction_GetTargetAsActor(spinteraction.m_ptr, spmount);
    return spmount ? (Actor_140e0f8e0*)spmount : this;
}
}   // namespace f4m_140e0f8e0

// @f4 0x140e0f980
// Actor::GetInteractionHandle   actor_interaction.cpp:409
namespace f4m_140e0f990 {
// src: Bethesda's BSPointerHandle (a 32-bit handle; copying is not trivial, so it is returned through memory)
struct ObjectRefHandle_140e0f990
{
    ObjectRefHandle_140e0f990() {}
    ObjectRefHandle_140e0f990(const ObjectRefHandle_140e0f990& other) : handle(other.handle) {}
    ObjectRefHandle_140e0f990& operator=(const ObjectRefHandle_140e0f990& other) { handle = other.handle; return *this; }
    uint32_t handle;
};

extern const ObjectRefHandle_140e0f990 BSUntypedPointerHandle_hNull; // the null handle

// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class FUN_140e0f990_RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount; // 0x08
    uint32_t      unk0C;
};

// src: Gamebryo NiPointer
template <class T>
struct NiPointer_140e0f990
{
    NiPointer_140e0f990() : object(NULL) {}
    ~NiPointer_140e0f990()
    {
        T* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
    T* object;
};

struct FUN_140e0f990_Process
{
    ObjectRefHandle_140e0f990 AIProcess_GetOccupiedFurniture() throw(); // the handle of the current target
};

class FUN_140e0f990_Target : public FUN_140e0f990_RefObject
{
public:
    uint32_t                  unk10;
    ObjectRefHandle_140e0f990 handle; // 0x14
};

// Reasoned: the actor's target handle, or the handle held by its fallback object.
struct FUN_140e0f990_Actor
{
    bool Actor_IsOnMount() throw();
    bool TESObjectREFR_GetInteraction(NiPointer_140e0f990<FUN_140e0f990_Target>& out) throw();
    ObjectRefHandle_140e0f990 Actor_GetInteractionHandle();

    uint8_t                unk000[0x300];
    FUN_140e0f990_Process* process; // 0x300
};

ObjectRefHandle_140e0f990 FUN_140e0f990_Actor::Actor_GetInteractionHandle()
{
    ObjectRefHandle_140e0f990 result(process ? ObjectRefHandle_140e0f990(process->AIProcess_GetOccupiedFurniture()) : ObjectRefHandle_140e0f990(BSUntypedPointerHandle_hNull));
    if (!result.handle && Actor_IsOnMount())
    {
        NiPointer_140e0f990<FUN_140e0f990_Target> target;
        if (TESObjectREFR_GetInteraction(target))
            result = target.object->handle;
    }
    return result;
}
}   // namespace f4m_140e0f990

// @f4 0x140e0fa20
// Actor::SeatAvailableOnMount   actor_interaction.cpp:505
namespace f4m_140e0fa30 {
struct Condition {
    virtual void Vfunc0();
    virtual bool Evaluate(void* subject, void* extra);
};

struct Ref {
    char pad[0x50];
    Condition condition;
};

struct Handler;

bool Actor_IsBeingRidden(Ref* ref);
void* InteractionUtils_GetPassengerMountKeyword();
bool PassengerInteraction_SeatIsAvailable(Handler* handler, Ref* ref, int flags);

bool Actor_SeatAvailableOnMount(Handler* handler, Ref* ref)
{
    if (Actor_IsBeingRidden(ref)) {
        void* subject = InteractionUtils_GetPassengerMountKeyword();
        if (!ref->condition.Evaluate(subject, 0) || !PassengerInteraction_SeatIsAvailable(handler, ref, 0))
            return false;
    }
    return true;
}
}   // namespace f4m_140e0fa30

// @f4 0x140e0fd40
// Actor::IsSeatOccupied   actor_interaction.cpp:515
namespace f4m_140e0fd50 {
extern BSSpinLock ExtraInteraction_Lock;

struct Provider_140e0fd50 {
    virtual void Dummy0();
    virtual bool Query(void* key, uint32_t flags);      // slot 1
};

struct Node_140e0fd50 {
    char pad00[0x18];
    char list[8];               // 0x18
};

struct Capture_140e0fd50 {
    void** argp;
    bool* resultp;
};

struct Owner_140e0fd50 {
    char pad00[0x50];
    Provider_140e0fd50 provider;    // 0x50

    bool Actor_IsSeatOccupied(void* arg);
};

void* InteractionUtils_GetPassengerMountKeyword(Owner_140e0fd50* self);
Node_140e0fd50* PassengerInteraction_GetInteractionExtra(Owner_140e0fd50* self);
void BSTArray_ForEach(void* list, Capture_140e0fd50** fn);

bool Owner_140e0fd50::Actor_IsSeatOccupied(void* arg) {
    bool result = false;
    if (arg) {
        void* key = InteractionUtils_GetPassengerMountKeyword(this);
        if (provider.Query(key, 0)) {
            Capture_140e0fd50 capture = { &arg, &result };
            Node_140e0fd50* node = PassengerInteraction_GetInteractionExtra(this);
            if (node) {
                Capture_140e0fd50* fn = &capture;
                ExtraInteraction_Lock.Lock();
                BSTArray_ForEach(node->list, &fn);
                ExtraInteraction_Lock.Unlock();
            }
        }
    }
    return result;
}
}   // namespace f4m_140e0fd50

// @f4 0x140e0fee0
// <lambda_734ed0b0b86a00e736ec9049ffb08c0e>::operator()   aiprocess.h:1380
namespace f4m_140e0fef0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_734ed0b0_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140e0fef0

// @f4 0x140e0ff10
// <lambda_349d272e5110fb0d915580feaf846195>::operator()   aiprocess.h:1395
namespace f4m_140e0ff20 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_349d272e_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140e0ff20

// @f4 0x140e0ff50
// <lambda_1947092af49c2219253bbe5ea9f4e332>::operator()   actor_interaction.cpp:521
namespace f4m_140e0ff60 {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject refObj;
    uint8_t pad30[0x104];
    uint32_t flags134;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        if (ptr) {
            ptr->refObj.DecRef();
        }
    }
};

class RefrInteraction {
public:
    uint8_t pad00[0x20];
    void* target20;
    bool GetActor(NiPointer<Actor>& out) const;
};

struct Functor {
    void** targetPtr;
    bool* found;
};

extern "C" uint32_t lambda_1947092a_op_call(Functor* fn, const RefrInteraction* interaction) {
    NiPointer<Actor> actor;
    if (interaction->target20 == *fn->targetPtr) {
        if (interaction->GetActor(actor) && actor.ptr) {
            if ((actor.ptr->flags134 & 0xC0000) == 0x80000) {
                *fn->found = true;
            }
        }
    }
    return (*fn->found == false) ? 1 : 0;
}
}   // namespace f4m_140e0ff60

// @f4 0x140e10000
// <lambda_48d4baaacdf47123c8c4acf20a0251ae>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e10010 {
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
bool lambda_48d4baaa_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140e10010

// @f4 0x140e10080
// <lambda_fba2d57f8b188d2074afbf35b0177549>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e10090 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fba2d57f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e10090

// @f4 0x140e10110
// <lambda_4e7817fc8830a2b04f099bbde9988721>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e10120 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4e7817fc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e10120

// @f4 0x140e10130
// <lambda_4e7817fc8830a2b04f099bbde9988721>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e10140 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_4e7817fc(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e10140

// @f4 0x140e10180
// <lambda_849df976267aeaba6372ebfcc96d48ce>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e10190 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e10190 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e10190 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e10190* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140e10190* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_849df976_op_call(void* context, Entry140e10190** item)
{
    EntryManager140e10190* manager = DAT_1438ccfd0;
    Entry140e10190* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e10190

// @f4 0x140e101d0
// <lambda_849df976267aeaba6372ebfcc96d48ce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e101e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_849df976(ManagedObject* const& object)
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
}   // namespace f4m_140e101e0

// @f4 0x140e102b0
// <lambda_0be0a69a21f8e417ef8f78e968afb90f>::operator()   aiprocess.h:1441
namespace f4m_140e102c0 {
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
int lambda_0be0a69a_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e102c0

// @f4 0x140e102f0
// <lambda_b5edd4a0a42077fde0c2db8ad8bf1114>::operator()   aiprocess.h:1453
namespace f4m_140e10300 {
void BSTArray_Add_2(void* apArg1);

int lambda_b5edd4a0_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140e10300

// @f4 0x140e10320
// <lambda_7d2858143696d6319ecb06ce2ba626af>::operator()   passengerinteraction.h:53
namespace f4m_140e10330 {
extern "C" int lambda_1947092a_op_call(void* self, void* other);

struct Cls_140e10330 {
    void* unk00;
};

struct RefCounted_140e10330 {
    void* vtable;
    volatile long refCount;
};

extern "C" int lambda_7d285814_op_call(Cls_140e10330* self, void** other)
{
    void* rcx = *other;
    int result = 1;
    if (rcx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(rcx);
        int r = reinterpret_cast<int(*)(void*)>(vtbl[3])(rcx);
        if (r == result) {
            void* rdx = *other;
            if (rdx != nullptr) {
                result = lambda_1947092a_op_call(self->unk00, rdx);
            }
        }
    }
    RefCounted_140e10330* rc = static_cast<RefCounted_140e10330*>(*other);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_140e10330

// @f4 0x140e103b0
// <lambda_dfaec0af7ffc26d81f169f0eddf08191>::operator()   aiprocess.h:1441
namespace f4m_140e103c0 {
struct Form_140e103c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e103c0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140e103c0** form);

struct Functor_140e103c0
{
    const uint8_t* formType;
    Collector_140e103c0** collector;

    uint32_t operator()(Form_140e103c0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_dfaec0af_op_call(Functor_140e103c0* self, Form_140e103c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e103c0

// @f4 0x140e104b0
// ExtraInteraction::ForEach<<lambda_7d2858143696d6319ecb06ce2ba626af> >   extradataobjects.h:3379
namespace f4m_140e104c0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach(owner->part, argument);
}
}   // namespace f4m_140e104c0

// @f4 0x140e10520
// PassengerInteraction::ForEachPassengerInteraction<<lambda_1947092af49c2219253bbe5ea9f4e332> >   passengerinteraction.h:46
namespace f4m_140e10530 {
extern "C" {
extern BSSpinLock ExtraInteraction_Lock;
void* __fastcall PassengerInteraction_GetInteractionExtra(const void* mount);
void __fastcall BSTArray_ForEach(void* list, const void** fn);
}

// src: PC_PDB_2019 0x140e10530
void __fastcall ForEachPassengerInteraction_140e10530(const void* arMount, const void* arFunctor) {
    void* mgr = PassengerInteraction_GetInteractionExtra(arMount);
    if (mgr) {
        const void* fn = arFunctor;
        BSAutoLock<BSSpinLock> guard(ExtraInteraction_Lock);
        BSTArray_ForEach((char*)mgr + 0x18, &fn);
    }
}
}   // namespace f4m_140e10530

// @f4 0x140e105a0
// BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140e105b0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140e105b0

// @f4 0x140e105e0
// PlayerCamera::ReturnToLastTempState   playercamera.h:105
namespace f4m_140e105f0 {
extern "C" void* PlayerCamera_PopState(void* param);
extern "C" void TESCamera_SetState(void* param, void* param2);

void PlayerCamera_ReturnToLastTempState(void* param)
{
    void* result = PlayerCamera_PopState(param);
    TESCamera_SetState(param, result);
}
}   // namespace f4m_140e105f0

// @f4 0x142aa6f80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa6f90 {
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
}   // namespace f4m_142aa6f90

// @f4 0x142aa6fb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa6fc0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa6fc0

// @f4 0x142aa6fc0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142aa6fd0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa6fd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa6fd0

// @f4 0x142aa7010
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa7020 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa7020

// @f4 0x142aa7020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa7030 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa7030

// @f4 0x142aa7030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa7040 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa7040

// @f4 0x142aa7040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa7050 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa7050

// @f4 0x142aa7050
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa7060 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa7060

// @f4 0x142aa7060
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa7070 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa7070

// @f4 0x142aa7070
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa7080 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa7080

// @f4 0x142aa7090
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa70a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa70a0

// @f4 0x142aa70b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa70c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa70c0

// @f4 0x142aa70c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa70d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa70d0

// @f4 0x142aa70e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa70f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa70f0

// @f4 0x142aa7100
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa7110 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa7110

// @f4 0x142aa7120
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa7130 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa7130

// @f4 0x142aa7140
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa7150 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa7150

// @f4 0x142aa7160
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa7170 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac7174;
extern float DAT_145ac7178;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac7174 = fBS2HkScaleSC_f;
	DAT_145ac7178 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa7170

// @f4 0x142aa7190
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa71a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac7164;
extern float DAT_145ac7168;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac7164 = fHk2BSScaleSC;
	DAT_145ac7168 = fHk2BSScaleSC;
}
}   // namespace f4m_142aa71a0

// @f4 0x142bdecb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdecc0 {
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
}   // namespace f4m_142bdecc0

// @f4 0x142bded10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bded20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bded20

// @f4 0x142bded20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bded30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bded30

// @f4 0x142bded30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bded40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bded40

// @f4 0x142bded40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bded50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bded50

// @f4 0x142bded50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bded60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bded60

// @f4 0x142bded60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bded70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bded70
