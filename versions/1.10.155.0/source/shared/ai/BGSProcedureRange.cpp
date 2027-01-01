#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>

// @f4 0x140014a00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140014a00 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140014a00

// @f4 0x140014a20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140014a20 {
void BSTSmartPointerPrivate_IfHelperDummy();

struct Entry
{
    void* refCount;
};

struct Holder
{
    Entry* current;
    Entry** slot;
};

bool lambda_3763db3e_op_call(Holder* self, Entry* other)
{
    void (*currentHelper)() = BSTSmartPointerPrivate_IfHelperDummy;
    if (self->current->refCount == 0)
    {
        currentHelper = nullptr;
    }
    void (*otherHelper)() = BSTSmartPointerPrivate_IfHelperDummy;
    if (other->refCount == 0)
    {
        otherHelper = nullptr;
    }
    if (otherHelper == currentHelper)
    {
        *self->slot = other;
    }
    return *self->slot == nullptr;
}
}   // namespace f4m_140014a20

// @f4 0x140014a60
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_140014a60 {
extern const __m128 hkMath_hkSse_floatTwo;

__m128 hkMath_quadReciprocal(const __m128* value)
{
    __m128 c = hkMath_hkSse_floatTwo;
    __m128 r = _mm_rcp_ps(*value);
    __m128 p = _mm_mul_ps(*value, r);
    __m128 q = _mm_sub_ps(c, p);
    return _mm_mul_ps(q, r);
}
}   // namespace f4m_140014a60

// @f4 0x140014a80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140014a80 {
// A 32-bit value wrapper.
struct Value140014a80 {
    uint32_t value;

    Value140014a80& lambda_3917b636_ctor(const Value140014a80& other);
};

// Copies the value from another wrapper and returns this one.
Value140014a80& Value140014a80::lambda_3917b636_ctor(const Value140014a80& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140014a80

// @f4 0x140014a90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140014a90 {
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
}   // namespace f4m_140014a90

// @f4 0x140014ae0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140014ae0 {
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
}   // namespace f4m_140014ae0

// @f4 0x140014b50
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140014b50 {
// A visitor step: when an item is given, asks the checker about it and keeps the running answer true only while
// every answer is true. Always asks to continue.

typedef unsigned int uint32_t;

class Item;

class Checker
{
public:
    // Slots 0-2 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual bool Check(Item* item);
};

class AllCheck
{
public:
    uint32_t lambda_b4f61d57_op_call(uint32_t index, Item* item);

    bool* allPassed;
    Checker* checker;
};

uint32_t AllCheck::lambda_b4f61d57_op_call(uint32_t index, Item* item)
{
    if (item)
        *allPassed &= checker->Check(item);
    return 1;
}
}   // namespace f4m_140014b50

// @f4 0x140014bb0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140014bb0 {
struct Validator
{
    virtual void* unknown000();
    virtual void* unknown008();
    virtual void* unknown010();
    virtual void* unknown018();
    virtual bool unknown020(void* argument);
};

struct ValidationContext
{
    bool* accepted;
    Validator* validator;
};

int lambda_8070c6ed_op_call(ValidationContext* context, void* category, void* argument)
{
    if (argument == NULL)
        return 1;
    Validator* validator = context->validator;
    bool* accepted = context->accepted;
    bool valid = validator->unknown020(argument);
    *accepted &= valid;
    return 1;
}
}   // namespace f4m_140014bb0

// @f4 0x140014bf0
// BGSProcedureRange::BGSProcedureRange   bgsprocedurerange.cpp:438
namespace f4m_140014bf0 {
struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t allocationFlags;
    bool active;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable DAT_142c49878;
extern ProcedureVTable DAT_142c4aaf8;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    void Initialize()
    {
        vtable = &DAT_142c49878;
        conditions.Initialize();
    }
};

struct BGSProcedureRange : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        void Clear()
        {
            id = 0;
            object = 0;
        }
    };

    Target target;

    BGSProcedureRange* BGSProcedureRange_ctor();
};

BGSProcedureRange* BGSProcedureRange::BGSProcedureRange_ctor()
{
    Initialize();
    target.Clear();
    vtable = &DAT_142c4aaf8;
    return this;
}
}   // namespace f4m_140014bf0

// @f4 0x140014c70
// BGSProcedureRange::GetNumParamsExpected   bgsprocedurerange.cpp:457
namespace f4m_140014c70 {
// BGSProcedureRange_GetNumParamsExpected: returns the constant 15.
// src: reasoned â€” immediate-return shape.
int BGSProcedureRange_GetNumParamsExpected(void* self) { return 15; }
}   // namespace f4m_140014c70

// @f4 0x140014c80
// BGSProcedureRange::GetCanSucceed   bgsprocedurerange.cpp:448
namespace f4m_140014c80 {
// Always true (a trivial override).
bool BGSProcedureRange_GetCanSucceed()
{
    return true;
}
}   // namespace f4m_140014c80

// @f4 0x140014c90
// BGSProcedureRange::Process   bgsprocedurerange.cpp:476
namespace f4m_140014c90 {
void BGSProcedureRange_ProcessLow(void*, void*);
void BGSProcedureRange_UpdateLeader(void*, void*);
void BGSProcedureRange_UpdateStartIdlingCooldown(void*, void*);
bool BGSProcedureRange_DoGuidedRanging(void*, void*);
void BGSProcedureRange_DoDynamicRanging(void*, void*);

struct VClass {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9(void* arg) = 0;
};

struct Inner {
    char pad[0x2c];
    int field2c;
};

struct Arg2 {
    Inner* ptr;
};

void BGSProcedureRange_Process(VClass* self, Arg2* arg2)
{
    self->v9(arg2);
    int v = arg2->ptr->field2c;
    if (v < 0)
        return;
    if (v > 1) {
        if (v <= 3)
            BGSProcedureRange_ProcessLow(self, arg2);
    } else {
        BGSProcedureRange_UpdateLeader(self, arg2);
        BGSProcedureRange_UpdateStartIdlingCooldown(self, arg2);
        if (!BGSProcedureRange_DoGuidedRanging(self, arg2))
            BGSProcedureRange_DoDynamicRanging(self, arg2);
    }
}
}   // namespace f4m_140014c90

// @f4 0x140014d10
// BGSProcedureRange::ProcessHigh   bgsprocedurerange.cpp:724
namespace f4m_140014d10 {
struct FormProcessor;
struct FormContext;

void BGSProcedureRange_UpdateLeader(FormProcessor* processor, FormContext* context);
void BGSProcedureRange_UpdateStartIdlingCooldown(FormProcessor* processor, FormContext* context);
bool BGSProcedureRange_DoGuidedRanging(FormProcessor* processor, FormContext* context);
void BGSProcedureRange_DoDynamicRanging(FormProcessor* processor, FormContext* context);

void BGSProcedureRange_ProcessHigh(FormProcessor* processor, FormContext* context)
{
    BGSProcedureRange_UpdateLeader(processor, context);
    BGSProcedureRange_UpdateStartIdlingCooldown(processor, context);
    if (!BGSProcedureRange_DoGuidedRanging(processor, context))
    {
        BGSProcedureRange_DoDynamicRanging(processor, context);
    }
}
}   // namespace f4m_140014d10

// @f4 0x140014d60
// BGSProcedureRange::ProcessLow   bgsprocedurerange.cpp:503
namespace f4m_140014d60 {
extern const float DAT_142c4b1dc;
extern float DAT_1436cc0ec;
extern float DefaultRotationSpeedMultS;
extern float DAT_1436cc2cc;
extern float DAT_1436cc2d0;
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class BGSProcessParams;
class IProcedureTreeExecState;
class Actor;
class TESObjectREFR;
class TESWorldSpace;
class IPackageData;
class PathingRequest;

class BGSProcessContext {
public:
	BGSProcessParams* rParams;            // 0x00
	IProcedureTreeExecState* rExecState;  // 0x08
	bool bNodeDone;                       // 0x10
	bool bNodeSucceeded;                  // 0x11
	bool bSuccessCompletesPackage;        // 0x12
};

class BGSProcedureRange;

void BGSProcedureRange_UpdateLeader(const BGSProcedureRange* self, BGSProcessContext* context); // BGSProcedureRange::UpdateLeader  // src: PDB 1.10.155
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* ref); // TESObjectREFR::GetWorldSpace  // src: PDB 1.10.155
IPackageData* BGSProcedureBase_ParameterArray_GetParam(void* parameters, unsigned int index, void* packageData); // BGSProcedureBase::ParameterArray::GetParam  // src: PDB 1.10.155
PathingRequest* PathingRequest_ctor(PathingRequest* request); // PathingRequest::PathingRequest  // src: PDB 1.10.155
void* Actor_GetLocationOnActor(Actor* actor); // Actor::GetLocationOnActor  // src: PDB 1.10.155
float Actor_GetNormalizedAcceleration(Actor* actor); // Actor::GetNormalizedAcceleration  // src: PDB 1.10.155
float Actor_GetNormalizedDeceleration(Actor* actor); // Actor::GetNormalizedDeceleration  // src: PDB 1.10.155
float Actor_GetNormalizedAngleAcceleration(Actor* actor); // Actor::GetNormalizedAngleAcceleration  // src: PDB 1.10.155
void Actor_SetPathfindingGoal(Actor* actor, void* goal); // Actor::SetPathfindingGoal  // src: PDB 1.10.155
void Actor_BuildRequest(Actor* actor, void* request, void* location, void* parentCell, TESWorldSpace* worldSpace, float targetRadius, void* goal, bool a8); // Actor::BuildRequest  // src: PDB 1.10.155
char Actor_IsPathingComplete(Actor* actor); // Actor::IsPathingComplete  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned); // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* initFence); // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void BSPathingSolution_dtor(void* solution); // BSPathingSolution::~BSPathingSolution  // src: PDB 1.10.155

class BGSProcedureRange {
public:
	void ProcessLow(BGSProcessContext& arContext) const; // src: PC_PDB_2019 0x140014d60
};

// src: PC_PDB_2019 0x140014d60
void BGSProcedureRange::ProcessLow(BGSProcessContext& arContext) const
{
	IProcedureTreeExecState* rExecState = arContext.rExecState;
	if (*(unsigned int*)((char*)rExecState + 0xC0) != 3) {
		*(unsigned int*)((char*)rExecState + 0xC0) = 3;
		void** pV5 = (void**)((char*)rExecState + 0xA0);
		void* v5 = *pV5;
		if (v5 != 0) {
			*pV5 = 0;
			if (_InterlockedDecrement((long*)((char*)v5 + 8)) == 0) {
				(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)v5))(v5, 1);
			}
		}
		void* pathingSolution = *(void**)((char*)rExecState + 0xC8);
		if (pathingSolution != 0) {
			*(void**)((char*)rExecState + 0xC8) = 0;
			if (_InterlockedDecrement((long*)pathingSolution) == 0) {
				BSPathingSolution_dtor(pathingSolution);
				if (DAT_1438cce00 != 2) {
					MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
				}
				MemoryManager_Deallocate(DAT_1438cc980, pathingSolution, false);
			}
		}
	}

	void** requestSlot = (void**)((char*)rExecState + 0xA0);
	Actor* processingActor = *(Actor**)arContext.rParams;
	if (*requestSlot == 0 || Actor_IsPathingComplete(processingActor) != 0) {
		BGSProcedureRange_UpdateLeader(this, &arContext);
		void* targetRef = *(void**)((char*)rExecState + 0xF8);
		if (targetRef != 0) {
			Actor* locationActor = 0;
			if (*((unsigned char*)targetRef + 0x1A) == 0x41) {
				locationActor = (Actor*)targetRef;
			}
			if (DAT_1438cce00 != 2) {
				MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
			}
			PathingRequest* newRequest = (PathingRequest*)MemoryManager_Allocate(DAT_1438cc980, 0x140, 0, false);
			if (newRequest != 0) {
				newRequest = PathingRequest_ctor(newRequest);
			}
			PathingRequest* oldRequest = (PathingRequest*)*requestSlot;
			if (newRequest != oldRequest) {
				if (newRequest != 0) {
					_InterlockedIncrement((long*)((char*)newRequest + 8));
				}
				*requestSlot = newRequest;
				if (oldRequest != 0) {
					if (_InterlockedDecrement((long*)((char*)oldRequest + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)oldRequest))(oldRequest, 1);
					}
				}
			}

			BGSProcessParams* p2 = arContext.rParams;
			void* packageData = *(void**)((char*)p2 + 0x10);
			IPackageData* param = BGSProcedureBase_ParameterArray_GetParam((char*)this + 8, 1, packageData);
			float targetRadius;
			if (param != 0) {
				targetRadius = *(float*)((char*)param + 0x10);
			} else {
				targetRadius = DAT_142c4b1dc;
			}

			void* location;
			if (locationActor != 0) {
				location = Actor_GetLocationOnActor(locationActor);
			} else {
				location = (char*)*(void**)((char*)rExecState + 0xF8) + 0xD0;
			}

			TESObjectREFR* targetObject = (TESObjectREFR*)*(void**)((char*)rExecState + 0xF8);
			void* parentCell = *(void**)((char*)targetObject + 0xB8);
			TESWorldSpace* worldSpace = TESObjectREFR_GetWorldSpace(targetObject);
			Actor_BuildRequest(processingActor, requestSlot, location, parentCell, worldSpace, targetRadius, 0, false);

			void* execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x10) = DefaultRotationSpeedMultS;
			*(float*)((char*)execData + 0x14) = DAT_1436cc2cc;
			*(float*)((char*)execData + 0x18) = DAT_1436cc2d0;
			void* execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x20) = Actor_GetNormalizedAcceleration(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x24) = Actor_GetNormalizedDeceleration(processingActor);
			execData2 = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData2 + 0x28) = Actor_GetNormalizedAngleAcceleration(processingActor);
			execData = *(void**)((char*)rExecState + 0xA8);
			*(float*)((char*)execData + 0x1C) = DAT_1436cc0ec;

			void* desiredGoal = *(void**)((char*)rExecState + 0xA8);
			if (desiredGoal != 0) {
				_InterlockedIncrement((long*)((char*)desiredGoal + 8));
			}
			void* requestObject = *requestSlot;
			void* currentGoal = *(void**)((char*)requestObject + 0x100);
			if (desiredGoal != currentGoal) {
				if (desiredGoal != 0) {
					_InterlockedIncrement((long*)((char*)desiredGoal + 8));
				}
				*(void**)((char*)requestObject + 0x100) = desiredGoal;
				if (currentGoal != 0) {
					if (_InterlockedDecrement((long*)((char*)currentGoal + 8)) == 0) {
						(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)currentGoal))(currentGoal, 1);
					}
				}
			}
			if (desiredGoal != 0) {
				if (_InterlockedDecrement((long*)((char*)desiredGoal + 8)) == 0) {
					(*(void (**)(void*, unsigned __int64))(*(unsigned __int64*)desiredGoal))(desiredGoal, 1);
				}
			}

			requestObject = *requestSlot;
			*((unsigned char*)requestObject + 0x83) &= 0xFE;
			*((unsigned char*)requestObject + 0x83) |= 2;
			Actor_SetPathfindingGoal(processingActor, requestSlot);
		}
	}
}
}   // namespace f4m_140014d60

// @f4 0x1400151e0
// BGSProcedureRange::UpdateStartIdlingCooldown   bgsprocedurerange.cpp:542
namespace f4m_1400151e0 {
struct Subobject128 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual float Slot5();
};

struct Object;
typedef bool (*ObjectPredicate)(Object*);

struct Object {
    ObjectPredicate* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1B[0x10D];
    Subobject128 subobject;
    uint8_t pad130[0x1D0];
    void* state;
};

struct Reference {
    uint8_t pad00[0xF8];
    Object* baseForm;
};

struct Arguments {
    Object** source;
    Reference* target;
};

extern "C" {
extern float DAT_142c4b1b8;
extern void* pPlayer;
Object* PlayerCharacter_GetActorDoingPlayerCommand(void* manager);
void AIProcess_StartRangeWaypointIdleTimer(void* state);
}

void BGSProcedureRange_UpdateStartIdlingCooldown(void*, const Arguments* args)
{
    Object* form = args->target->baseForm;
    Object* target = form->formType == 0x41 ? form : 0;
    if (target) {
        Object* source = *args->source;
        if (source->state) {
            if (target->subobject.Slot5() > DAT_142c4b1b8 ||
                source->vtable[0xFE](source) ||
                target->vtable[0xFE](target) ||
                PlayerCharacter_GetActorDoingPlayerCommand(pPlayer) == source) {
                AIProcess_StartRangeWaypointIdleTimer(source->state);
            }
        }
    }
}
}   // namespace f4m_1400151e0

// @f4 0x140017870
// BGSProcedureRange::InitExecState   bgsprocedurerange.cpp:1419
namespace f4m_140017870 {
extern int BSUntypedPointerHandle_hNull;
void* Actor_GetActorHandle(void*, void*);
void BSTEventSource_RegisterSink(void*, void*);

struct A {
    char pad[0x9c];
    int field9c;
};

struct Arg2 {
    void* field0;
    A* field8;
};

void BGSProcedureRange_InitExecState(void*, Arg2* arg2)
{
    A* a = arg2->field8;
    if (a->field9c != BSUntypedPointerHandle_hNull)
        return;
    void** p0 = (void**)arg2->field0;
    void* b = *p0;
    void* tmp;
    void* r = Actor_GetActorHandle(b, &tmp);
    a->field9c = *(int*)r;
    BSTEventSource_RegisterSink((char*)b + 0x170, (char*)a + 8);
}
}   // namespace f4m_140017870

// @f4 0x140017a80
// BGSProcedureRange::InitSDM   bgsprocedurerange.cpp:466
namespace f4m_140017a80 {
class BGSProcedureRange; // src: RTTI
class IProcedure;        // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureRange, IProcedure>        ProcedureRangeCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureRange_f;
extern "C" uint32_t      DAT_1458ceb00;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureRange();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureRangeFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Range" );

    if ( ( DAT_1458ceb00 & 1 ) == 0 )
    {
        DAT_1458ceb00 |= 1;
        void* self = new ( &autoRegBGSProcedureRange_f )
            AutoRegisterFactory<ProcedureRangeCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureRange_f ) AutoRegisterCreator<BGSProcedureRange, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureRange );
    }
}
}   // namespace f4m_140017a80

// @f4 0x140018010
// BGSProcedureRangeExecState::CleanUp   bgsprocedurerange.cpp:1621
namespace f4m_140018010 {
// Does nothing (an empty override or callback).
void BGSProcedureRangeExecState_CleanUp()
{
}
}   // namespace f4m_140018010

// @f4 0x140018020
// BGSProcedureRangeExecState::RecycleChildren   bgsprocedurerange.cpp:1627
namespace f4m_140018020 {
// addr: 0x140018020
// src: public symbol PC_PDB_2019 0x140018020
// BGSProcedureRangeExecState::RecycleChildren()

extern unsigned int DAT_1436cc420;
extern float DAT_1436cc438;

struct NiPoint3_140018020
{
    float x;
    float y;
    float z;
};

struct BSNavmeshWaypoint_140018020
{
    NiPoint3_140018020 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

class BSPathingLocation_140018020;
class CompanionWarpUtil_140018020;

// BSPathingLocation::ClearTriangleData, CompanionWarpUtil::Initialize
extern void BSPathingLocation_ClearTriangleData(BSPathingLocation_140018020* self);
extern void CompanionWarpUtil_Initialize(CompanionWarpUtil_140018020* self, unsigned int uiMaxAttempts, float fDistance, unsigned int uiType, bool bEnabled);

class BSPathingLocation_140018020
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
};

class CompanionWarpUtil_140018020
{
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};

class NiNode_140018020;

class BSHandleRefObject_140018020
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class TESObjectREFR_140018020
{
public:
    virtual void Unused0();

    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    BSHandleRefObject_140018020 handleRef;
};

template <class T>
class NiPointer_140018020
{
public:
    NiPointer_140018020& operator=(T* p)
    {
        if (m_pObject != p)
        {
            T* old = m_pObject;
            m_pObject = p;
            if (old)
            {
                BSHandleRefObject_140018020* pRef = &old->handleRef;
                if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                    pRef->DeleteThis();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSPathingRequest_140018020
{
public:
    virtual ~BSPathingRequest_140018020();

    long m_refCount;
};

class MovementParameters_140018020
{
public:
    virtual ~MovementParameters_140018020();

    long m_refCount;
};

class BSActorPathingMessageList_140018020
{
public:
    ~BSActorPathingMessageList_140018020();

    int unk00;
};

class BSIntrusiveRefCounted_140018020
{
public:
    long m_refCount;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted_140018020
{
public:
    ~BSActorPathingMessageQueue()
    {
        ClearMessages();
        ClearMessages();
        ClearMessages();
    }
    void ClearMessages();

    BSActorPathingMessageList_140018020 Pending;
    BSActorPathingMessageList_140018020 Active;
    BSActorPathingMessageList_140018020 Free;
};

template <class T>
class BSTSmartPointer_140018020
{
public:
    BSTSmartPointer_140018020& operator=(T* p)
    {
        if (m_pObject != p)
        {
            if (p)
                _InterlockedIncrement(&p->m_refCount);
            T* old = m_pObject;
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pObject;
};

class BGSProcedureRangeExecState_140018020
{
public:
    void* vtable;
    unsigned long long unk08;
    NiPointer_140018020<NiNode_140018020> spWaypointGeometry;
    BSPathingLocation_140018020 CurrentTargetLocation;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    BSNavmeshWaypoint_140018020 CurrentWaypoint;
    CompanionWarpUtil_140018020 WarpUtil;
    float fLastWaypointEvalTime;
    unsigned int hActor;
    BSTSmartPointer_140018020<BSPathingRequest_140018020> spRequest;
    BSTSmartPointer_140018020<MovementParameters_140018020> spParameters;
    BSTSmartPointer_140018020<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer_140018020<BSPathingRequest_140018020> spRequestFromLeaderToLocation;
    int eState;
    int eDestination;
    unsigned long long spSolution;
    int iSpliceStartIndex;
    int iSpliceEndIndex;
    int MovementTimer;
    int GoToLeaderCooldown;
    int SideSwitchCooldown;
    NiPoint3_140018020 IdleWanderPoint;
    bool bDoSplice;
    bool bPreferRightSide;
    bool RequiresDirectPathFromLeader;
    bool IsVisible;
    int unkF4;
    NiPointer_140018020<TESObjectREFR_140018020> spLeaderRef;
};

void BGSProcedureRangeExecState_RecycleChildren(BGSProcedureRangeExecState_140018020* self)
{
    BSPathingLocation_ClearTriangleData(&self->CurrentTargetLocation);
    self->CurrentWaypoint.usTriangleIndex = 0xffff;
    CompanionWarpUtil_Initialize(&self->WarpUtil, DAT_1436cc420, DAT_1436cc438, 2, true);
    self->fLastWaypointEvalTime = -FLT_MAX;
    self->spLeaderRef = 0;
    self->spRequest = 0;
    self->spParameters = 0;
    self->spMessageQueue = 0;
    self->eState = 0;
}
}   // namespace f4m_140018020

// @f4 0x140018130
// BGSProcedureRangeExecState::SaveGame   bgsprocedurerange.cpp:1652
namespace f4m_140018130 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(ActorHandle handle)
{
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void BGSSaveGameBuffer_SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);   // SaveDataEndian
    void BGSSaveGameBuffer_SaveFormID(const TESForm* form, uint32_t flags);                                   // SaveFormID
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);                                                         // ExpandBuffer

    // writes count copies of value
    template <class T>
    void Write(T value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                BGSSaveGameBuffer_ExpandBuffer(size);
            *(T*)(m_buffer + m_size) = value;
            m_size = size;
        }
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    T* m_pointer;
};

class BSPathingRequest;

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (BSPathingLocation)
class BSPathingLocation
{
public:
    void Write(BSPathingStreamWrite& stream) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);   // slot 6
};

// src: PC_PDB_2019 (BSTEventSink<MovementMessageUpdateRequestImmediate>)
class MovementMessageUpdateRequestImmediateSink
{
public:
    virtual ~MovementMessageUpdateRequestImmediateSink();
};

// src: PC_PDB_2019 (BGSProcedureRangeExecState)
class BGSProcedureRangeExecState : public IProcedureTreeExecState, public MovementMessageUpdateRequestImmediateSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    void* spWaypointGeometry;                                       // 10
    BSPathingLocation CurrentTargetLocation;                        // 18
    uint8_t pad48[0x9c - 0x48];
    ActorHandle hActor;                                             // 9c
    BSTSmartPointer<BSPathingRequest> spRequest;                    // a0
    void* spParameters;                                             // a8
    void* spMessageQueue;                                           // b0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;  // b8
    int32_t eState;                                                 // c0
    int32_t eDestination;                                           // c4
    void* spSolution;                                               // c8
    int32_t iSpliceStartIndex;                                      // d0
    int32_t iSpliceEndIndex;                                        // d4
    AITimeStamp MovementTimer;                                      // d8
    AITimeStamp GoToLeaderCooldown;                                 // dc
    AITimeStamp SideSwitchCooldown;                                 // e0
    NiPoint3 IdleWanderPoint;                                       // e4
    bool bDoSplice;                                                 // f0
    bool bPreferRightSide;                                          // f1
    bool RequiresDirectPathFromLeader;                              // f2
    bool IsVisible;                                                 // f3
    void* spLeaderRef;                                              // f8
};

// src: PC_PDB_2019 0x140018130
void BGSProcedureRangeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    PathingStreamSaveGame requestStream;
    requestStream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    CurrentTargetLocation.Write(requestStream.Stream());
    requestStream.Stream().WriteRequest(spRequest);
    requestStream.Stream().WriteRequest(spRequestFromLeaderToLocation);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveDataEndian(&eDestination, sizeof(eDestination), sizeof(eDestination), 0);
    MovementTimer.SaveGame(apSaveGameBuffer);
    GoToLeaderCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(IdleWanderPoint);
    SideSwitchCooldown.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bPreferRightSide);
    ActorPointer actor = LookupActor(hActor);
    apSaveGameBuffer->BGSSaveGameBuffer_SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    apSaveGameBuffer->Write(RequiresDirectPathFromLeader);
    apSaveGameBuffer->Write(IsVisible);
    requestStream.PathingStreamSaveGame_dtor();
}
}   // namespace f4m_140018130

// @f4 0x140018590
// BGSProcedureRangeExecState::InitLoadGame   bgsprocedurerange.cpp:1704
namespace f4m_140018590 {
extern unsigned int DAT_1436cc420;
extern float DAT_1436cc438;
extern NiPoint3 NiPoint3_ZERO;
extern float DAT_142c4b1c4;

class BGSLoadFormBuffer;
class NiNode;
class TESObjectREFR;
class BSPathingCell;
class BSNavmeshInfo;
class BSNavmesh;
class BSActorPathingMessageQueue;
class Actor;
class HandleManager;
class MovementMessageUpdateRequestImmediate;

// src: reasoned from the virtual destructor and intrusive reference count
class BSPathingRefObject {
public:
    virtual ~BSPathingRefObject() throw(); // Q14: The scoped intrusive reference uses a non-throwing release.

    long refCount;

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
};

// src: PC_PDB_2019 (smart pointer types)
struct BSTSmartPointerIntrusiveRefCount;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            ptr->IncRef();
    }

    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        Assign(other.ptr);
        return *this;
    }

    BSTSmartPointer& operator=(T* replacement)
    {
        Assign(replacement);
        return *this;
    }

    T* ptr;

private:
    void Assign(T* replacement) throw()
    {
        // Q14: Test the incoming pointer against the current pointer before replacing it.
        if (replacement == ptr)
            return;

        T* previous = ptr;
        if (replacement)
            replacement->IncRef();
        ptr = replacement;
        if (previous)
            previous->DecRef();
    }
};

// src: PC_PDB_2019 (handle and event types)
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& result);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

// src: PC_PDB_2019 (location and filter types)
struct FindTriangleForLocationFilter {
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char traversal, float minHeight, float maxHeight);
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);

private:
    unsigned char traversal;
    float minHeight;
    float maxHeight;
};

class BSPathingLocation {
public:
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);

private:
    NiPoint3 position;
    unsigned int locationFlags;
    BSTSmartPointer<BSPathingCell> cell;
    const BSNavmeshInfo* navMeshInfo;
    const BSNavmesh* navMesh;
    unsigned short triangle;
    float navMeshHeight;
};

// src: reasoned from the movement parameters reset
class MovementParameters : public BSPathingRefObject {
public:
    NiPoint3 targetDirection;
    float targetSpeed;
    float turnSpeed;
    float acceleration;
    float deceleration;
};

// src: PC_PDB_2019 (request type and pathing members)
class BSPathingRequest : public BSPathingRefObject {
public:
    BSPathingLocation start;
    BSPathingLocation destination;
    std::aligned_storage<0x6c, 4>::type searchParameters;
    unsigned char traversal;
    std::aligned_storage<0x20, 1>::type smoothingParameters;
    BSTSmartPointer<MovementParameters> movementParameters;
};

class BSPathingSolution {
public:
    ~BSPathingSolution();

    void IncRef()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

private:
    long refCount;
};

// src: PC_PDB_2019 (path manager singleton)
class BSPathManager {
public:
    BSPathManager();
    ~BSPathManager();

    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request,
                   const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool rebuild);
};

extern BSPathManager DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
extern void QInstance_2_destroy_instance();

unsigned char* InitializeFields8And10And19And0(unsigned char* manager);

// src: modding community (handle reference count and mask)
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: reasoned from the actor handle and immediate movement event source
class Actor {
public:
    std::aligned_storage<0x20, 8>::type form;
    BSHandleRefObject handleRef;
    std::aligned_storage<0x140, 8>::type referenceAndActorInterfaces;
    BSTEventSource<MovementMessageUpdateRequestImmediate> movementUpdateRequests;

    void DecRefCount()
    {
        handleRef.DecRefCount();
    }
};

// src: PC_PDB_2019 (range procedure members)
class CompanionWarpUtil {
public:
    void Initialize(unsigned int attempts, float distance, unsigned int mode, bool enabled);

private:
    unsigned int attempts;
    float distance;
    unsigned int modeAndFlags;
};

class BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned int navMeshID;
    unsigned short triangle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class IProcedureTreeExecState {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*) = 0;
};

class BGSProcedureRangeExecState : public IProcedureTreeExecState,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    virtual void InitLoadGame(BGSLoadFormBuffer*);

private:
    struct WaypointRecord;

    enum RANGE_STATE {
        kIdle,
        kMoving,
        kPathPending
    };

    enum DESTINATION_MODE {};

    NiPointer<NiNode> spWaypointGeometry;
    BSPathingLocation CurrentTargetLocation;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> ValidWaypoints;
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
    BSNavmeshWaypoint CurrentWaypoint;
    CompanionWarpUtil WarpUtil;
    float fLastWaypointEvalTime;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<MovementParameters> spParameters;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;
    RANGE_STATE eState;
    DESTINATION_MODE eDestination;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 0x140018590
void BGSProcedureRangeExecState::InitLoadGame(BGSLoadFormBuffer*)
{
    WarpUtil.Initialize(DAT_1436cc420, DAT_1436cc438, 2, true);

    BSPathingRequest* request = spRequest.ptr;
    if (!request) {
        spParameters.ptr->targetSpeed = 0.0f;
        // Q14: The direction components are assigned as scalars.
        MovementParameters* parameters = spParameters.ptr;
        parameters->targetDirection.x = NiPoint3_ZERO.x;
        parameters->targetDirection.y = NiPoint3_ZERO.y;
        parameters->targetDirection.z = NiPoint3_ZERO.z;
        spParameters.ptr->turnSpeed = 0.0f;
        spParameters.ptr->acceleration = 0.0f;
        spParameters.ptr->deceleration = 0.0f;
    } else {
        BSTSmartPointer<MovementParameters> parameters(request->movementParameters);
        spParameters = parameters;
    }

    CurrentTargetLocation.ClearTriangleData();
    if (BSPathingRequest* currentRequest = spRequest.ptr) {
        FindTriangleForLocationTraversableFilter filter(currentRequest->traversal, 0.0f, DAT_142c4b1c4);
        CurrentTargetLocation.ResolveNavMeshInfo(filter);
    }

    if (eState == kPathPending) {
        // Q14: Use the existing path manager singleton and its initialization guard.
        if ((DAT_1458cd0c8 & 1) == 0) {
            DAT_1458cd0c8 |= 1;
            InitializeFields8And10And19And0(reinterpret_cast<unsigned char*>(&DAT_1458cd0a8));
            atexit(QInstance_2_destroy_instance);
        }
        if (!DAT_1458cd0a8.BuildPath(spRequestFromLeaderToLocation, spMessageQueue, true))
            eState = kIdle;
    } else if (eState == kMoving) {
        eState = kIdle;
        spRequest = static_cast<BSPathingRequest*>(0);
        spSolution = static_cast<BSPathingSolution*>(0);
    }

    NiPointer<Actor> spactor = {0};
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (Actor* actor = spactor.ptr) {
        actor->movementUpdateRequests.RegisterSink(this);
        actor->DecRefCount();
    }
}
}   // namespace f4m_140018590

// @f4 0x140018810
// BGSProcedureRangeExecState::AddInvalidWaypoint   bgsprocedurerange.cpp:1895
namespace f4m_140018810 {
// src: PC_PDB_2019 0x140018810

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BSNavmeshWaypoint
{
    NiPoint3 Position;
    unsigned short usTriangleIndex;
    unsigned int uiFlags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> allocatorFunctor(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocatorFunctor, capacity, sizeof(T));
        if (index == (uint32_t)-1)
            return 0;
        return (T*)data + index;
    }

    void Add(const T& item)
    {
        T* added = AddUninitialized();
        if (added != 0)
            *added = item;
    }
};

template <class T, class U>
struct ArrayEqualFunctor
{
    ArrayEqualFunctor() {}
};

template <class T, class Compare, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& array, const U& item, uint32_t startIndex, const Compare& compare);

class BGSProcedureRangeExecState
{
public:
    struct WaypointRecord
    {
        float fRange;
        float fTime;
        NiPoint3 Position;
        unsigned short usTriangleIndex;
        unsigned int uiFlags;

        WaypointRecord() {}

        WaypointRecord(float range, float time, float ax, float ay, float az, unsigned short tri, unsigned int fl)
            : fTime(time), fRange(range), Position(ax, ay, az), usTriangleIndex(tri), uiFlags(fl) {}
    };

    void AddInvalidWaypoint(const BSNavmeshWaypoint& arWaypoint, float afCurrentTime);

    uint8_t unk00[0x60];
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
};

void BGSProcedureRangeExecState::AddInvalidWaypoint(const BSNavmeshWaypoint& arWaypoint, float afCurrentTime)
{
    float x = arWaypoint.Position.x;
    float y = arWaypoint.Position.y;
    float z = arWaypoint.Position.z;
    unsigned short triangleIndex = arWaypoint.usTriangleIndex;
    unsigned int flags = arWaypoint.uiFlags;

    uint32_t index;
    {
        WaypointRecord wpr;
        wpr.fRange = -FLT_MAX;
        wpr.fTime = afCurrentTime;
        wpr.Position.x = x;
        wpr.Position.y = y;
        wpr.Position.z = z;
        wpr.usTriangleIndex = triangleIndex;
        wpr.uiFlags = flags;

        index = Find(InvalidWaypoints, wpr, 0, ArrayEqualFunctor<WaypointRecord, WaypointRecord>());
    }

    if (index == (uint32_t)-1)
    {
        WaypointRecord* added = InvalidWaypoints.AddUninitialized();
        if (added != 0)
        {
            new (added) WaypointRecord(-FLT_MAX, afCurrentTime, x, y, z, triangleIndex, flags);
        }
    }
}
}   // namespace f4m_140018810

// @f4 0x140018b60
// BGSProcedureRangeExecState::ShouldIdle   bgsprocedurerange.cpp:1644
namespace f4m_140018b60 {
class AIProcess
{
public:
    bool CheckRangeWaypointIdleTimer() const;
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t unk30[0x300 - 0x30];
    AIProcess* currentProcess;   // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        if (ptr)
        {
            ptr->handleRef.DecRefCount();
        }
    }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, Actor*& outActor);

class BGSProcedureRangeExecState
{
public:
    uint8_t unk00[0x9c];
    uint32_t hActor; // 0x9c

    bool ShouldIdle() const;
};

// src: PC_PDB_2019 0x140018b60
bool BGSProcedureRangeExecState::ShouldIdle() const
{
    Actor* spactor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(hActor, spactor);
    NiPointerHolder<Actor> actor = { spactor };
    bool result = actor.ptr && actor.ptr->currentProcess && actor.ptr->currentProcess->CheckRangeWaypointIdleTimer();
    actor.Release();
    return result;
}
}   // namespace f4m_140018b60

// @f4 0x140018c00
// BGSProcedureRangeExecState::ProcessEvent   bgsprocedurerange.cpp:1971
namespace f4m_140018c00 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);
extern "C" float BSPathingSolution_ComputeDistanceBetweenNodes(const void* path, uint32_t a, uint32_t b);
extern "C" void SetDesiredMoveModeAndPathingSpeed_f(void* self, float value);
extern "C" float DAT_142c4b18c;

struct Cls_140018c00 {
    uint8_t unk00[0x94];
    uint8_t unk94[0x24];
    uint32_t unk_b8;
};

struct RefCounted_140018c00 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct PathHolder_140018c00 {
    uint8_t unk00[0x18];
    void* path;
};

extern "C" int BGSProcedureRangeExecState_ProcessEvent(Cls_140018c00* self, PathHolder_140018c00* holder)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->unk94, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (self->unk_b8 == 4U) {
            float len = BSPathingSolution_ComputeDistanceBetweenNodes(holder->path, 0, 0xFFFFFFFFU);
            if (len > DAT_142c4b18c) {
                SetDesiredMoveModeAndPathingSpeed_f(ptr, len);
            }
        }
        RefCounted_140018c00* rc = reinterpret_cast<RefCounted_140018c00*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 0;
}
}   // namespace f4m_140018c00

// @f4 0x140018ca0
// BGSProcedureRangeExecState::SelectBestWaypointForActor   bgsprocedurerange.cpp:1940
namespace f4m_140018ca0 {
extern uint64_t DAT_145b5b6d8;     // tick counter
extern const float DAT_142c4b194;  // tick scale
extern const float DAT_1436cc300;
extern const float DAT_1436cc318;

struct CandidateInfo
{
	CandidateInfo& operator=(const CandidateInfo& a_rhs)
	{
		a = a_rhs.a;
		b = a_rhs.b;
		c = a_rhs.c;
		d = a_rhs.d;
		e = a_rhs.e;
		return *this;
	}

	uint32_t a;  // 00
	uint32_t b;  // 04
	uint32_t c;  // 08
	uint16_t d;  // 0C
	uint16_t pad0E;
	uint32_t e;  // 10
};

struct Candidate
{
	float         score;  // 00
	uint32_t      unk04;  // 04
	CandidateInfo info;   // 08
};

struct CandidateArray
{
	Candidate* begin() const { return size == 0 ? 0 : data; }
	Candidate* end() const { return size == 0 ? 0 : data + size; }

	Candidate* data;      // 00
	uint32_t   capacity;  // 08
	uint32_t   pad0C;     // 0C
	uint32_t   size;      // 10
};

struct TargetData
{
	uint8_t unk00[0xD0];
	uint8_t position[0x10];  // D0
};

class CandidatePicker
{
public:
	void BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor(void* a_context, void* a_position, float a_first, float a_second);
	bool BGSProcedureRangeExecState_SelectBestWaypointForActor(void* a_context, CandidateInfo* a_best);

	uint8_t        unk000[0x48];
	CandidateArray candidates;  // 48
	uint8_t        unk060[0x38];
	float          time;        // 98
	uint8_t        unk09C[0x5C];
	TargetData*    target;      // F8
};

bool CandidatePicker::BGSProcedureRangeExecState_SelectBestWaypointForActor(void* a_context, CandidateInfo* a_best)
{
	bool found = false;
	time = static_cast<float>(DAT_145b5b6d8) * DAT_142c4b194;
	BGSProcedureRangeExecState_EnumerateWaypointsWithinCylinderForActor(a_context, target->position, DAT_1436cc300, DAT_1436cc318);
	if (candidates.size != 0) {
		float best = 0.0f;
		for (Candidate* it = candidates.begin(), *end = candidates.end(); it != end; ++it) {
			if (it->score > best) {
				found = true;
				best = it->score;
				*a_best = it->info;
			}
		}
	}
	return found;
}
}   // namespace f4m_140018ca0

// @f4 0x140019680
// RangeFollowerInfo::SaveGame   bgsprocedurerange.cpp:2061
namespace f4m_140019680 {
struct Payload {
    uint32_t header;
    uint32_t value;
    float x;
    float y;
    float z;
};

struct WriteBuffer {
    void* header;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" {
void AITimeStamp_SaveGame(const Payload* self, WriteBuffer* buffer);
void BGSSaveGameBuffer_ExpandBuffer(WriteBuffer* buffer, uint32_t requiredSize);
}

void FUN_ADDRESS(const Payload* self, WriteBuffer* buffer)
{
    AITimeStamp_SaveGame(self, buffer);

    uint32_t end = buffer->size;
    const uint32_t value = self->value;
    end += 4;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->size) = value;
    buffer->size = end;

    end += 4;
    const float x = self->x;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = x;
    buffer->size = end;

    end += 4;
    const float y = self->y;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = y;
    buffer->size = end;

    end += 4;
    const float z = self->z;
    if (end > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);
    *reinterpret_cast<float*>(buffer->data + buffer->size) = z;
    buffer->size = end;
}
}   // namespace f4m_140019680

// @f4 0x140019760
// RangeFollowerInfo::LoadGame   bgsprocedurerange.cpp:2072
namespace f4m_140019760 {
void AITimeStamp_LoadGame(void*, void*);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void RangeFollowerInfo_LoadGame(int* self, void* arg2)
{
    AITimeStamp_LoadGame(self, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 1, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 2, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 3, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 4, 4, 4);
}
}   // namespace f4m_140019760

// @f4 0x140019a00
// RangeLeaderInfo::LoadGame   bgsprocedurerange.cpp:2258
namespace f4m_140019a00 {
void AITimeStamp_LoadGame(void*, void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSTArray_SetSize(void*, uint32_t);
void BGSLoadGameBuffer_LoadFormID(void*, void*);

struct S {
    char pad[8];
    int* arr;
};

void RangeLeaderInfo_LoadGame(S* self, void* arg2)
{
    AITimeStamp_LoadGame(self, arg2);
    uint32_t n = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    BSTArray_SetSize(&self->arr, n);
    for (uint32_t i = 0; i < n; i++)
        BGSLoadGameBuffer_LoadFormID(arg2, &self->arr[i]);
}
}   // namespace f4m_140019a00

// @f4 0x14001a710
// BGSRangeFormationsSingleton::SaveGame   bgsprocedurerange.cpp:2392
namespace f4m_14001a710 {
class TESForm;
class Actor;
class RangeFollowerInfo;
class RangeLeaderInfo;
class HandleManager;
class BSTSingletonSDMOpStaticBuffer;
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE> class BSUntypedPointerHandle;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle;

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int auiFormID);
    template <class T, class Handle> void SaveFormID(BSPointerHandle<T, Handle> a_handle, unsigned int auiFormID);
    void SaveVariableSizedValue(unsigned int auiValue);
};

// A reference-counted object as NiPointer sees it: the low ten bits of the count record changes since the last one
class BSRefObject
{
public:
    virtual ~BSRefObject();
    virtual void OnRefCountChanged();   // slot 1

    void Release()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            OnRefCountChanged();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESForm {};

class Actor : public TESForm
{
public:
    void Release() { refCounted.Release(); }

    unsigned char unused000[0x20];
    BSRefObject refCounted;   // 0x20
};

// A handle to an actor, and the smart pointer the handle manager resolves it into
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

// The part of the engine's smart pointer that the handle manager fills (the release is written out below)
template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};

// The engine's hash table (BSTScatterTable). The shared headers do not carry it yet, so this is the part
// SaveGame uses; the constructor, the destructor, Kernel::SetAt and Rehash are the game's own functions.
struct BSTScatterTableDefaultKVStorage {};

// A slot of the table: the key, the value and the chain pointer (null while the slot is empty)
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

// The table's hash policy: a CRC of the key
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, unsigned int GROW = 8>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type Entry;

    template <class F>
    bool SetAt(Entry* a_table, unsigned int auiHash, const key_type& a_key, const value_type& a_value, F& a_functor);

    unsigned int unused000;          // 0x00
    unsigned int m_size;             // 0x04
    unsigned int m_freeCount;        // 0x08
    unsigned int m_growThreshold;    // 0x0C
    Entry* m_chainEnd;               // 0x10
    Entry* unused018;                // 0x18
    Entry* m_table;                  // 0x20
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
public:
    struct ConstIterator
    {
        Entry* m_entry;
        Entry* m_bufferEnd;

        ConstIterator(Entry* a_entry, Entry* a_bufferEnd) : m_entry(a_entry), m_bufferEnd(a_bufferEnd) {}

        ConstIterator& operator++()
        {
            do
            {
                ++m_entry;
            }
            while (m_entry < m_bufferEnd && m_entry->IsEmpty());
            return *this;
        }
        const Entry& operator*() const { return *m_entry; }
        const Entry* operator->() const { return m_entry; }
        bool operator!=(const ConstIterator& a_other) const { return m_entry != a_other.m_entry; }
    };

    // Advance a_entry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(Entry*& a_entry, Entry* a_bufferEnd)
    {
        if (a_entry < a_bufferEnd && a_entry->IsEmpty())
        {
            ++a_entry;
            return true;
        }
        return false;
    }

    // The first occupied slot; past the buffer when every slot is empty
    ConstIterator begin() const
    {
        Entry* pEntry = nullptr;
        Entry* pBufferEnd = nullptr;
        if (m_table)
        {
            pBufferEnd = m_table + m_size;
            pEntry = m_table;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return ConstIterator(pEntry, pBufferEnd);
    }

    ConstIterator end() const
    {
        Entry* pBufferEnd = m_table ? m_table + m_size : nullptr;
        return ConstIterator(pBufferEnd, pBufferEnd);
    }

    unsigned int size() const { return m_size - m_freeCount; }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();
};

// The 8 bytes a hash table container has in front of its scatter table (this function does not touch them)
struct BSTScatterTablePrefix
{
    void* unused000;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry> > Traits;
};

template <class K, class V, template <class, class> class T = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTablePrefix, public BSTScatterTableBase<typename T<K, V>::Traits>
{
    typedef BSTScatterTableBase<typename T<K, V>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::value_type value_type;
    typedef typename Base::ConstIterator ConstIterator;

    BSTHashMap(unsigned int auiSize) : Base(auiSize) {}

    ConstIterator begin() const { return Base::begin(); }
    ConstIterator end() const { return Base::end(); }
    unsigned int size() const { return Base::size(); }
};

class RangeFollowerInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class RangeLeaderInfo
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// The lock the game holds while it uses the two maps
struct BSReadWriteLock
{
    unsigned int owningThread;
    unsigned int readCount;
    unsigned int writeCount;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int unused000;
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSTHashMap<ActorHandle, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
typedef BSTHashMap<ActorHandle, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSReadWriteLock MapsLock;       // 0x4
    FollowerInfoMap FollowerInfo;   // 0x10
    LeaderInfoMap LeaderInfo;       // 0x40
};

// src: PC_PDB_2019 0x14001a710
void BGSRangeFormationsSingleton::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveVariableSizedValue(FollowerInfo.size());
    for (auto iter = FollowerInfo.begin(); iter != FollowerInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeFollowerInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }

    apSaveGameBuffer->SaveVariableSizedValue(LeaderInfo.size());
    for (auto iter = LeaderInfo.begin(); iter != LeaderInfo.end(); ++iter)
    {
        uint32_t handleValue = 0;
        RangeLeaderInfo* pInfo = nullptr;
        if (auto pEntry = iter.operator->())
        {
            handleValue = pEntry->key.handle.handle;
            pInfo = pEntry->value;
        }
        BSPointerHandle<Actor> handle;
        handle.handle.handle = handleValue;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);

        // Resolve the handle, write the actor's id and give the reference back
        Actor* pActor = actor._ptr;
        apSaveGameBuffer->SaveFormID(pActor, 0);
        if (pActor)
            pActor->Release();
        pInfo->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_14001a710

// @f4 0x14001ae50
// BGSRangeFormationsSingleton::Revert   bgsprocedurerange.cpp:2449
namespace f4m_14001ae50 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
void BSTScatterTableBase_KillTable(__int64, __int64, int);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void BGSRangeFormationsSingleton_Revert(__int64 a0)
{
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    unsigned int v1045;
    unsigned int v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    {
        __int64 v_lh0;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 56));
    v1008 = (__int64)((__int64)(a0));
    if (v1007 != (__int64)0) {
        v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 28));
        if (v1009 == (unsigned int)0) goto L14001aed2;
        v1010 = (__int64)(v1007 + (__int64)16);
        v1011 = (unsigned int)((unsigned int)0);
        do {
            v1009 = (unsigned int)(v1009 - (unsigned int)1);
            if ((__int64)*(__int64*)((char*)(v1010)) != v1011) {
                v1012 = (__int64)(*(__int64*)((char*)(v1010) - 8));
                if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                    v1013 = (__int64)((__int64)DAT_1438cce00);
                    v1014 = (__int64)((__int64)DAT_1438cc980);
                    MemoryManager_UpdateInitState((__int64)(v1014), (__int64)(v1013));
                }
                v1028 = (__int64)((__int64)DAT_1438cc980);
                v1029 = (unsigned int)((unsigned int)0);
                v1030 = (__int64)(v1012);
                MemoryManager_Deallocate((__int64)(v1028), (__int64)(v1030), (int)((int)(v1029)));
                *(__int64*)((char*)(v1010)) = (__int64)(v1011);
            }
            v1010 = (__int64)(v1010 + (__int64)24);
        } while (v1009 != (unsigned int)0);
        goto L14001aed2;
    }
    v1045 = (unsigned int)((unsigned int)0);
    *(int*)((char*)((__int64)(a0)) + 28) = (int)(v1045);
    L14001aed2:;
    v1046 = (unsigned int)(*(int*)((char*)(v1008) + 28));
    v1047 = (__int64)(v1008 + (__int64)72);
    v1048 = (__int64)((__int64)&v_lh0);
    v1049 = (unsigned int)((unsigned int)0);
    *(int*)((char*)(v1008) + 32) = (int)(v1046);
    *(int*)((char*)(v1008) + 36) = (int)(v1046);
    }
    BSTScatterTableBase_KillTable((__int64)(v1047), (__int64)(v1048), (int)((int)(v1049)));
    return;
}
}   // namespace f4m_14001ae50

// @f4 0x14001b0c0
// <lambda_86af4137fffb48eb2099e079b2f6e26f>::operator()   aiprocess.h:1380
namespace f4m_14001b0c0 {
void BSTArray_Add(void*);

int lambda_86af4137_op_call(void** self)
{
    BSTArray_Add(*self);
    return 1;
}
}   // namespace f4m_14001b0c0

// @f4 0x14001b0f0
// <lambda_78ddb68117edb6b5be588a7d21c1fe74>::operator()   aiprocess.h:1395
namespace f4m_14001b0f0 {
void BSTArray_Add_2(void*);

int lambda_78ddb681_op_call(void** self)
{
    BSTArray_Add_2(*self);
    return 1;
}
}   // namespace f4m_14001b0f0

// @f4 0x14001b790
// `anonymous namespace'::SetDesiredMoveModeAndPathingSpeed   bgsprocedurerange.cpp:283
namespace f4m_14001b790 {
extern float DAT_1436cc468;
extern float DAT_1436cc480;
extern float DAT_1436cc498;

extern "C" void AIProcess_SetActorsAnimation(void* sink, void* owner, uint32_t flags, uint32_t extra);

struct Owner300 {
    char pad[0x300];
    void* sink;
};

void SetDesiredMoveModeAndPathingSpeed_f(Owner300* self, float value)
{
    uint32_t flags = 0x41;
    if (value > DAT_1436cc468)
        flags = 0x81;
    else if (value > DAT_1436cc480)
        flags = 0x1001;
    else if (value > DAT_1436cc498)
        flags = 0x2001;

    void* sink = self->sink;
    if (sink)
        AIProcess_SetActorsAnimation(sink, self, flags, 0);
}
}   // namespace f4m_14001b790

// @f4 0x14001b8e0
// `anonymous namespace'::IsPlayerInDialogue   bgsprocedurerange.cpp:330
namespace f4m_14001b8e0 {
extern void* DAT_1458ceb30;
extern void* DAT_1458ceb28;
bool PlayerCamera_QCameraEquals(void*, int);

struct Obj {
    char pad[0x4c];
    char field4c;
};

bool IsPlayerInDialogue_f()
{
    Obj* p = (Obj*)DAT_1458ceb30;
    if (p->field4c != 0 || PlayerCamera_QCameraEquals(DAT_1458ceb28, 0xc))
        return true;
    return false;
}
}   // namespace f4m_14001b8e0

// @f4 0x14001b920
// `anonymous namespace'::FixPathingLocationZ   bgsprocedurerange.cpp:338
namespace f4m_14001b920 {
extern "C" bool BSPathingLocation_IsWaterLocation(void*, bool);
extern "C" bool BSPathingLocation_GetNavMeshZRange(void*, float*);

struct Vec3 {
    float x, y, z;
    void FixPathingLocationZ_f(float target, bool flag);
};

void Vec3::FixPathingLocationZ_f(float target, bool flag)
{
    Vec3 v = *this;
    if (BSPathingLocation_IsWaterLocation(this, true) || flag)
        v.z = target;
    else {
        float out;
        if (BSPathingLocation_GetNavMeshZRange(this, &out))
            v.z = out;
    }
    *this = v;
}
}   // namespace f4m_14001b920

// @f4 0x14001b9c0
// <lambda_544a6126265dafbe2921c1d1080fed71>::operator()   bgsprocedurerange.cpp:2128
namespace f4m_14001b9c0 {
struct R { char pad[4]; uint32_t d; };
extern "C" R* BGSRangeFormationsSingleton_QFollowerInfo(void*, int*);
extern void* DAT_1458ceb20;

int lambda_544a6126_op_call(void* self, int* a, int* b)
{
    int v;
    v = *a;
    R* r1 = BGSRangeFormationsSingleton_QFollowerInfo(DAT_1458ceb20, &v);
    v = *b;
    R* r2 = BGSRangeFormationsSingleton_QFollowerInfo(DAT_1458ceb20, &v);
    uint32_t d1 = r1 ? r1->d : 0xffffffffu;
    uint32_t d2 = r2 ? r2->d : 0xffffffffu;
    int r = 0;
    if (d1 > d2) {
        r = 1;
    } else {
        if (d2 > d1) r = -1;
    }
    return r;
}
}   // namespace f4m_14001b9c0

// @f4 0x14001ba50
// <lambda_544a6126265dafbe2921c1d1080fed71>::<helper_func_cdecl>   bgsprocedurerange.cpp:2143
namespace f4m_14001ba50 {
extern "C" int lambda_544a6126_op_call(void*, void*, void*);

int lambda_544a6126(int* self, int* a)
{
    int v1 = *a;
    int v2 = *self;
    return lambda_544a6126_op_call(0, &v2, &v1);
}
}   // namespace f4m_14001ba50

// @f4 0x14001bc00
// <lambda_295e000834a60130c0649fff0b6d6584>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14001bc00 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_295e0008_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14001bc00

// @f4 0x14001bc80
// <lambda_07d5c107cc953301aa17cb28afa84bec>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14001bc80 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_07d5c107_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14001bc80

// @f4 0x14001bd30
// <lambda_4ff0e85463b1090c8ff3848fcfef6214>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14001bd30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4ff0e854_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14001bd30

// @f4 0x14001bd80
// <lambda_4ff0e85463b1090c8ff3848fcfef6214>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14001bd80 {
struct AnimationSingleton;

// Singleton instance pointer for the animation entry database.
extern AnimationSingleton* DAT_1438ccfd0;

// Forces the given entry to load. // src: PDB 1.10.155
extern void BSResource_EntryDBBase_ForceLoadEntry_2(void* aDatabase, void* aEntry);

// State word of a resource entry. // src: PDB 1.10.155
struct EntryCtrl
{
    volatile unsigned int Value;
};

// BSResource::EntryBase layout up to the state word. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    EntryCtrl Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Entry database embedded in the animation singleton. // src: PDB 1.10.155
struct EntryDBBase
{
    char Opaque[1];
};

// Animation database singleton layout. // src: PDB 1.10.155
struct AnimationSingleton
{
    char Reserved[0x100];
    EntryDBBase Database;
};

// Lambda helper for BGSProcedureRange: force-loads entries still in a
// pending state, then reports success. // src: PDB 1.10.155
bool lambda_4ff0e854(const EntryHandle* aHandle)
{
    AnimationSingleton* instance = DAT_1438ccfd0;
    ResourceEntry* entry = aHandle->pEntry;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        void* db = &instance->Database;
        BSResource_EntryDBBase_ForceLoadEntry_2(db, entry);
        (void)entry->Ctrl.Value;
    }
    return true;
}
}   // namespace f4m_14001bd80

// @f4 0x14001be00
// <lambda_7036b973b8d3bb8661eb56b28bba76a4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14001be00 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_7036b973_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14001be00

// @f4 0x14001be20
// <lambda_7036b973b8d3bb8661eb56b28bba76a4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14001be20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_7036b973(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14001be20

// @f4 0x14001beb0
// <lambda_4f851cc7b5f5ec4e00b5a5c946d78568>::operator()   aiprocess.h:1441
namespace f4m_14001beb0 {
class TESForm;
class FormEntryArray;

struct FormEntry14001beb0 {
    TESForm* form;
};

struct FormTypeCollector14001beb0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14001beb0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14001beb0(FormTypeCollector14001beb0* collector, const FormEntry14001beb0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14001beb0

// @f4 0x14001bef0
// <lambda_ab1a202e38189c20b382b399613d5887>::operator()   aiprocess.h:1453
namespace f4m_14001bef0 {
extern "C" void BSTArray_Add_2(void*);

int lambda_ab1a202e_op_call(void** self)
{
    void* p = *self;
    void* q = *(void**)p;
    BSTArray_Add_2(q);
    return 1;
}
}   // namespace f4m_14001bef0

// @f4 0x14001bf30
// <lambda_fecbe0909fabaa6e5da9ca3ad2757b75>::operator()   aiprocess.h:1441
namespace f4m_14001bf30 {
struct Form_14001bf30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14001bf30
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_14001bf30** form);

struct Functor_14001bf30
{
    const uint8_t* formType;
    Collector_14001bf30** collector;

    uint32_t operator()(Form_14001bf30** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_fecbe090_op_call(Functor_14001bf30* self, Form_14001bf30** form)
{
    return (*self)(form);
}
}   // namespace f4m_14001bf30

// @f4 0x14001bfc0
// AddUnique<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_14001bfc0 {
extern int Find_f(void*, void*, int, void*);
extern void BSTArray_Add_3(void*, void*);

void AddUnique_f(void* p1, void* p2)
{
    uint64_t tmp;
    int r = Find_f(p1, p2, 0, &tmp);
    if (r == -1) {
        BSTArray_Add_3(p1, p2);
    }
}
}   // namespace f4m_14001bfc0

// @f4 0x14001c000
// ArrayPartitionRecursive<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,<lambda_544a6126265dafbe2921c1d1080fed71>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14001c000 {

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct RangeFollowerInfo
{
    float fExpiration;
    unsigned int iGroup;
};

extern void* DAT_1458ceb20;
RangeFollowerInfo* BGSRangeFormationsSingleton_QFollowerInfo(void*, const ActorHandle&);

struct FollowerGroupLess
{
    bool operator()(ActorHandle a, ActorHandle b) const
    {
        ActorHandle tmp = a;
        RangeFollowerInfo* infoA = BGSRangeFormationsSingleton_QFollowerInfo(DAT_1458ceb20, tmp);
        tmp = b;
        RangeFollowerInfo* infoB = BGSRangeFormationsSingleton_QFollowerInfo(DAT_1458ceb20, tmp);
        unsigned int ga = infoA ? infoA->iGroup : -1;
        unsigned int gb = infoB ? infoB->iGroup : -1;
        return ga > gb;
    }
};

template <class T>
inline void Swap(T& a, T& b)
{
    unsigned int ta = a.iBits, tb = b.iBits;
    b.iBits = ta;
    a.iBits = tb;
}

unsigned int ArrayPartitionRecursive_f(BSTArray<ActorHandle, BSTArrayHeapAllocator>& arArray, const FollowerGroupLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    const ActorHandle& pivot = ((ActorHandle*)arArray.data)[aiLowIndex];
    while (i < j)
    {
        while (i < j && arFunctor(((ActorHandle*)arArray.data)[j], pivot))
        {
            --j;
        }
        while (i < j)
        {
            if (arFunctor(((ActorHandle*)arArray.data)[i], pivot))
            {
                Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[i]);
                break;
            }
            ++i;
        }
    }
    Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[aiLowIndex]);
    return j;
}
}   // namespace f4m_14001c000

// @f4 0x14001c170
// ArrayQuickSortRecursive<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,<lambda_544a6126265dafbe2921c1d1080fed71>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_14001c170 {
// Sorts the items from first to last of an array with a comparison: partitions the range around a pivot and
// sorts both sides.


class Comparison;

// A BSTArray; a private stand-in until include/ has the BSTArray template.
class SortedArray
{
public:
    uint32_t ArrayPartitionRecursive_f(Comparison& compare, uint32_t first, uint32_t last);  // partitions, returns the pivot
    void ArrayQuickSortRecursive_f(Comparison& compare, uint32_t first, uint32_t last);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void SortedArray::ArrayQuickSortRecursive_f(Comparison& compare, uint32_t first, uint32_t last)
{
    if (first < last)
    {
        uint32_t pivot = ArrayPartitionRecursive_f(compare, first, last);
        if (pivot != 0)
            ArrayQuickSortRecursive_f(compare, first, pivot - 1);
        if (pivot < items.size - 1)
            ArrayQuickSortRecursive_f(compare, pivot + 1, last);
    }
}
}   // namespace f4m_14001c170

// @f4 0x14001c250
// BSCRC32::CRC<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bscrc32.h:107
namespace f4m_14001c250 {
extern "C" void BSCRC32_GenerateCRC_2(int*, int, int);

int BSCRC32_CRC(int* self, int a)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *self, a);
    return result;
}
}   // namespace f4m_14001c250

// @f4 0x14001c270
// BSCRC32::CRC<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bscrc32.h:88
namespace f4m_14001c270 {
extern "C" void BSCRC32_GenerateCRC_2(int*, int, int);

int BSCRC32_CRC_2(int* self, int a, int unused)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *self, a);
    return result;
}
}   // namespace f4m_14001c270

// @f4 0x14001c290
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles,NullEdgeTraversalFunctor>   bsnavmeshraycast.h:78
namespace f4m_14001c290 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int BSNavmesh_FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool BSNavmesh_ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE BSNavmesh_GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool BSNavmesh_GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool BSNavmeshMath_LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::BSNavmesh_GetMatchingEdge(edge, matchingEdge);
    }
};

// Lets the ray cross every edge.  src: modding community (Buffout 4 PDB)
struct NullEdgeTraversalFunctor {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE) { return true; }
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->BSNavmesh_FindExitEdge(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::BSNavmesh_GetEdgeType(current);
            BSFastNavmeshEdgeHandle next;
            if (!matchEdge(current, next)) {
                success = false;
                break;
            }
            success = canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->BSNavmesh_GetEdgeVertices(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::BSNavmeshMath_LineSegmentToLine2DIntersection(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->BSNavmesh_ComputeTriangleZForLocation(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, NullEdgeTraversalFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, NullEdgeTraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_14001c290

// @f4 0x14001c700
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BS   bstbtree.h:359
namespace f4m_14001c700 {
extern "C" void BSTBTreePolicy_ClearNode(void*, void*, void*, bool);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);

struct Node { char pad[0x40]; Node* next; };
struct S { uint32_t f0; char pad4[0xc]; Node* list; };

void BSTBTreePolicy_ClearEachImpl(S* self, void* a, bool flag)
{
    BSTBTreePolicy_ClearNode(self, (char*)self + 8, a, flag);
    if (flag && self->list) {
        Node* p = self->list;
        do {
            Node* old = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, old);
        } while (p);
    }
    self->f0 = 0;
}
}   // namespace f4m_14001c700

// @f4 0x14001c7c0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ClearNode<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObj   bstbtree.h:1145
namespace f4m_14001c7c0 {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);

struct P {
    char pad[0x40];
    char arr[0x28];
    uint32_t count;
};
struct M {
    char pad[4];
    uint32_t f4;
    char pad2[8];
    P* list;
};

void BSTBTreePolicy_ClearNode(M* self, P** slot, void* arg3, bool flag)
{
    P* p = *slot;
    if (p) {
        uint32_t n = p->count;
        if (n) {
            P** a = (P**)((char*)p + 0x40);
            char* q = (char*)p;
            do {
                BSTBTreePolicy_ClearNode(self, a, arg3, flag);
                BSFixedString_dtor(q);
                q += 0x10;
                a++;
            } while (--n);
            BSTBTreePolicy_ClearNode(self, a, arg3, flag);
        }
        if (flag) {
            BSTObjectArenaHeapAlloc_Deallocate(self, p);
            self->f4 -= 4;
        } else {
            *(P**)((char*)p + 0x40) = self->list;
            p->count = 0;
            self->list = p;
        }
    }
    *slot = 0;
}
}   // namespace f4m_14001c7c0

// @f4 0x14001c8a0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_53988c36a183fc66f0cb842d2b07498d> >   bstarray.h:614
namespace f4m_14001c8a0 {
extern "C" int lambda_53988c36_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_14001c8a0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_14001c8a0 {
    uint32_t* ptr;
    UInt32EndIter_14001c8a0(const UInt32Array_14001c8a0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_14001c8a0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: PC_PDB_2019 0x14001c8a0
void UInt32Array_14001c8a0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_14001c8a0(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_53988c36_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14001c8a0

// @f4 0x14001ca10
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:606
namespace f4m_14001ca10 {
struct ScatterTableEntry14001ca10
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry14001ca10* next;
};

struct ScatterTable14001ca10
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14001ca10* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14001ca10(ScatterTable14001ca10* table, ScatterTableEntry14001ca10* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14001ca10* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14001ca10* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14001ca10* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14001ca10

// @f4 0x14001cb30
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::ConstructItems<BGSProcedureRangeExecState::WaypointRecord const &>   bstarray.inl:1352
namespace f4m_14001cb30 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

class BGSProcedureRangeExecState {
public:
    struct WaypointRecord {
        float score, evaluationTime;
        BSNavmeshWaypoint waypoint;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x14001cb30
void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<const BGSProcedureRangeExecState::WaypointRecord&>(
    unsigned aiStartIndex, unsigned aiCount, const BGSProcedureRangeExecState::WaypointRecord& aP0)
{
    BGSProcedureRangeExecState::WaypointRecord* next = static_cast<BGSProcedureRangeExecState::WaypointRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSProcedureRangeExecState::WaypointRecord(aP0);
}
}   // namespace f4m_14001cb30

// @f4 0x14001ccf0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::ConstructItems<BSPathingNode const &>   bstarray.inl:1352
namespace f4m_14001ccf0 {
// A 0x48-byte element with an out-of-line copy constructor.
struct LargeElement {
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

void BSPathingNode_ctor(LargeElement* element, const LargeElement* source);

struct ElementArray {
    LargeElement* data;
};

// Copy-constructs count elements from source starting at index.
void BSTArray_ConstructItems(ElementArray* array, uint32_t index, uint32_t count, const LargeElement* source) {
    LargeElement* element = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        LargeElement* slot = &element[i];
        if (slot) {
            BSPathingNode_ctor(slot, source);
        }
    }
}
}   // namespace f4m_14001ccf0

// @f4 0x14001cd50
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14001cd50 {
struct WaypointRecordPoint
{
    WaypointRecordPoint& operator=(const WaypointRecordPoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BGSProcedureRangeExecState
{
public:
    struct WaypointRecord
    {
        uint32_t unk00;
        uint32_t unk04;
        WaypointRecordPoint kPoint;
        uint16_t unk14;
        uint32_t unk18;
    };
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

// src: PC_PDB_2019 0x14001cd50
template <>
template <>
bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>(BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BGSProcedureRangeExecState::WaypointRecord)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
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
}   // namespace f4m_14001cd50

// @f4 0x14001cef0
// Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTEventSink<MovementMessageUpdateRequestImmediate> *>,BSTArrayHeapAl   bstarrayalg.h:197
namespace f4m_14001cef0 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_2(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, uint32_t start, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14001cef0

// @f4 0x14001cf40
// Find<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate> *>   bstarrayalg.h:220
namespace f4m_14001cf40 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_3(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14001cf40

// @f4 0x14001cf90
// Find<BGSProcedureRangeExecState::WaypointRecord,ArrayEqualFunctor<BGSProcedureRangeExecState::WaypointRecord,BGSProcedureRangeExecState::WaypointRecord>,BSTArrayHeapAllocator,BGSProcedureRangeExecStat   bstarrayalg.h:197
namespace f4m_14001cf90 {
extern const float DAT_142c4b198;  // squared position tolerance

struct LocationPoint {
    float x, y, z;
    float DistanceSquared(const LocationPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

struct SearchLocation {
    LocationPoint point;
    unsigned short kind;
    unsigned int context;
};

struct ScoredLocation {
    float score, weight;
    SearchLocation position;
};

struct LocationEqual {
    bool operator()(const SearchLocation& lhs, const SearchLocation& rhs) const {
        if (lhs.kind == rhs.kind) {
            if (!(lhs.point.DistanceSquared(rhs.point) >= DAT_142c4b198))
                return true;
        }
        return false;
    }
};

struct LocationArray : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_f(const LocationArray* locations, const ScoredLocation& target,
                  unsigned start, const LocationEqual& equal) {
    int result = -1;
    for (unsigned i = start; i < locations->size && result == -1; ++i) {
        const ScoredLocation& entry = static_cast<const ScoredLocation*>(locations->data)[i];
        if (equal(entry.position, target.position))
            result = i;
    }
    return result;
}
}   // namespace f4m_14001cf90

// @f4 0x14001d1d0
// Find<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHeapAllo   bstarrayalg.h:197
namespace f4m_14001d1d0 {
// BSTArray<uint32_t> (public modding-community layout): heap allocator, then the element count.
struct IdArray
{
    struct Allocator
    {
        uint32_t* data;
        uint32_t capacity;
    };

    Allocator allocator;
    uint32_t size;
};

// Index of the first element equal to value at or after start, or -1.
int Find_4(const IdArray* array, const uint32_t* value, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i)
    {
        if (array->allocator.data[i] == *value)
            index = i;
    }
    return index;
}
}   // namespace f4m_14001d1d0

// @f4 0x14001d260
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:342
namespace f4m_14001d260 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14001d260

// @f4 0x14001d2d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:342
namespace f4m_14001d2d0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14001d2d0

// @f4 0x14001d340
// BGSProcedureBase::GetParam<BGSPackageDataInt,int>   bgsprocedure.h:192
namespace f4m_14001d340 {
struct Result {
    char pad[0x10];
    uint32_t val;
};
extern Result* BGSProcedureBase_ParameterArray_GetParam(void*, uint32_t, void*, uint32_t);

struct Self { char pad[8]; char a; };
struct Obj { char pad[0x10]; char b; };

uint32_t BGSProcedureBase_GetParam(Self* self, void** pp, uint32_t arg3, uint32_t def)
{
    Obj* obj = (Obj*)*pp;
    void* x = *(void**)((char*)obj + 0x10);
    Result* r = BGSProcedureBase_ParameterArray_GetParam((char*)self + 8, arg3, x, def);
    if (r)
        return r->val;
    return def;
}
}   // namespace f4m_14001d340

// @f4 0x14001d870
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entr   bstbtree.h:507
namespace f4m_14001d870 {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_InsertEntryAtRoot(S* self, void* a, void* b, void* c, bool d)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    BSTBTreePolicy_InsertEntry(self, &self->cur, a, b, c, d);
}
}   // namespace f4m_14001d870

// @f4 0x14001d910
// IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTEventSink<MovementMessageUpdateRequestImmediate> *>,BSTArrayH   bstarrayalg.h:305
namespace f4m_14001d910 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14001d910

// @f4 0x14001d970
// IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate> *>   bstarrayalg.h:310
namespace f4m_14001d970 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14001d970

// @f4 0x14001d9d0
// IsInArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,ArrayEqualFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,BSTArrayHea   bstarrayalg.h:305
namespace f4m_14001d9d0 {
struct SearchArray
{
    uint32_t* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t value;
};

bool IsInArray_3(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_14001d9d0

// @f4 0x14001da30
// IsInArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarrayalg.h:310
namespace f4m_14001da30 {
struct Arr {
    int* data;
    char pad[8];
    uint32_t size;
};

bool IsInArray_4(Arr* self, int* value)
{
    int n = (int)self->size;
    int found = -1;
    uint32_t i = 0;
    uint64_t idx = 0;
    if (n == 0)
        goto done;
    do {
        if (found != -1)
            break;
        if (self->data[idx] == *value)
            found = (int)i;
        ++i;
        ++idx;
    } while (i < (uint32_t)n);
done:
    return found != -1;
}
}   // namespace f4m_14001da30

// @f4 0x14001da90
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::IterateNode<<lambda_8070c6ed09f52be4e953113e631d0082> >   bstbtree.h:1018
namespace f4m_14001da90 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class SettingRef_14001da90;

class SettingTester_14001da90
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool Test(SettingRef_14001da90* apSetting);
};

struct SettingEntry_14001da90
{
    uint64_t key;
    SettingRef_14001da90* value;
};

struct SettingLambda_14001da90
{
    bool* pResult;
    SettingTester_14001da90* pTester;
};

struct SettingNode_14001da90
{
    SettingEntry_14001da90 entries[4];
    SettingNode_14001da90* children[5];
    uint32_t count;
};

// src: PC_PDB_2019 0x14001da90
BSContainer::ForEachResult BSTBTreePolicy_IterateNode(const SettingNode_14001da90* apNode, const SettingLambda_14001da90& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        SettingNode_14001da90* const* child = apNode->children;
        const SettingEntry_14001da90* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            if (entry->value)
                *arFunctor.pResult &= arFunctor.pTester->Test(entry->value);
            ++entry;
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14001da90

// @f4 0x14001db40
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::IterateNode<<lambda_b4f61d57904c0ffecd01dc78c216c0cd> >   bstbtree.h:1018
namespace f4m_14001db40 {
// Decides whether a key passes.
class KeyChecker {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual bool Check(void* key);
};

// Visits keys and keeps whether all of them passed the checker.
struct AllKeysPass {
    uint32_t operator()(void* key) const
    {
        *result &= checker->Check(key);
        return 1;
    }

    bool* result;
    KeyChecker* checker;
};

// A key with its value.
struct TreeEntry {
    void* key;
    void* value;
};

// A node of a search tree: up to three entries with a child before, between and after them.
struct TreeNode {
    uint32_t BSTBTreePolicy_IterateNode_2(AllKeysPass& visitor);

    uint64_t unk00;
    TreeEntry entries[3];
    uint64_t unk38;
    TreeNode* children[4];
    uint64_t unk60;
    uint32_t count;
};

// Visits every key of the subtree in order.  Returns 1 when the walk ran to the end, else the value that stopped it.
uint32_t TreeNode::BSTBTreePolicy_IterateNode_2(AllKeysPass& visitor)
{
    uint32_t remaining = count;
    if (remaining != 0) {
        TreeNode** child = children;
        TreeEntry* entry = entries;
        do {
            if (*child) {
                uint32_t result = (*child)->BSTBTreePolicy_IterateNode_2(visitor);
                if (result != 1) {
                    return result;
                }
            }
            if (entry->key) {
                visitor(entry->key);
            }
            ++entry;
            ++child;
        } while (--remaining != 0);
        return *child ? (*child)->BSTBTreePolicy_IterateNode_2(visitor) : 1;
    }
    return 1;
}
}   // namespace f4m_14001db40

// @f4 0x14001dbf0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:962
namespace f4m_14001dbf0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, int);

struct Elem {
    char pad[8];
    void* obj;
    void* ptr;
};
struct Self {
    uint32_t a;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* list;
};

static void log_release(void* p)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, 0);
}

void BSTScatterTableBase_KillTable_2(Self* self, void* unused, bool releaseList)
{
    Elem* e = self->list;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->ptr) {
                    log_release(e->obj);
                    e->ptr = nullptr;
                }
                ++e;
            } while (n);
        }
        if (releaseList) {
            log_release(self->list);
            self->count = 0;
            self->list = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace f4m_14001dbf0

// @f4 0x14001de00
// BGSLoadGameBuffer::LoadFormID<Actor>   bgsloadgamebuffer.h:123
namespace f4m_14001de00 {
extern bool BGSLoadGameBuffer_LoadFormID_2(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern char DAT_1436cc750;
extern char DAT_1436cb140;

bool BGSLoadGameBuffer_LoadFormID_3(void* self, void** out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID_2(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    void* casted = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cc750, 0);
    *out = casted;
    return ok;
}
}   // namespace f4m_14001de00

// @f4 0x14001de60
// BGSLoadGameBuffer::LoadFormID<Actor,BSUntypedPointerHandle<21,5> >   bgsloadgamebuffer.h:136
namespace f4m_14001de60 {
extern bool BGSLoadGameBuffer_LoadFormID_2(void*, uint32_t*);
extern void* TESForm_GetFormByNumericID(uint32_t);
extern void BSPointerHandleManagerInterface_CreateHandle(uint32_t*, void*);
extern char DAT_1436cc750;
extern char DAT_1436cb140;
extern uint32_t BSUntypedPointerHandle_hNull;

struct A {
    char pad[0x28];
    uint32_t flags;
};

bool BGSLoadGameBuffer_LoadFormID(void* self, uint32_t* out)
{
    uint32_t x = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID_2(self, &x);
    void* p = TESForm_GetFormByNumericID(x);
    A* actor = (A*)__RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cc750, 0);
    uint32_t result;
    if (actor && (actor->flags & 0x3ff) == 0) {
        result = BSUntypedPointerHandle_hNull;
    } else {
        uint32_t tmp;
        BSPointerHandleManagerInterface_CreateHandle(&tmp, actor);
        result = tmp;
    }
    *out = result;
    return ok;
}
}   // namespace f4m_14001de60

// @f4 0x14001df00
// QuickSort<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,<lambda_544a6126265dafbe2921c1d1080fed71>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_14001df00 {
struct SortEntry;
struct SortOrder;

struct EntryArray
{
    SortEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t size;

    void QuickSort_f(const SortOrder& order);
};

uint32_t ArrayPartitionRecursive_f(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(EntryArray* array, const SortOrder& order, uint32_t first, uint32_t last);

void EntryArray::QuickSort_f(const SortOrder& order)
{
    if (size <= 1)
        return;

    const uint32_t last = size - 1;
    if (last == 0)
        return;

    const uint32_t pivot = ArrayPartitionRecursive_f(this, order, 0, last);
    if (pivot != 0)
        ArrayQuickSortRecursive_f(this, order, 0, pivot - 1);
    if (pivot < size - 1)
        ArrayQuickSortRecursive_f(this, order, pivot + 1, last);
}
}   // namespace f4m_14001df00

// @f4 0x14001dfa0
// BSPathingStreamRead::Read<BSPathingLocation>   bspathingstream.h:122
namespace f4m_14001dfa0 {
void BSPathingLocation_Read(void* object, void* source);

bool BSPathingStreamRead_Read(void* first, void* second)
{
    BSPathingLocation_Read(second, first);
    return true;
}
}   // namespace f4m_14001dfa0

// @f4 0x14001dfc0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::RemoveEntry<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTO   bstbtree.h:666
namespace f4m_14001dfc0 {
extern "C" bool BSTBTreePolicy_RemoveEntry(void* self, void* node, uint32_t* changed,
                             void* key, void* context);

// src: target disassembly
bool RemoveEntry(void* self, void** link, void* key, void* context)
{
    void* node = *link;
    uint32_t changed = 0;
    bool removed = BSTBTreePolicy_RemoveEntry(self, node, &changed, key, context);

    if (changed != 0) {
        uint8_t* nodeBytes = static_cast<uint8_t*>(node);
        uint32_t& count = *reinterpret_cast<uint32_t*>(nodeBytes + 0x68);
        if (count == 0) {
            void*& next = *reinterpret_cast<void**>(nodeBytes + 0x40);
            if (next) {
                *link = next;
                void*& freeHead =
                    *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x10);
                next = freeHead;
                count = 0;
                freeHead = node;
            }
        }
    }

    *static_cast<uint32_t*>(self) -= removed;
    return removed;
}
}   // namespace f4m_14001dfc0

// @f4 0x14001e040
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::RemoveEntry<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTO   bstbtree.h:695
namespace f4m_14001e040 {
struct NameTree;

struct InternedName
{
    const void* entry;
};

struct NameRecord
{
    InternedName name;
    void* value;
};

struct NameNode
{
    NameRecord records[4];
    NameNode* children[5];
    uint32_t count;
};

const char* BSFixedString_QString(const InternedName* name);
void BSFixedString_dtor(InternedName* name);
void BSTBTreePolicy_ShiftLeft(NameNode* node, uint32_t index, uint32_t newCount);
void BSTBTreePolicy_RemoveEntryFromNonLeaf(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);
void BSTBTreePolicy_HandleUnderflow(NameTree* tree, NameNode* node, NameNode* child, uint32_t* needsRebalance, uint32_t index);

bool BSTBTreePolicy_RemoveEntry(NameTree* tree, NameNode* node, uint32_t* needsRebalance,
                  const InternedName* name, void* removalContext)
{
    uint32_t count = node->count;
    uint32_t lower = 0;
    uint32_t upper = count;
    // Find the first record whose interned text address is at or above the target.
    while (lower < upper)
    {
        uint32_t midpoint = (upper + lower) / 2;
        const char* target = BSFixedString_QString(name);
        if (target <= BSFixedString_QString(&node->records[midpoint].name))
            upper = midpoint;
        else
            lower = midpoint + 1;
    }

    NameNode* child = node->children[upper];
    if (upper < count && node->records[upper].name.entry == name->entry)
    {
        BSFixedString_dtor(&node->records[upper].name);
        if (!child)
        {
            --count;
            BSTBTreePolicy_ShiftLeft(node, upper, count);
            node->count = count;
            *needsRebalance = count < 2;
        }
        else
        {
            BSTBTreePolicy_RemoveEntryFromNonLeaf(tree, node, child, needsRebalance, upper);
            if (*needsRebalance)
                BSTBTreePolicy_HandleUnderflow(tree, node, child, needsRebalance, upper);
        }
        return true;
    }

    if (child)
    {
        bool removed = BSTBTreePolicy_RemoveEntry(tree, child, needsRebalance, name, removalContext);
        if (*needsRebalance)
            BSTBTreePolicy_HandleUnderflow(tree, node, child, needsRebalance, upper);
        return removed;
    }
    return false;
}
}   // namespace f4m_14001e040

// @f4 0x14001e1d0
// BGSSaveGameBuffer::SaveFormID<Actor,BSUntypedPointerHandle<21,5> >   bgssavegamebuffer.h:139
namespace f4m_14001e1d0 {
// addr: 0x140c5e2b0
// src: reasoned (BGSSaveGameBuffer::SaveFormID for a Hazard handle; BSHandleRefObject refcount)

struct BSHandleRefObject_140c5e2b0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;                          // 0x08
};

struct Hazard_140c5e2b0 {
    char pad00[0x20];
    BSHandleRefObject_140c5e2b0 handleRefObject; // 0x20
};

struct BGSSaveGameBuffer_140c5e2b0;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, Hazard_140c5e2b0** smartPointer) throw();
void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer_140c5e2b0* buffer, const Hazard_140c5e2b0* form, uint32_t flags) throw();

void BGSSaveGameBuffer_SaveFormID_2(BGSSaveGameBuffer_140c5e2b0* buffer, uint32_t* handle, uint32_t flags)
{
    Hazard_140c5e2b0* hazard = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &hazard);
    BGSSaveGameBuffer_SaveFormID(buffer, hazard, flags);
    if (hazard)
    {
        BSHandleRefObject_140c5e2b0* ref = &hazard->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14001e1d0

// @f4 0x14001e240
// BGSSaveGameBuffer::SaveSimpleData<int>   bgssavegamebuffer.h:147
namespace f4m_14001e240 {
// A growable byte buffer: makes room for one more 32-bit word and stores it.
// src: reasoned name (byte buffer writer)

struct ByteBuffer {
    void* vtable;        // 0x00
    char* data;          // 0x08
    uint32_t size;       // 0x10
    uint32_t position;   // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t newSize);

void BGSSaveGameBuffer_SaveSimpleData(ByteBuffer* buffer, uint32_t value)
{
    uint32_t newPosition = buffer->position + 4;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->position) = value;
    buffer->position = newPosition;
}
}   // namespace f4m_14001e240

// @f4 0x14001e290
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::Search<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObject   bstbtree.h:966
namespace f4m_14001e290 {
// A key that compares by the value BSFixedString_QString reads from it.
struct MapKey
{
	unsigned long long m_handle;

	unsigned long long BSFixedString_QString() const;
};

struct MapEntry
{
	MapKey m_key;
	void* m_value;
};

// B-tree node: up to four sorted entries, five children, the entry count.
struct MapNode
{
	MapEntry m_entries[4];
	MapNode* m_children[5];
	unsigned int m_count;

	bool BSTBTreePolicy_Search(const MapKey& a_key, void**& a_result);
};

bool MapNode::BSTBTreePolicy_Search(const MapKey& a_key, void**& a_result)
{
	MapNode* node = this;
	do
	{
		unsigned int count = node->m_count;
		unsigned int low = 0;
		unsigned int high = count;
		while (low < high)
		{
			unsigned int mid = (high + low) >> 1;
			unsigned long long key = a_key.BSFixedString_QString();
			if (key <= node->m_entries[mid].m_key.BSFixedString_QString())
				high = mid;
			else
				low = mid + 1;
		}
		if (high < count && node->m_entries[high].m_key.m_handle == a_key.m_handle)
		{
			*a_result = node->m_entries[high].m_value;
			return true;
		}
		node = node->m_children[high];
	} while (node);
	return false;
}
}   // namespace f4m_14001e290

// @f4 0x14001e370
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:438
namespace f4m_14001e370 {
struct ScatterEntry_14001e370 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_14001e370* next;

    ScatterEntry_14001e370(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_14001e370* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14001e370;
extern ScatterEntry_14001e370* BSTScatterTableKernel_GetNewEntry(ScatterTable_14001e370* table, ScatterEntry_14001e370* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14001e370 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14001e370* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_14001e370* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_14001e370::InsertEntry(ScatterEntry_14001e370* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14001e370* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14001e370(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14001e370* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14001e370* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_14001e370* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14001e370(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14001e370), entry, sizeof(ScatterEntry_14001e370));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14001e370(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14001e370

// @f4 0x14001e4e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:438
namespace f4m_14001e4e0 {
struct ScatterEntry_14001e4e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_14001e4e0* next;

    ScatterEntry_14001e4e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_14001e4e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14001e4e0;
extern ScatterEntry_14001e4e0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14001e4e0* table, ScatterEntry_14001e4e0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14001e4e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14001e4e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_14001e4e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_14001e4e0::InsertEntry(ScatterEntry_14001e4e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14001e4e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14001e4e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14001e4e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14001e4e0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_14001e4e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14001e4e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14001e4e0), entry, sizeof(ScatterEntry_14001e4e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14001e4e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14001e4e0

// @f4 0x14001e650
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObj   bstbtree.h:251
namespace f4m_14001e650 {
extern "C" void BSTBTreePolicy_InsertEntryAtRoot(void*, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl(void* a, void* b, void* c, void* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_14001e650

// @f4 0x14001e670
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1058
namespace f4m_14001e670 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_14001e670

// @f4 0x14001e700
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1058
namespace f4m_14001e700 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_14001e700

// @f4 0x14001e7b0
// BSPathingStreamWrite::Write<BSPathingLocation>   bspathingstream.h:215
namespace f4m_14001e7b0 {
extern "C" void BSPathingLocation_Write(void*, void*);

bool BSPathingStreamWrite_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace f4m_14001e7b0

// @f4 0x14001e880
// AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >   bstcreatefactory.h:124
namespace f4m_14001e880 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b130;
// vtable of AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b150;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedureRange, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b130;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c4b150;
    return creator;
}
}   // namespace f4m_14001e880

// @f4 0x14001e8d0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCrea   bstfactory.h:205
namespace f4m_14001e8d0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const DAT_142c4b130;

class BSFixedString;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl_3(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): registers the creator under its key with the IProcedure factory manager.
const void** AutoRegisterFactory_BGSProcedureRange(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c4b130;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_3(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_14001e8d0

// @f4 0x14001e930
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>
namespace f4m_14001e930 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_14001e930 {
    ParamArray_14001e930()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray_14001e930();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_14001e930 {
    ParamList_14001e930() { flag = false; }

    ParamArray_14001e930 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_14001e930  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::BGSProcedureTyped();
}   // namespace f4m_14001e930

// @f4 0x14001e990
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>   bsautolock.h:99
namespace f4m_14001e990 {
extern "C" void BSReadWriteLock_LockForRead(void*);

struct S990 {
    void* ptr;
};

S990* BSAutoLock_ctor(S990* self, void* p)
{
    self->ptr = p;
    BSReadWriteLock_LockForRead(p);
    return self;
}
}   // namespace f4m_14001e990

// @f4 0x14001e9b0
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_14001e9b0 {
extern "C" void BSSpinLock_Lock(void*, int);

struct S9b0 {
    void* ptr;
};

S9b0* BSAutoLock_ctor_2(S9b0* self, void* p)
{
    self->ptr = p;
    BSSpinLock_Lock(p, 0);
    return self;
}
}   // namespace f4m_14001e9b0

// @f4 0x14001ea30
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >   bspointerhandlesmartpointer.h:69
namespace f4m_14001ea30 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);

struct Sea30 {
    void* ptr;
};

Sea30* BSPointerHandleSmartPointer_ctor(Sea30* self, void* p)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(p, self);
    return self;
}
}   // namespace f4m_14001ea30

// @f4 0x14001ea60
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >   bspointerhandlesmartpointer.h:79
namespace f4m_14001ea60 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);

struct Sea60 {
    void* ptr;
};

Sea60* BSPointerHandleSmartPointer_ctor_2(Sea60* self, void* p)
{
    self->ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(p, self);
    return self;
}
}   // namespace f4m_14001ea60

// @f4 0x14001eac0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_14001eac0 {
class BSTArrayHeapAllocator;

class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
        virtual ~IAllocatorFunctor() throw() {}
    };
};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

struct OuterEac0 {
    char pad[0x10];
    char array[0x30];
};

OuterEac0* BSTArray_ctor(OuterEac0* self, uint32_t arg)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(self->array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(self->array, &functor, arg, 0x1c);
    return self;
}
}   // namespace f4m_14001eac0

// @f4 0x14001eb20
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14001eb20 {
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
}   // namespace f4m_14001eb20

// @f4 0x14001eb40
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14001eb40 {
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
}   // namespace f4m_14001eb40

// @f4 0x14001ec00
// BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,   bstbtree.h:1214
namespace f4m_14001ec00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTBTree_ctor();
};

// BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTree<BSFixedString,Setting * __ptr64,SettingCo in the 2019 PC symbols; placeholder name kept (template: BSTBTree<BSFixedString,Setting * __ptr64,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::)
RecordQueue* RecordQueue::BSTBTree_ctor()
{
    storage.Initialize();
    return this;
}
}   // namespace f4m_14001ec00

// @f4 0x14001ec60
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHe   bstbtree.h:227
namespace f4m_14001ec60 {
struct ResultEc60 {
    char pad40[0x40];
    void* f40;
    char pad48[0x20];
    uint32_t f68;
};

struct OuterEc60 {
    uint32_t f0;
    uint32_t f4;
    uint64_t f8;
    uint64_t f10;
};

extern "C" ResultEc60* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);

OuterEc60* BSTBTreePolicy_ctor(OuterEc60* self)
{
    uint64_t zero = 0;
    self->f0 = (uint32_t)zero;
    self->f8 = zero;
    self->f10 = zero;
    self->f4 = 4;
    ResultEc60* r = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
    r->f68 = (uint32_t)zero;
    r->f40 = (void*)zero;
    self->f8 = (uint64_t)r;
    return self;
}
}   // namespace f4m_14001ec60

// @f4 0x14001ecd0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,Setting *,BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0> > >::BSTHashMapBase<BSTHashMapTraits<   bsthashmap.h:153
namespace f4m_14001ecd0 {
struct StorageBlock
{
    uint8_t records[0x40];
    void* activeRecord;
    uint8_t entryData[0x20];
    uint32_t activeCount;
    uint8_t trailingData[0x14];
};

struct RecordStorage;
StorageBlock* BSTObjectArenaHeapAlloc_Allocate(RecordStorage* storage, uint32_t bytes);

struct RecordStorage
{
    uint32_t size;
    uint32_t capacity;
    StorageBlock* block;
    uint64_t readPosition;

    void Initialize()
    {
        capacity = 4;
        size = 0;
        block = 0;
        readPosition = 0;

        StorageBlock* buffer = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(StorageBlock));
        buffer->activeCount = 0;
        buffer->activeRecord = 0;
        block = buffer;
    }
};

struct RecordQueue
{
    void* dispatch;
    RecordStorage storage;

    RecordQueue* BSTHashMapBase_ctor();
};

RecordQueue* RecordQueue::BSTHashMapBase_ctor()
{
    storage.Initialize();
    return this;
}
}   // namespace f4m_14001ecd0

// @f4 0x14001ed30
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapA   bstobjectarena.h:145
namespace f4m_14001ed30 {
struct Node;

struct NodeList
{
    uint8_t unknown000[0x8];
    Node* headNode;
    Node** headLink;
    void* tailNode;
    void* owner;
    void* allocator;
    void* storage;
    uint32_t count;
};

void BSTObjectArenaScrapAllocBase_ctor(NodeList* object);

NodeList* BSTObjectArena_ctor(NodeList* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->tailNode = 0;
    object->owner = 0;
    object->headNode = 0;
    object->headLink = &object->headNode;
    object->allocator = 0;
    object->storage = 0;
    object->count = 0;
    return object;
}
}   // namespace f4m_14001ed30

// @f4 0x14001ef00
// SettingCollectionMap<Setting>::SettingCollectionMap<Setting>   setting.h:547
namespace f4m_14001ef00 {
// vftable of SettingCollectionMap<Setting>  src: RTTI
// (??_7?$SettingCollectionMap@VSetting@@@@6B@)
extern char DAT_142c4a858[];

// The 0x80-byte table the map constructor allocates and then clears.
struct AllocResult {
    char pad00[0x40];
    uint64_t field40;
    char pad48[0x20];
    uint32_t field68;
    char pad6c[0x14];
};

// The map embedded in the collection at offset 0x120.
struct SubMap {
    uint32_t count;
    uint32_t capacity;
    void* entries;
    void* allocator;
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void* obj, uint32_t size);

struct Obj {
    char pad0[8];
    bool flag8;
    char pad09[0x107];
    void* field110;
    char pad118[8];
    SubMap map;
};

// Constructs a SettingCollectionMap<Setting>: installs its vftable, clears its
// fields, and allocates and links an empty table into the embedded map.
// src: RTTI (vftable of SettingCollectionMap<Setting>)
void* SettingCollectionMapCtor(Obj* self) {
    self->field110 = nullptr;
    self->flag8 = false;
    ((void**)self)[0] = DAT_142c4a858;
    SubMap* map = &self->map;
    map->count = 0;
    map->capacity = 4;
    map->entries = nullptr;
    map->allocator = nullptr;
    AllocResult* result = (AllocResult*)BSTObjectArenaHeapAlloc_Allocate(map, 0x80);
    result->field68 = 0;
    result->field40 = 0;
    map->entries = result;
    return self;
}
}   // namespace f4m_14001ef00

// @f4 0x14001ef70
// SettingT<GameSettingCollection>::SettingT<GameSettingCollection>   setting.h:1004
namespace f4m_14001ef70 {
class GameSettingCollection;

// Interface of the global settings collection: slot 1 takes a setting that registers itself.
class SettingRegistry {
public:
    virtual void Slot0() = 0;
    virtual void Register(void* setting) = 0;
};

extern SettingRegistry* SettingT_pCollection;
extern __declspec(thread) uint32_t etMemContextS;
void SettingT_InitCollection(void);

// src: RTTI (vtable symbol ??_7?$SettingT@VGameSettingCollection@@@@6B@)
template <class T>
class SettingT {
public:
    SettingT(const char* settingName, int32_t settingType);
    virtual void Refresh();

    int32_t type;
    const char* name;
};

template <class T>
SettingT<T>::SettingT(const char* settingName, int32_t settingType)
{
    name = settingName;
    type = settingType;

    // Raise the thread-local marker while the setting joins the collection, then restore the previous value.
    uint32_t previous = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(this);
    etMemContextS = previous;
}

template SettingT<GameSettingCollection>::SettingT(const char*, int32_t);
}   // namespace f4m_14001ef70

// @f4 0x14001eff0
// SettingT<GameSettingCollection>::SettingT<GameSettingCollection>   setting.h:1010
namespace f4m_14001eff0 {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char DAT_142c4a918[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection;
extern "C" void SettingT_InitCollection();
struct S { char pad[0x10]; };

S* SettingT_ctor(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = DAT_142c4a918;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    Global* g = SettingT_pCollection;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace f4m_14001eff0

// @f4 0x14001f070
// SettingT<INISettingCollection>::SettingT<INISettingCollection>   setting.h:1010
namespace f4m_14001f070 {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char DAT_142c4a930[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection_2;
extern "C" void SettingT_InitCollection_2();
struct S { char pad[0x10]; };

S* SettingT_ctor_2(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = DAT_142c4a930;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    Global* g = SettingT_pCollection_2;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace f4m_14001f070

// @f4 0x14001f0f0
// SettingT<INISettingCollection>::SettingT<INISettingCollection>   setting.h:1016
namespace f4m_14001f0f0 {
// src: RTTI ??_7?$SettingT@VINISettingCollection@@@@6B@
extern char DAT_142c4a930[];
extern __declspec(thread) uint32_t etMemContextS;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection_2;
extern "C" void SettingT_InitCollection_2();
struct S { char pad[0x10]; };

S* SettingT_ctor_3(S* self, void* arg, uint8_t val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(uint32_t*)((char*)self + 8) = 0;
    *(uint8_t*)((char*)self + 8) = val;
    void* vt = DAT_142c4a930;
    *(void**)self = vt;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    Global* g = SettingT_pCollection_2;
    g->vtable->fn(g, self);
    etMemContextS = saved;
    return self;
}
}   // namespace f4m_14001f0f0

// @f4 0x14001f380
// BSTObjectArenaScrapAlloc::BSTObjectArenaScrapAlloc   bstobjectarena.h:617
namespace f4m_14001f380 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

void* BSTObjectArenaScrapAlloc_ctor(void* first)
{
    BSTObjectArenaScrapAllocBase_ctor(first);
    return first;
}
}   // namespace f4m_14001f380

// @f4 0x14001f3a0
// hknpCollisionResult::BodyInfo::BodyInfo
namespace f4m_14001f3a0 {
// Hands the object pointer straight back.
void* hknpCollisionResult_BodyInfo_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001f3a0

// @f4 0x14001f3b0
// CFilter::CFilter   bhkcollisionfilter.h:86
namespace f4m_14001f3b0 {
// CFilter_ctor: set dword field to value, return self (fluent setter).
// src: reasoned â€” store then return-this shape.
int* CFilter_ctor(int* self, int v) { *self = v; return self; }
}   // namespace f4m_14001f3b0

// @f4 0x14001f3c0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:851
namespace f4m_14001f3c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14001f3c0

// @f4 0x14001f3d0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:851
namespace f4m_14001f3d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_2(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14001f3d0

// @f4 0x14001f3e0
// SettingCollectionMap<Setting>::Entry::Entry   setting.h:603
namespace f4m_14001f3e0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void BSFixedString_ctor_2(Object* object, Source* source);

Object* SettingCollectionMap_Entry_ctor(Object* object, Source* source)
{
    BSFixedString_ctor_2(object, source);
    object->unknown008 = source->unknown008;
    return object;
}
}   // namespace f4m_14001f3e0

// @f4 0x14001f410
// SettingCollectionMap<Setting>::Entry::Entry   setting.h:595
namespace f4m_14001f410 {
extern "C" void BSFixedString_ctor_3(void*);
struct S { char pad[8]; void* f8; };
S* SettingCollectionMap_Entry_ctor_2(S* self)
{
    BSFixedString_ctor_3(self);
    self->f8 = nullptr;
    return self;
}
}   // namespace f4m_14001f410

// @f4 0x14001f430
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::EntryAccum   bstbtree.h:135
namespace f4m_14001f430 {
extern "C" void BSFixedString_ctor_3(void*);
struct S { char pad[8]; void* f8; void* f10; };
S* BSTBTreePolicy_EntryAccum_ctor(S* self)
{
    BSFixedString_ctor_3(self);
    self->f8 = nullptr;
    self->f10 = nullptr;
    return self;
}
}   // namespace f4m_14001f430

// @f4 0x14001f480
// GameSettingCollection::GameSettingCollection   xgamesetting.h:50
namespace f4m_14001f480 {
extern "C" {
uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* allocator, uint32_t size);
extern uint8_t DAT_142c4a858;
extern uint8_t DAT_142c4a8b8;
}

uint8_t* GameSettingCollection_ctor(uint8_t* self)
{
    const uint64_t zero = 0;
    uint8_t* allocator = self + 0x120;

    *reinterpret_cast<uint64_t*>(self + 0x110) = zero;
    self[8] = static_cast<uint8_t>(zero);
    *reinterpret_cast<const void**>(self) = &DAT_142c4a858;

    *reinterpret_cast<uint32_t*>(allocator) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint32_t*>(allocator + 4) = 4;
    *reinterpret_cast<uint64_t*>(allocator + 8) = zero;
    *reinterpret_cast<uint64_t*>(allocator + 0x10) = zero;

    uint8_t* block = BSTObjectArenaHeapAlloc_Allocate(allocator, 0x80);
    *reinterpret_cast<uint32_t*>(block + 0x68) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint64_t*>(block + 0x40) = zero;
    *reinterpret_cast<uint8_t**>(allocator + 8) = block;

    *reinterpret_cast<const void**>(self) = &DAT_142c4a8b8;
    return self;
}
}   // namespace f4m_14001f480

// @f4 0x14001f680
// RangeLeaderInfo::RangeLeaderInfo
namespace f4m_14001f680 {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A best value (starts at the lowest float) and an array.  src: reasoned name
struct Tracker {
    float best;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : best(-3.402823466e+38f)
{
}
}   // namespace f4m_14001f680

// @f4 0x14001f760
// bhkPickData::bhkPickData   bhkworld.h:685
namespace f4m_14001f760 {
struct bhkPickData;

struct bhkPickData
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x37];
    int m50; // +0x50
    uint8_t pad54[0xc];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
    unsigned short m8c; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int m90; // +0x90
    int m94; // +0x94
    void* m98; // +0x98
    int ma0; // +0xa0
    unsigned short ma4; // +0xa4
    uint8_t pada6[0x2];
    unsigned int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* CustomCollideLayers; // +0xc8
    void* pnpCollector; // +0xd0
    int md8; // +0xd8
    uint8_t mdc;
    uint8_t mdc_hi; // +0xdc
    unsigned char mde; // +0xde
    bhkPickData();
};



bhkPickData::bhkPickData()
{
    this->m8 = 0xffff;
    this->mc = 0;
    this->m10 = 0;
    this->m0 = 0;
    this->m18 = 0;
    this->m50 = 0;
    (&this->m60)[0] = _mm_setzero_ps();
    this->m70 = _mm_setzero_ps();
    this->mb8 = 0;
    this->m80 = 0x7f7fffee;
    this->m88 = 0x7fffffff;
    this->m90 = 0xffffffff;
    (&this->m8c)[0] = 0xffff;
    this->m94 = 0;
    this->m98 = 0;
    this->ma0 = 0x7fffffff;
    this->ma8 = 0xffffffff;
    (&this->ma4)[0] = 0xffff;
    this->mac = 0;
    this->mb0 = 0;
    (&this->mc0)[0] = 0;
    this->CustomCollideLayers = 0;
    this->pnpCollector = 0;
    this->md8 = 3;
    this->mdc = 0x1; this->mdc_hi = 0x1;
    this->mde = 0;
}
}   // namespace f4m_14001f760

// @f4 0x14001f820
// hkBaseObject::hkBaseObject   hkbaseobject.h:43
namespace f4m_14001f820 {
struct hkBaseObject
{
    virtual void unknown000();
};

hkBaseObject hkBaseObject_ctor()
{
    return hkBaseObject();
}
}   // namespace f4m_14001f820

// @f4 0x14001f830
// hkBool::hkBool   hkbasetypes.h:611
namespace f4m_14001f830 {
// Hands the object pointer straight back.
void* hkBool_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001f830

// @f4 0x14001f840
// hkSimdFloat32::hkSimdFloat32   hksimdfloat32.h:89
namespace f4m_14001f840 {
// Hands the object pointer straight back.
void* hkSimdFloat32_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001f840

// @f4 0x14001f850
// hkVector4f::hkVector4f   hkssevector4.inl:32
namespace f4m_14001f850 {
// Copy assignment of a 16-byte aligned four-float vector.

struct Vector4_14001f850
{
	Vector4_14001f850& operator=(const Vector4_14001f850& a_rhs);

	__m128 quad;  // 00
};

// src: reasoned name (copy assignment of one aligned vector register)
Vector4_14001f850& Vector4_14001f850::operator=(const Vector4_14001f850& a_rhs)
{
	quad = a_rhs.quad;
	return *this;
}
}   // namespace f4m_14001f850

// @f4 0x14001f860
// hkVector4f::hkVector4f   hkvector4f.h:109
namespace f4m_14001f860 {
// Hands the object pointer straight back.
void* hkVector4f_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001f860

// @f4 0x14001f870
// hkcdRay::hkcdRay
namespace f4m_14001f870 {
// Hands the object pointer straight back.
void* hkcdRay_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001f870

// @f4 0x14001f880
// hknpBodyId::hknpBodyId   hknpbodyid.h:40
namespace f4m_14001f880 {
// A 32-bit value wrapper.
struct Value14001f880 {
    uint32_t value;

    Value14001f880& hknpBodyId_ctor(const Value14001f880& other);
};

// Copies the value from another wrapper and returns this one.
Value14001f880& Value14001f880::hknpBodyId_ctor(const Value14001f880& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14001f880

// @f4 0x14001f890
// hknpBodyId::hknpBodyId   hknpbodyid.h:29
namespace f4m_14001f890 {
// Hands the object pointer straight back.
void* hknpBodyId_ctor_2(void* object)
{
    return object;
}
}   // namespace f4m_14001f890

// @f4 0x14001f8a0
// hknpClosestHitCollector::hknpClosestHitCollector   hknpclosesthitcollector.inl:11
namespace f4m_14001f8a0 {
struct hknpClosestHitCollector;

struct hknpClosestHitCollector
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    volatile unsigned char m80; // +0x80
    hknpClosestHitCollector();
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];

hknpClosestHitCollector::hknpClosestHitCollector()
{
    this->m0 = DAT_142c4a7d8;
    this->m8 = 0;
    this->m10 = DAT_143828670;
    this->m0 = DAT_142c4a818;
    this->m78 = 0;
    (&this->m40)[0] = 0x7f7fffee;
    this->m20 = _mm_setzero_ps();
    this->m30 = _mm_setzero_ps();
    this->m48 = 0x7fffffff;
    this->m50 = 0xffffffff;
    (&this->m4c)[0] = 0xffff;
    this->m54 = 0;
    this->m60 = 0x7fffffff;
    this->m58 = 0;
    this->m60 = 0x7fffffff;
    (&this->m68)[0] = 0xffffffff;
    this->m64 = 0xffff;
    this->m6c = 0;
    this->m70 = 0;
    this->m10 = DAT_143828670;
    (&this->m78)[0] = 0;
    this->m20 = _mm_setzero_ps();
    (&this->m40)[0] = 0x7f7fffee;
    (&this->m30)[0] = _mm_setzero_ps();
    this->m48 = 0x7fffffff;
    this->m50 = 0xffffffff;
    (&this->m4c)[0] = 0xffff;
    this->m54 = 0;
    this->m58 = 0;
    (&this->m60)[0] = 0x7fffffff;
    (&this->m68)[0] = 0xffffffff;
    this->m64 = 0xffff;
    this->m6c = 0;
    this->m70 = 0;
    this->m80 = 0;
}
}   // namespace f4m_14001f8a0

// @f4 0x14001f970
// hknpCollisionQuery::hknpCollisionQuery   hknpcollisionquery.inl:119
namespace f4m_14001f970 {
struct MidHeader {
    uint64_t f0;
    uint16_t f8;
    uint32_t fc;
    uint64_t f10;
    uint8_t f18;
};

MidHeader* hknpCollisionQuery_ctor(MidHeader* self)
{
    self->f8 = 0xffff;
    self->fc = 0;
    self->f10 = 0;
    self->f0 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_14001f970

// @f4 0x14001f990
// hknpCollisionQueryCollector::hknpCollisionQueryCollector   hknpcollisionquerycollector.h:34
namespace f4m_14001f990 {
extern char DAT_142c4a7d8;
extern __m128 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector();

    void* vtable;
    uint32_t field_08;
    uint32_t field_0c;
    __m128 field_10;
};

// src: RTTI (class and vtable ??_7hknpCollisionQueryCollector@@6B@)
hknpCollisionQueryCollector::hknpCollisionQueryCollector()
{
    field_08 = 0;
    vtable = &DAT_142c4a7d8;
    field_10 = DAT_143828670;
}
}   // namespace f4m_14001f990

// @f4 0x14001f9b0
// hknpCollisionResult::hknpCollisionResult   hknpcollisionresult.inl:15
namespace f4m_14001f9b0 {
struct State_14001f9b0
{
    __m128 unk00;                     
    __m128 unk10;                     
    uint32_t unk20;                   
    uint32_t unk24;                   
    uint32_t unk28;                   
    uint16_t unk2c;                   
    uint32_t unk30;                   
    uint32_t unk34;                   
    uint64_t unk38;                   
    uint32_t unk40;                   
    uint16_t unk44;                   
    uint32_t unk48;                   
    uint32_t unk4c;                   
    uint64_t unk50;                   
    uint64_t unk58;                   
};

State_14001f9b0* hknpCollisionResult_ctor(State_14001f9b0* state)
{
    state->unk20 = 0x7f7fffee;
    uint16_t flag = 0xffff;
    (&state->unk58)[0] = 0;
    __m128 zero = _mm_setzero_ps();
    state->unk00 = zero;
    (&state->unk10)[0] = zero;
    state->unk28 = 0x7fffffff;
    (&state->unk30)[0] = 0xffffffff;
    state->unk2c = flag;
    state->unk34 = 0;
    state->unk38 = 0;
    state->unk40 = 0x7fffffff;
    (&state->unk48)[0] = 0xffffffff;
    state->unk44 = flag;
    state->unk4c = 0;
    state->unk50 = 0;
    return state;
}
}   // namespace f4m_14001f9b0

// @f4 0x14001fa10
// hknpMaterialId::hknpMaterialId   hknpmaterialid.h:56
namespace f4m_14001fa10 {
// src: reasoned - copies a 16-bit value and returns the destination address.
unsigned short* CopyWordValue(unsigned short* destination, const unsigned short* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_14001fa10

// @f4 0x14001fa20
// hknpMaterialId::hknpMaterialId   hknpmaterialid.h:47
namespace f4m_14001fa20 {
// Hands the object pointer straight back.
void* hknpMaterialId_ctor(void* object)
{
    return object;
}
}   // namespace f4m_14001fa20

// @f4 0x14001fa30
// hknpQueryFilterData::hknpQueryFilterData   hknpcollisionquery.inl:40
namespace f4m_14001fa30 {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* hknpQueryFilterData_ctor(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_14001fa30

// @f4 0x14001fa50
// hknpRayCastQuery::hknpRayCastQuery   hknpcollisionquery.inl:182
namespace f4m_14001fa50 {
// src: reasoned
struct Entry_14001fa50
{
    Entry_14001fa50();

    void*    unk00;  // 0x00
    uint16_t index;  // 0x08, 0xFFFF when unset
    uint16_t unk0A;
    uint32_t unk0C;  // 0x0C
    void*    unk10;  // 0x10
    bool     unk18;  // 0x18
    uint8_t  unk19[0x37];
    uint32_t unk50;  // 0x50
};

// Constructor: an empty entry.
Entry_14001fa50::Entry_14001fa50()
{
    index = 0xFFFF;
    unk0C = 0;
    unk10 = NULL;
    unk00 = NULL;
    unk18 = false;
    unk50 = 0;
}
}   // namespace f4m_14001fa50

// @f4 0x14001fa70
// hknpRayCastQueryResult::hknpRayCastQueryResult
namespace f4m_14001fa70 {
struct BoundsState_14001fa70
{
    __m128 unk00;                 
    __m128 unk10;                 
    uint32_t unk20;               
    uint32_t unk24;               
    uint32_t unk28;               
    uint16_t unk2c;               
    uint16_t unk2e;               
    uint32_t unk30;               
    uint32_t unk34;               
    uint64_t unk38;               
    uint32_t unk40;               
    uint16_t unk44;               
    uint16_t unk46;               
    uint32_t unk48;               
    uint32_t unk4c;               
    uint64_t unk50;               
    uint64_t unk58;               
};

BoundsState_14001fa70* hknpRayCastQueryResult_ctor(BoundsState_14001fa70* state)
{
    state->unk20 = 0x7f7fffee;
    (&state->unk58)[0] = 0;
    state->unk00 = _mm_setzero_ps();
    (&state->unk10)[0] = _mm_setzero_ps();
    state->unk28 = 0x7fffffff;
    (&state->unk30)[0] = 0xffffffff;
    state->unk2c = 0xffff;
    state->unk34 = 0;
    state->unk38 = 0;
    state->unk40 = 0x7fffffff;
    (&state->unk48)[0] = 0xffffffff;
    state->unk44 = 0xffff;
    state->unk4c = 0;
    state->unk50 = 0;
    return state;
}
}   // namespace f4m_14001fa70

// @f4 0x14001fad0
// HandleDetail::AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *>::~AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *>   handletypes.h:126
namespace f4m_14001fad0 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor()
{
}
}   // namespace f4m_14001fad0

// @f4 0x14001fae0
// HandleDetail::AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *>::~AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *>   handletypes.h:126
namespace f4m_14001fae0 {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_2()
{
}
}   // namespace f4m_14001fae0

// @f4 0x14001faf0
// AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >
namespace f4m_14001faf0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_14001faf0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_14001faf0

// @f4 0x14001fb00
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::~AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCre
namespace f4m_14001fb00 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_14001fb00(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_14001fb00

// @f4 0x14001fb10
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::~BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>
namespace f4m_14001fb10 {
// Object whose vtable is installed here (src: RTTI IPackageDataTypeCheck).
struct IPackageDataTypeCheck {
    const void* const* vtable;
};

// vtable of IPackageDataTypeCheck (src: RTTI .?AVIPackageDataTypeCheck@@)
extern const void* const DAT_142c49858[];

// src: RTTI (constructor of IPackageDataTypeCheck with nothing to do but install its vtable)
void ConstructIPackageDataTypeCheck(IPackageDataTypeCheck* object)
{
    object->vtable = DAT_142c49858;
}
}   // namespace f4m_14001fb10

// @f4 0x14001fb20
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::~BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>
namespace f4m_14001fb20 {
extern "C" void BGSProcedureBase_dtor(void* self);
// src: PC_PDB_2019 0x14001fb20
void BGSProcedureTyped_dtor(void* self) { BGSProcedureBase_dtor(self); }
}   // namespace f4m_14001fb20

// @f4 0x14001fb30
// BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::~BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>
namespace f4m_14001fb30 {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const DAT_142c49808[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState_14001fb30(IProcedureTreeExecState* object)
{
    object->vtable = DAT_142c49808;
}
}   // namespace f4m_14001fb30

// @f4 0x14001fb40
// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>::~BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>   bsautolock.h:144
namespace f4m_14001fb40 {
void BSReadWriteLock_UnlockRead(void* apObject);

void BSAutoLock_dtor(void** apThis)
{
	if (*apThis)
		BSReadWriteLock_UnlockRead(*apThis);
}
}   // namespace f4m_14001fb40

// @f4 0x14001fb50
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::~BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:144
namespace f4m_14001fb50 {
// src: Fallout 4 1.10.163 x64 disassembly
void ReleaseSpinLockIfPresent(BSSpinLock* const* lockSlot)
{
    BSSpinLock* lock = *lockSlot;
    if (lock)
    {
        const uint32_t count = lock->lockCount;
        const uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(
                (long*)&lock->lockCount,
                static_cast<long>(remaining),
                static_cast<long>(count));
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_14001fb50

// @f4 0x14001fb80
// BSAutoLockDefaultPolicy<BSSpinLock>::~BSAutoLockDefaultPolicy<BSSpinLock>   bsautolock.h:50
namespace f4m_14001fb80 {
// Does nothing (an empty override or callback).
void BSAutoLockDefaultPolicy_dtor()
{
}
}   // namespace f4m_14001fb80

// @f4 0x14001fb90
// BSAutoLockReadLockPolicy<BSReadWriteLock>::~BSAutoLockReadLockPolicy<BSReadWriteLock>   bsautolock.h:67
namespace f4m_14001fb90 {
// Does nothing (an empty override or callback).
void BSAutoLockReadLockPolicy_dtor()
{
}
}   // namespace f4m_14001fb90

// @f4 0x14001fba0
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >::~BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
namespace f4m_14001fba0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    Object* object;
};

void BSPointerHandleSmartPointer_dtor(RefPtr* reference)
{
    Object* object = reference->object;
    if (object != NULL)
    {
        Counted* counted = &object->counted;
        long newCount = _InterlockedDecrement(&counted->refCount);
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
}
}   // namespace f4m_14001fba0

// @f4 0x14001fbd0
// BSSimpleList<Setting *>::~BSSimpleList<Setting *>   bssimplelist.inl:40
namespace f4m_14001fbd0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14001fbd0

// @f4 0x14001fc70
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14001fc70 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureRangeExecState_WaypointRecordArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14001fc70

// @f4 0x14001fcb0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::~BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14001fcb0 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14001fcb0

// @f4 0x14001fcf0
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::~BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>   bstarray.h:835
namespace f4m_14001fcf0 {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const DAT_142c496c8[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor_14001fcf0(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = DAT_142c496c8;
}
}   // namespace f4m_14001fcf0

// @f4 0x14001fd00
// BSTArrayConstIterator<BSNavmeshWaypoint>::~BSTArrayConstIterator<BSNavmeshWaypoint>   bstarray.inl:1567
namespace f4m_14001fd00 {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor()
{
}
}   // namespace f4m_14001fd00

// @f4 0x14001fd10
// BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayConstIterator<BGSProcedureRangeExecState::WaypointRecord>   bstarray.inl:1567
namespace f4m_14001fd10 {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor_2()
{
}
}   // namespace f4m_14001fd10

// @f4 0x14001fd20
// BSTArrayConstIterator<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::~BSTArrayConstIterator<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarray.inl:1567
namespace f4m_14001fd20 {
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_dtor_3()
{
}
}   // namespace f4m_14001fd20

// @f4 0x14001fd30
// BSTArrayIterator<BSNavmeshWaypoint>::~BSTArrayIterator<BSNavmeshWaypoint>   bstarray.inl:1668
namespace f4m_14001fd30 {
// Does nothing (an empty override or callback).
void BSTArrayIterator_dtor()
{
}
}   // namespace f4m_14001fd30

// @f4 0x14001fd40
// BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>::~BSTArrayIterator<BGSProcedureRangeExecState::WaypointRecord>   bstarray.inl:1668
namespace f4m_14001fd40 {
// Does nothing (an empty override or callback).
void BSTArrayIterator_dtor_2()
{
}
}   // namespace f4m_14001fd40

// @f4 0x14001fd50
// BSTArrayIterator<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::~BSTArrayIterator<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >   bstarray.inl:1668
namespace f4m_14001fd50 {
// Does nothing (an empty override or callback).
void BSTArrayIterator_dtor_3()
{
}
}   // namespace f4m_14001fd50

// @f4 0x14001fd60
// BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::~BSTBTree<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128   bstbtree.h:1219
namespace f4m_14001fd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTBTreePolicy_dtor(void*);

void BSTBTree_dtor(Object* apArg1)
{
    BSTBTreePolicy_dtor(&apArg1->m8);
}
}   // namespace f4m_14001fd60

// @f4 0x14001fd70
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::~BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaH   bstbtree.h:237
namespace f4m_14001fd70 {
// src: reasoned name (recursive B-tree style arena block, deduced from the release walk).
struct BTreeBlock {
    struct Value {
        uint64_t key;
        uint64_t payload;
    };

    Value values[4];          // +0x00
    BTreeBlock* children[5];  // +0x40
    uint32_t count;           // +0x68
};

// src: reasoned name (owner of the tree and its free list).
struct BTreeOwner {
    uint32_t nodeCount;       // +0x00
    uint32_t statCounter;     // +0x04
    BTreeBlock* root;         // +0x08
    BTreeBlock* freeList;     // +0x10
};

void BSTBTreePolicy_ClearNode(BTreeOwner* owner, BTreeBlock** link, void* context, bool release);
void BSFixedString_dtor(void* value);
void BSTObjectArenaHeapAlloc_Deallocate(BTreeOwner* owner, void* block);

// Releases every node owned by the tree and empties its free list.
void BSTBTreePolicy_dtor(BTreeOwner* owner)  // src: reasoned name (tree teardown)
{
    void* context;
    BTreeBlock* block = owner->root;
    if (block) {
        uint32_t count = block->count;
        if (count) {
            BTreeBlock::Value* value = block->values;
            BTreeBlock** child = block->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, &context, true);
                BSFixedString_dtor(value);
                value = value + 1;
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode(owner, child, &context, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(owner, block);
        owner->statCounter -= 4;
    }
    BTreeBlock*& freeListRef = owner->freeList;
    owner->root = nullptr;
    BTreeBlock* freeBlock = freeListRef;
    while (freeBlock) {
        BTreeBlock* dead = freeBlock;
        freeBlock = dead->children[0];
        BSTObjectArenaHeapAlloc_Deallocate(owner, dead);
    }
    owner->nodeCount = 0;
}
}   // namespace f4m_14001fd70

// @f4 0x14001fe60
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrap   bstobjectarena.h:149
namespace f4m_14001fe60 {
class RefCountedItem
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue;

// A block holds 32 item slots followed by the link to the next block.
void BSTObjectArenaScrapAlloc_Deallocate(ItemQueue* queue, void** block);
void BSTObjectArenaScrapAllocBase_dtor(ItemQueue* queue);

class ItemQueue
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void BSTObjectArena_dtor();
};

void ItemQueue::BSTObjectArena_dtor()
{
    while (count != 0) {
        RefCountedItem* item = static_cast<RefCountedItem*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        BSTObjectArenaScrapAlloc_Deallocate(this, freeBlocks);
        freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_14001fe60

// @f4 0x1400200d0
// SettingCollectionList<Setting>::~SettingCollectionList<Setting>   setting.h:758
namespace f4m_1400200d0 {
class Setting;
struct SettingCollectionVTable;
struct MemoryManager;

struct SettingListNode
{
    Setting* setting;
    SettingListNode* next;
};

struct SettingCollectionList
{
    const SettingCollectionVTable* vtable;
    char fileName[260];
    void* file;
    SettingListNode head;

    void SettingCollectionList_dtor();
};

extern const SettingCollectionVTable DAT_142c4a708;
extern const SettingCollectionVTable DAT_142c4a6a8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSSimpleList_dtor(SettingListNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void DeleteNode(SettingListNode* node)
{
    if (node)
    {
        BSSimpleList_dtor(node);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    }
}

__forceinline void ClearList(SettingListNode& head)
{
    while (head.next)
    {
        SettingListNode* next = head.next->next;
        head.next->next = nullptr;
        DeleteNode(head.next);
        head.next = next;
    }
    head.setting = nullptr;
}

void SettingCollectionList::SettingCollectionList_dtor()
{
    vtable = &DAT_142c4a708;
    ClearList(head);
    BSSimpleList_dtor(&head);
    vtable = &DAT_142c4a6a8;
}
}   // namespace f4m_1400200d0

// @f4 0x1400201a0
// SettingCollectionMap<Setting>::~SettingCollectionMap<Setting>   setting.h:549
namespace f4m_1400201a0 {
// src: RTTI ??_7?$SettingCollectionMap@VSetting@@@@6B@
extern char DAT_142c4a858[];
// src: RTTI ??_7?$SettingCollection@VSetting@@@@6B@
extern char DAT_142c4a6a8[];
extern "C" void BSTBTreePolicy_dtor(void*);
struct S { char pad[0x120]; };
void* SettingCollectionMap_dtor(S* self)
{
    *(void**)self = DAT_142c4a858;
    BSTBTreePolicy_dtor((char*)self + 0x120);
    void* r = DAT_142c4a6a8;
    *(void**)self = r;
    return r;
}
}   // namespace f4m_1400201a0

// @f4 0x1400201e0
// SettingT<GameSettingCollection>::~SettingT<GameSettingCollection>   setting.h:1033
namespace f4m_1400201e0 {
class GameSettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection;
extern "C" void SettingT_InitCollection(void*);
extern "C" void* Setting_dtor(void*);

void* SettingT_dtor(void* self)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    SettingT_InitCollection(self);
    Global* g = SettingT_pCollection;
    g->vtable->fn(g, self);
    return Setting_dtor(self);
}
}   // namespace f4m_1400201e0

// @f4 0x140020220
// SettingT<INISettingCollection>::~SettingT<INISettingCollection>   setting.h:1033
namespace f4m_140020220 {
class INISettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); };
struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection_2;
extern "C" void SettingT_InitCollection_2(void*);
extern "C" void* Setting_dtor(void*);

void* SettingT_dtor_2(void* self)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    SettingT_InitCollection_2(self);
    Global* g = SettingT_pCollection_2;
    g->vtable->fn(g, self);
    return Setting_dtor(self);
}
}   // namespace f4m_140020220

// @f4 0x140020260
// hkRefPtr<hknpBSWorld const >::~hkRefPtr<hknpBSWorld const >   hkrefptr.inl:61
namespace f4m_140020260 {
class hkClass;

class hkReferencedObject140020260 {
public:
    virtual ~hkReferencedObject140020260();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140020260 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140020260 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140020260(hkReferencedObject140020260*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140020260* object = slot;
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
}   // namespace f4m_140020260

// @f4 0x1400202d0
// BSTObjectArenaScrapAlloc::~BSTObjectArenaScrapAlloc   bstobjectarena.h:620
namespace f4m_1400202d0 {
extern void BSTObjectArenaScrapAllocBase_dtor();

void BSTObjectArenaScrapAlloc_dtor()
{
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace f4m_1400202d0

// @f4 0x1400202e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:807
namespace f4m_1400202e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor()
{
}
}   // namespace f4m_1400202e0

// @f4 0x1400202f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:807
namespace f4m_1400202f0 {
// Does nothing (an empty override or callback).
void BSTScatterTableBase_ConstIterator_dtor_2()
{
}
}   // namespace f4m_1400202f0

// @f4 0x140020300
// SettingCollectionMap<Setting>::Entry::~Entry
namespace f4m_140020300 {
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020300
void SettingCollectionMap_Entry_dtor(void* self) { BSFixedString_dtor(self); }
}   // namespace f4m_140020300

// @f4 0x140020310
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::~EntryAccum   bstbtree.h:142
namespace f4m_140020310 {
extern "C" void BSFixedString_dtor(void* self);
// src: PC_PDB_2019 0x140020310
void BSTBTreePolicy_EntryAccum_dtor(void* self) { BSFixedString_dtor(self); }
}   // namespace f4m_140020310

// @f4 0x140020320
// FindTriangleForLocationTraversableFilter::~FindTriangleForLocationTraversableFilter
namespace f4m_140020320 {
// Object whose vtable is installed here (src: RTTI FindTriangleForLocationFilter).
struct FindTriangleForLocationFilter {
    const void* const* vtable;
};

// vtable of FindTriangleForLocationFilter (src: RTTI .?AUFindTriangleForLocationFilter@@)
extern const void* const DAT_142c49158[];

// src: RTTI (constructor of FindTriangleForLocationFilter with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructFindTriangleForLocationFilter_140020320(FindTriangleForLocationFilter* object)
{
    object->vtable = DAT_142c49158;
}
}   // namespace f4m_140020320

// @f4 0x140020330
// GameSettingCollection::~GameSettingCollection
namespace f4m_140020330 {
// src: RTTI vtables ??_7?$SettingCollectionMap@VSetting@@@@6B@ and ??_7?$SettingCollection@VSetting@@@@6B@
class Setting {};
template<class T> class SettingCollectionMap { char pad[0x118]; public: virtual void f() {} };
template<class T> class SettingCollection { char pad[0x118]; public: virtual void f() {} };

extern "C" void BSTBTreePolicy_dtor(void*);

void GameSettingCollection_dtor(SettingCollection<Setting>* self)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor((char*)self + 0x120);
    self->SettingCollection<Setting>::SettingCollection();
}
}   // namespace f4m_140020330

// @f4 0x1400203b0
// RangeLeaderInfo::~RangeLeaderInfo
namespace f4m_1400203b0 {
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);

struct Inner {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
struct Outer {
    void* pad0;
    Inner inner;
};

void RangeLeaderInfo_dtor(Outer* self)
{
    Inner* a = &self->inner;
    if (a->alloc.data) {
        a->alloc.Deallocate();
        a->base.size = 0;
    }
    BSTArrayBase_dtor(&a->base.size);
    BSTArrayHeapAllocator_dtor(&a->alloc);
}
}   // namespace f4m_1400203b0

// @f4 0x1400203f0
// bhkPickData::~bhkPickData
namespace f4m_1400203f0 {
struct RefObj {
    void** vtbl;
    uint32_t ref;
};
struct Self {
    char pad[0xc0];
    RefObj* ptr;
};

void bhkPickData_dtor(Self* self)
{
    RefObj* p = self->ptr;
    if (!p || !*(uint16_t*)((char*)p + 0xa)) {
        self->ptr = nullptr;
        return;
    }
    uint32_t oldv;
    uint32_t desired;
    do {
        oldv = p->ref;
        desired = oldv ^ (((oldv - 1) ^ oldv) & 0xffff);
    } while (_InterlockedCompareExchange((long*)&p->ref, desired, oldv) != oldv);
    if ((uint16_t)desired != 0) {
        self->ptr = nullptr;
        return;
    }
    void** vt = p->vtbl;
    ((void (*)(RefObj*))vt[3])(p);
    self->ptr = nullptr;
}
}   // namespace f4m_1400203f0

// @f4 0x1400204a0
// hknpClosestHitCollector::operator delete   hknpclosesthitcollector.h:22
namespace f4m_1400204a0 {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpClosestHitCollector_op_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x90);
}
}   // namespace f4m_1400204a0

// @f4 0x1400204e0
// hknpCollisionQueryCollector::operator delete   hknpcollisionquerycollector.h:31
namespace f4m_1400204e0 {
extern "C" {
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* TlsGetValue(uint32_t);
}

struct Obj { void* vtbl; };

void hknpCollisionQueryCollector_op_delete(Obj* self)
{
    if (!self) return;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** mgr = *(void***)((char*)tls + 0x58);
    void** vt = (void**)*mgr;
    ((void(*)(void*, Obj*, uint32_t))vt[2])(mgr, self, 0x20);
}
}   // namespace f4m_1400204e0

// @f4 0x140020560
// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140020560 {
extern "C" void BSPathingSolution_dtor(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

struct Ref { long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_op_assign(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (!old) return self;
    if (_InterlockedDecrement(&old->refs) != 0) return self;
    BSPathingSolution_dtor(old);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, old, 0);
    return self;
}
}   // namespace f4m_140020560

// @f4 0x1400205d0
// BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1400205d0 {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };
struct Src { Ref* p; };

Holder* BSTSmartPointer_op_assign_2(Holder* self, Src* src)
{
    Ref* p = src->p;
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace f4m_1400205d0

// @f4 0x140020610
// BSTSmartPointer<MovementParameters,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140020610 {
struct Ref { void** vtbl; long refs; };
struct Holder { Ref* ptr; };

Holder* BSTSmartPointer_op_assign_3(Holder* self, Ref* p)
{
    Ref* old = self->ptr;
    if (p == old) return self;
    if (p) _InterlockedIncrement(&p->refs);
    self->ptr = p;
    if (old) {
        long r = _InterlockedDecrement(&old->refs);
        if (r == 0) {
            void** vt = old->vtbl;
            ((void (*)(Ref*, int))vt[0])(old, 1);
        }
    }
    return self;
}
}   // namespace f4m_140020610

// @f4 0x140020650
// NiPointer<Actor>::operator=   nismartpointer.h:155
namespace f4m_140020650 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_op_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_op_assign(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140020650

// @f4 0x1400206a0
// NiPointer<TESObjectREFR>::operator=   nismartpointer.h:143
namespace f4m_1400206a0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_op_assign_2(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_1400206a0

// @f4 0x1400207e0
// SettingCollectionMap<Setting>::Entry::operator=   setting.h:605
namespace f4m_1400207e0 {
void BSFixedString_op_assign_2(void*, void*);

struct Obj { char pad[8]; void* field8; };

Obj* SettingCollectionMap_Entry_op_assign(Obj* self, Obj* src)
{
    BSFixedString_op_assign_2(self, src);
    self->field8 = src->field8;
    return self;
}
}   // namespace f4m_1400207e0

// @f4 0x140020810
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::operator=   bstbtree.h:144
namespace f4m_140020810 {
void BSFixedString_op_assign_2(void*, void*);

struct Obj { char pad[8]; void* field8; void* field10; };

Obj* BSTBTreePolicy_EntryAccum_op_assign(Obj* self, Obj* src)
{
    BSFixedString_op_assign_2(self, src);
    self->field8 = src->field8;
    self->field10 = src->field10;
    return self;
}
}   // namespace f4m_140020810

// @f4 0x140020ef0
// BSContainer::HashMapDeleter<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *>::operator()   bsthashmaputils.h:36
namespace f4m_140020ef0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: deallocation of the third argument followed by a constant integer result.
int ReleaseHeapEntry(void*, void*, void* entry)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
    return 1;
}
}   // namespace f4m_140020ef0

// @f4 0x140020f40
// BSContainer::HashMapDeleter<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *>::operator()   bsthashmaputils.h:36
namespace f4m_140020f40 {
// The deleter a hash map of actor handles to range-leader records is visited with: each record is destroyed (its
// follower array gives its block back) and its memory returned to the main heap; the visit goes on.
// Names from the PDB (src: PDB 1.10.155): BSContainer::HashMapDeleter, ForEachResult and its values, RangeLeaderInfo
// with FollowersA, the pointer handle types with iBits, MemoryManager::UpdateInitState (in a comment).
// BSTArrayHeapAllocator::Deallocate and MemoryManager::Deallocate are bound by name; the array's base destructors are
// called by placeholder as include/ BSTArray.h says. The other types are private stand-ins until include/ has them.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

// A BSTArray over the heap allocator; only its teardown is modelled.
template <class T>
struct BSTArray
{
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

class Actor;   // src: RTTI

// src: PDB 1.10.155 (member)
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (type and member names)
class RangeLeaderInfo
{
public:
    uint8_t                            unknown000[0x8];
    BSTArray<BSPointerHandle<Actor> >  FollowersA;   // 08
};

namespace BSContainer {

// src: PDB 1.10.155
enum ForEachResult
{
    Stop,
    Continue,
    SkipChildren
};

// src: PDB 1.10.155
template <class Key, class Value>
class HashMapDeleter
{
public:
    ForEachResult operator()(const Key& key, Value item);
};

}

template <>
BSContainer::ForEachResult BSContainer::HashMapDeleter<BSPointerHandle<Actor>, RangeLeaderInfo*>::operator()(
    const BSPointerHandle<Actor>&, RangeLeaderInfo* item)
{
    if (item)
    {
        item->~RangeLeaderInfo();
        GetMemoryManager().Deallocate(item, false);
    }
    return Continue;
}
}   // namespace f4m_140020f40

// @f4 0x140021080
// NiPointer<NiAVObject>::`vector deleting destructor'
namespace f4m_140021080 {
// src: PC_PDB_2019 0x140021080

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiAVObject
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiAVObject* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiAVObject*))vt[1])(o);
        }
    }
}

void* DestroyNiAVObjectPointers(NiPointer<NiAVObject>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<NiAVObject>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_140021080

// @f4 0x140021180
// AutoRegisterCreator<BGSProcedureRange,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_140021180 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021180
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x1400211d0
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureRange,IProcedure>,BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400211d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* AutoRegisterFactory_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400211d0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021220
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::`scalar deleting destructor'
#pragma push_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")
namespace f4m_140021220 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IPackageDataTypeCheck_DESTRUCTOR_DECLARED
#define IPackageDataTypeCheck_DESTRUCTOR_DECLARED
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck() {}
};
#endif

IPackageDataTypeCheck* BGSPackageDataTypeCheck_scalar_deleting_destructor(IPackageDataTypeCheck* object, unsigned int flags)
{
    object->IPackageDataTypeCheck::~IPackageDataTypeCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021220
#pragma pop_macro("IPackageDataTypeCheck_DESTRUCTOR_DECLARED")

// @f4 0x140021270
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::`scalar deleting destructor'
namespace f4m_140021270 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureBase_dtor(void* object);

void* BGSProcedureTyped_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021270

// @f4 0x1400212d0
// BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::`scalar deleting destructor'
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1400212d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};
#endif

IProcedureTreeExecState* BGSTypedItem_scalar_deleting_destructor(IProcedureTreeExecState* object, unsigned int flags)
{
    object->IProcedureTreeExecState::~IProcedureTreeExecState();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400212d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x140021320
// BSSimpleList<Setting *>::`scalar deleting destructor'
namespace f4m_140021320 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140021320 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140021320* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls140021320* Cls140021320::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140021320

// @f4 0x140021380
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140021380 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021380

// @f4 0x1400213d0
// BSTDerivedCreator<BGSProcedureRange,IProcedure>::`scalar deleting destructor'
#pragma push_macro("IBST_CREATOR_DECLARED")
namespace f4m_1400213d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

class IProcedure;
#ifndef IBST_CREATOR_DECLARED
#define IBST_CREATOR_DECLARED
template<class Product>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};
#endif

IBSTCreator<IProcedure>* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreator<IProcedure>* object, unsigned int flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400213d0
#pragma pop_macro("IBST_CREATOR_DECLARED")

// @f4 0x140021420
// BSTEventSink<MovementMessageUpdateRequestImmediate>::`scalar deleting destructor'
namespace f4m_140021420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4ac78;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4ac78;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021420

// @f4 0x140021470
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140021470 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140021470

// @f4 0x1400214c0
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1400214c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1400214c0

// @f4 0x140021510
// BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_140021510 {
// Destroys a holder of one counted reference (releasing it) and, when bit 0 of the flags is set, frees the holder to
// the game heap; returns the holder.

class CountedObject
{
public:
	virtual void* DeleteThis(uint32_t a_flags);  // slot 0: deleting destructor

	long refCount;  // 08
};

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefHolder
{
	RefHolder* BSTSmartPointer_scalar_deleting_destructor(uint32_t a_flags);

	CountedObject* object;  // 00
};

RefHolder* RefHolder::BSTSmartPointer_scalar_deleting_destructor(uint32_t a_flags)
{
	CountedObject* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_140021510

// @f4 0x140021580
// SettingCollection<Setting>::`scalar deleting destructor'
namespace f4m_140021580 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4a6a8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* SettingCollection_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4a6a8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140021580

// @f4 0x1400215d0
// SettingCollectionList<Setting>::`scalar deleting destructor'
namespace f4m_1400215d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_dtor(void* object);

void* SettingCollectionList_scalar_deleting_destructor(void* object, unsigned int flags)
{
    SettingCollectionList_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400215d0

// @f4 0x140021630
// SettingCollectionMap<Setting>::`scalar deleting destructor'
namespace f4m_140021630 {
extern "C" {
void BSTBTreePolicy_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* SettingCollectionMap_scalar_deleting_destructor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140021630

// @f4 0x1400216b0
// SettingT<GameSettingCollection>::`scalar deleting destructor'
namespace f4m_1400216b0 {
extern "C" {
void SettingT_InitCollection(void* self);
void Setting_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class GameSettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection;

void* SettingT_scalar_deleting_destructor(void* self, int flag)
{
    ((SettingT<GameSettingCollection>*)self)->SettingT::SettingT();
    SettingT_InitCollection(self);
    Global* g = SettingT_pCollection;
    g->vtable->fn(g, self);
    Setting_dtor(self);
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400216b0

// @f4 0x140021730
// SettingT<INISettingCollection>::`scalar deleting destructor'
namespace f4m_140021730 {
extern "C" {
void SettingT_InitCollection_2(void* self);
void Setting_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class INISettingCollection { public: virtual void f(); };
template<class T> class SettingT { public: virtual void f(); virtual void g(); virtual void h(); };

struct VT { void* pad[2]; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* SettingT_pCollection_2;

void* SettingT_scalar_deleting_destructor_2(void* self, int flag)
{
    ((SettingT<INISettingCollection>*)self)->SettingT::SettingT();
    SettingT_InitCollection_2(self);
    Global* g = SettingT_pCollection_2;
    g->vtable->fn(g, self);
    Setting_dtor(self);
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140021730

// @f4 0x1400217b0
// BGSProcedureRange::`scalar deleting destructor'
namespace f4m_1400217b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureRange, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureRange
{
public:
	virtual ~BGSProcedureRange() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureRange_scalar_deleting_destructor(unsigned int flags);
};

void* BGSProcedureRange::BGSProcedureRange_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSProcedureRange::~BGSProcedureRange();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1400217b0

// @f4 0x140021810
// BGSProcedureRangeExecState::`scalar deleting destructor'
namespace f4m_140021810 {
class BGSProcedureRangeExecState {
public:
    void* BGSProcedureRangeExecState_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSProcedureRangeExecState_dtor(void* object);

void* BGSProcedureRangeExecState::BGSProcedureRangeExecState_scalar_deleting_destructor(unsigned int flags)
{
    BGSProcedureRangeExecState_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140021810

// @f4 0x140021870
// SettingCollectionMap<Setting>::Entry::`scalar deleting destructor'
namespace f4m_140021870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedString_dtor(void* object);

void* SettingCollectionMap_Entry_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSFixedString_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021870

// @f4 0x1400218d0
// GameSettingCollection::`scalar deleting destructor'
namespace f4m_1400218d0 {
extern "C" {
void BSTBTreePolicy_dtor(void* self);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

class Setting { public: virtual void f(); };
template<class T> class SettingCollection { public: virtual void f(); };
template<class T> class SettingCollectionMap { public: virtual void f(); };

void* GameSettingCollection_scalar_deleting_destructor(void* self, int flag)
{
    ((SettingCollectionMap<Setting>*)self)->SettingCollectionMap<Setting>::SettingCollectionMap();
    BSTBTreePolicy_dtor((char*)self + 0x120);
    ((SettingCollection<Setting>*)self)->SettingCollection<Setting>::SettingCollection();
    if (flag & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400218d0

// @f4 0x140021950
// IMovementParameters::`scalar deleting destructor'
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace f4m_140021950 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* IMovementParameters_scalar_deleting_destructor(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021950
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x1400219a0
// INISettingCollection::`scalar deleting destructor'
namespace f4m_1400219a0 {
class INISettingCollection {
public:
    void* INISettingCollection_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_dtor(void* object);

void* INISettingCollection::INISettingCollection_scalar_deleting_destructor(unsigned int flags)
{
    SettingCollectionList_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400219a0

// @f4 0x140021a00
// MovementParameters::`scalar deleting destructor'
#pragma push_macro("IMovementParameters_DESTRUCTOR_DECLARED")
namespace f4m_140021a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IMovementParameters_DESTRUCTOR_DECLARED
#define IMovementParameters_DESTRUCTOR_DECLARED
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
};
#endif

IMovementParameters* MovementParameters_scalar_deleting_destructor(IMovementParameters* object, unsigned int flags)
{
    object->IMovementParameters::~IMovementParameters();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140021a00
#pragma pop_macro("IMovementParameters_DESTRUCTOR_DECLARED")

// @f4 0x140021a50
// RangeLeaderInfo::`scalar deleting destructor'
namespace f4m_140021a50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_140021a50 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_140021a50() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_140021a50
{
public:
    void* RangeLeaderInfo_scalar_deleting_destructor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_140021a50<void*> items;    // 0x08
};

void* Holder_140021a50::RangeLeaderInfo_scalar_deleting_destructor(uint32_t flags)
{
    this->Holder_140021a50::~Holder_140021a50();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140021a50

// @f4 0x140021ae0
// Setting::`scalar deleting destructor'
namespace f4m_140021ae0 {
class Setting {
public:
    void* Setting_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void Setting_dtor(void* object);

void* Setting::Setting_scalar_deleting_destructor(unsigned int flags)
{
    Setting_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140021ae0

// @f4 0x140021b40
// hkBaseObject::`scalar deleting destructor'
namespace f4m_140021b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

Object* hkBaseObject_scalar_deleting_destructor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return apArg1;
}
}   // namespace f4m_140021b40

// @f4 0x140021b50
// hknpClosestHitCollector::`scalar deleting destructor'
namespace f4m_140021b50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpClosestHitCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_140021b50

// @f4 0x140021b90
// hknpCollisionQueryCollector::`scalar deleting destructor'
namespace f4m_140021b90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpCollisionQueryCollector_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace f4m_140021b90

// @f4 0x140021bd0
// operator delete[]   newoverloads.inl:125
namespace f4m_140021bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void op_delete_array(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140021bd0

// @f4 0x140021c40
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140021c40 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140021c40

// @f4 0x140021ca0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140021ca0 {
struct Outer {
    uint64_t* data;
    uint32_t count;
    uint32_t f12;
    BSTArrayBase array;
};

struct Item {
    uint32_t a, b, c, d, e;
    uint16_t f;
    uint16_t pad;
    uint32_t g;
};

uint32_t BSTArray_Add_3(Outer* self, Item* src)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x1c);
    if (idx != 0xFFFFFFFFu) {
        Item* slot = &((Item*)self->data)[idx];
        if (slot) {
            slot->a = src->a;
            slot->b = src->b;
            slot->c = src->c;
            slot->d = src->d;
            slot->e = src->e;
            slot->f = src->f;
            slot->g = src->g;
        }
    }
    return idx;
}
}   // namespace f4m_140021ca0

// @f4 0x140021d30
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140021d30 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_5(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_140021d30

// @f4 0x140022110
// BSSimpleList<Setting *>::AddHead   bssimplelist.inl:93
namespace f4m_140022110 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140022110

// @f4 0x1400221b0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400221b0 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace f4m_1400221b0

// @f4 0x1400221f0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1400221f0 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSProcedureRangeExecState_WaypointRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace f4m_1400221f0

// @f4 0x140022230
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140022230 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140022230

// @f4 0x140022270
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140022270 {
extern "C" {
    void BSFixedString_dtor();
    __declspec(dllimport) int memcpy_s(void* dest, uint64_t destSize, const void* src, uint64_t count);
}

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(char* dst, char* src, uint32_t count)
{
    BSFixedString_dtor();
    memcpy_s(dst, 0x10, src + (uint64_t)count * 16, 0x10);
    uint32_t idx = count + 1;
    *(uint64_t*)(dst + 0x10) = *(uint64_t*)(src + (uint64_t)idx * 8 + 0x40);
}
}   // namespace f4m_140022270

// @f4 0x1400222d0
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Allocate   bstarray.h:838
namespace f4m_1400222d0 {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Allocate()
{
    BSTArrayHeapAllocator_Allocate(allocator);
}
}   // namespace f4m_1400222d0

// @f4 0x1400222e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1400222e0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry), 0, false);
}
}   // namespace f4m_1400222e0

// @f4 0x140022330
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140022330 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>>
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry), 0, false);
}
}   // namespace f4m_140022330

// @f4 0x1400224a0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1400224a0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1400224a0

// @f4 0x1400225e0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400225e0 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureRangeExecState_WaypointRecordArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400225e0

// @f4 0x140022610
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140022610 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140022610

// @f4 0x140022640
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140022640 {
// Reference-counted object with a virtual destructor.
class RefObject_140022640 {
public:
    virtual ~RefObject_140022640() throw();

    volatile long refCount;
};

struct DequeEntry_140022640 {
    RefObject_140022640* object;

    ~DequeEntry_140022640() throw() {
        RefObject_140022640* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            delete o;
    }
};

struct DequeBlock_140022640 {
    DequeEntry_140022640 entries[32];
    DequeBlock_140022640* next;
};

// Paged deque of entries (blocks of 32, spare blocks kept for reuse).
struct BlockDeque_140022640 {
    typedef DequeBlock_140022640 Block;

    void* allocator;
    Block* firstBlock;          // 0x08
    Block** lastLink;           // 0x10
    Block* lastBlock;           // 0x18
    Block* spareBlocks;         // 0x20
    DequeEntry_140022640* back; // 0x28
    DequeEntry_140022640* front;// 0x30
    uint32_t count;             // 0x38

    void BSTObjectArenaScrapAlloc_Deallocate(Block* block) throw();
    void BSTObjectArena_Clear(bool release);
};

void BlockDeque_140022640::BSTObjectArena_Clear(bool release) {
    while (count != 0) {
        front->~DequeEntry_140022640();
        Block* first = firstBlock;
        ++front;
        if (front >= first->entries + 32) {
            Block* next = first->next;
            if (first == lastBlock) {
                back = 0;
                front = 0;
                lastLink = &firstBlock;
                lastBlock = 0;
            } else {
                front = next->entries;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(first);
            } else {
                first->next = spareBlocks;
                spareBlocks = firstBlock;
            }
            firstBlock = next;
        }
        --count;
    }

    while (firstBlock != 0) {
        Block* next = firstBlock->next;
        if (firstBlock == lastBlock) {
            back = 0;
            front = 0;
            lastLink = &firstBlock;
            lastBlock = 0;
        } else {
            front = next->entries;
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(firstBlock);
        } else {
            firstBlock->next = spareBlocks;
            spareBlocks = firstBlock;
        }
        firstBlock = next;
    }

    lastBlock = 0;
    back = 0;
    front = 0;
    lastLink = &firstBlock;
    if (release) {
        while (spareBlocks != 0) {
            Block* next = spareBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(spareBlocks);
            spareBlocks = next;
        }
    }
}
}   // namespace f4m_140022640

// @f4 0x1400227d0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1400227d0 {
extern "C" {
    void BSTObjectArena_RemoveHeadPage(void* self, uint32_t b);
}

struct S {
    uint64_t f0;
    uint64_t base;
    char pad[0x20];
    uint64_t cur;
    uint32_t count;
};

void BSTObjectArena_ClearFront(S* self, uint8_t b)
{
    void* p = *(void**)self->cur;
    if (p) {
        if (_InterlockedDecrement((long*)((char*)p + 8)) == 0) {
            void** vt = *(void***)p;
            ((void(*)(void*, int))vt[0])(p, 1);
        }
    }
    uint64_t limit = self->base + 0x100;
    self->cur += 8;
    if (self->cur >= limit) BSTObjectArena_RemoveHeadPage(self, b);
    self->count--;
}
}   // namespace f4m_1400227d0

// @f4 0x140022830
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140022830 {
extern "C" {
    void BSTBTreePolicy_ClearNode(void*, void*, void*, bool);
    void BSTObjectArenaHeapAlloc_Deallocate(void*, void*);
}

struct Node {
    char pad[0x40];
    Node* next;
};

struct S {
    uint32_t f0;
    char pad[4];
    Node* list;
    Node* head;
};

void BSTBTreePolicy_ClearImpl(S* self, bool flag)
{
    char tmp;
    BSTBTreePolicy_ClearNode(self, &self->list, &tmp, flag);
    if (flag) {
        Node* p = self->head;
        while (p) {
            Node* cur = p;
            p = p->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    self->f0 = 0;
}
}   // namespace f4m_140022830

// @f4 0x140022890
// SettingCollection<Setting>::Close   setting.h:378
namespace f4m_140022890 {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Close, slot 6.
extern "C" bool SettingCollection_Close(SettingCollection<Setting>*)
{
    return true;
}
}   // namespace f4m_140022890

// @f4 0x1400228a0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400228a0 {
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems()
{
}
}   // namespace f4m_1400228a0

// @f4 0x1400228b0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1400228b0 {
// src: Fallout 4 1.10.163 disassembly
void InitializeArrayItems(BSTArrayHeapAllocator* allocator, uint32_t index, uint32_t count)
{
    uint32_t* item = static_cast<uint32_t*>(allocator->data) + index;
    if (count != 0) {
        uint64_t remaining = count;
        do {
            if (item)
                *item = 0;
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1400228b0

// @f4 0x1400228e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:209
namespace f4m_1400228e0 {
void BSTScatterTableKernel_ConstructEntry(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_1400228e0

// @f4 0x140022900
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:209
namespace f4m_140022900 {
void BSTScatterTableKernel_ConstructEntry_2(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140022900

// @f4 0x1400229c0
// BSPointerHandleManagerInterface<Actor,HandleManager>::CreateHandle   bspointerhandlemanager.h:269
namespace f4m_1400229c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct VolU32_14000a8a0 {
    volatile uint32_t v;
};

struct HandleEntry_14000a8a0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_14000a8a0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_14000a8a0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_14000a8a0 kRefObj;
};

struct BSPointerHandle_14000a8a0 {
    uint32_t uiHandle;
    BSPointerHandle_14000a8a0() : uiHandle(0) {}
    BSPointerHandle_14000a8a0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_14000a8a0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_14000a8a0 BSPointerHandleManager_iFreeListHead;
extern uint32_t BSPointerHandleManager_iFreeListTail;
extern uint8_t BSPointerHandleManager_HandleManagerLock[];
extern HandleEntry_14000a8a0 BSPointerHandleManager_HandleEntries[];
extern BSPointerHandle_14000a8a0 BSUntypedPointerHandle_hNull_2;
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);
void __fastcall NiPointer_op_assign_3(void** dst, BSHandleRefObject_14000a8a0* obj);
}

__forceinline BSPointerHandle_14000a8a0 GetHandle_14000a8a0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = BSPointerHandleManager_HandleEntries[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x1400229c0
BSPointerHandle_14000a8a0 __fastcall CreateHandle_1400229c0(Object_14000a8a0* apObject) {
    BSPointerHandle_14000a8a0 outHandle;
    if (apObject) {
        outHandle = GetHandle_14000a8a0(apObject);
        if (outHandle == BSUntypedPointerHandle_hNull_2) {
            BSReadWriteLock_LockForWrite(BSPointerHandleManager_HandleManagerLock);

            outHandle = GetHandle_14000a8a0(apObject);
            if (outHandle == BSUntypedPointerHandle_hNull_2) {
                if (BSPointerHandleManager_iFreeListHead.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_14000a8a0& entry = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = BSPointerHandleManager_iFreeListHead.v | age;
                    NiPointer_op_assign_3(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(BSPointerHandleManager_iFreeListHead.v);
                    uint32_t nextFree = BSPointerHandleManager_HandleEntries[BSPointerHandleManager_iFreeListHead.v].GetNextFree();
                    if (nextFree == BSPointerHandleManager_iFreeListHead.v) {
                        BSPointerHandleManager_iFreeListHead.v = 0xFFFFFFFFu;
                        BSPointerHandleManager_iFreeListTail = 0xFFFFFFFFu;
                    } else {
                        BSPointerHandleManager_iFreeListHead.v = nextFree;
                    }
                }
            }

            BSReadWriteLock_UnlockWrite(BSPointerHandleManager_HandleManagerLock);
        }
    }
    return outHandle;
}
}   // namespace f4m_1400229c0

// @f4 0x140022be0
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Deallocate   bstarray.h:847
namespace f4m_140022be0 {
void BSTArrayHeapAllocator_Deallocate(void*);

struct Object
{
    uint64_t pad0;
    void* vtable;
};

void BSTArrayAllocatorFunctor_Deallocate(Object* apObject)
{
    BSTArrayHeapAllocator_Deallocate(apObject->vtable);
}
}   // namespace f4m_140022be0

// @f4 0x140022bf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140022bf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140022bf0

// @f4 0x140022c30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140022c30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140022c30

// @f4 0x140022c70
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140022c70 {
void BSTObjectArenaHeapAlloc_Deallocate(void* self);

struct Node {
    int f0;
    int count;
    char pad[8];
    Node* head;
    char pad2[0x28];
    void* f40;
    char pad3[0x20];
    int f68;
};

void BSTBTreePolicy_DeleteNode(Node* self, Node* other, bool flag)
{
    if (flag) {
        BSTObjectArenaHeapAlloc_Deallocate(self);
        self->count -= 4;
    } else {
        Node* old = self->head;
        other->f68 = 0;
        other->f40 = old;
        self->head = other;
    }
}
}   // namespace f4m_140022c70

// @f4 0x140022cb0
// BSTDerivedCreator<BGSProcedureRange,IProcedure>::Destroy   bstcreatefactory.h:111
namespace f4m_140022cb0 {
class BGSProcedureRange
{
public:
    virtual ~BGSProcedureRange();
};

class BGSProcedureRangeCreator
{
public:
    void BSTDerivedCreator_Destroy(BGSProcedureRange* procedure);
};

void BGSProcedureRangeCreator::BSTDerivedCreator_Destroy(BGSProcedureRange* procedure)
{
    delete procedure;
}
}   // namespace f4m_140022cb0

// @f4 0x140022cd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:211
namespace f4m_140022cd0 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_140022cd0

// @f4 0x140022ce0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:211
namespace f4m_140022ce0 {
void BSTScatterTableKernel_DestructEntry_2(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_140022ce0

// @f4 0x140022cf0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140022cf0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140022cf0

// @f4 0x140022d00
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140022d00 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140022d00

// @f4 0x140022d10
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140022d10 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140022d10

// @f4 0x140022d20
// NiPoint3::Dot   nipoint3.h:505
namespace f4m_140022d20 {
struct Vec3_140022d20
{
    float x, y, z;
    float NiPoint3_Dot(const Vec3_140022d20* o) const;
    float Dot(const Vec3_140022d20& o) const { return y * o.y + x * o.x + z * o.z; }
    float DotR(const Vec3_140022d20& o) const { return o.y * y + o.x * x + o.z * z; }
};

float Vec3_140022d20::NiPoint3_Dot(const Vec3_140022d20* o) const
{
    return Dot(*o);
}
}   // namespace f4m_140022d20

// @f4 0x140022d50
// NiPoint3A::Dot   nipoint3.h:302
namespace f4m_140022d50 {
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
    float NiPoint3A_Dot(Vec4* b);
};

float Vec4::NiPoint3A_Dot(Vec4* b)
{
    __m128 t = _mm_mul_ps(_mm_load_ps((float*)this), _mm_load_ps((float*)b));
    __m128 u = _mm_shuffle_ps(t, t, 0x99);
    t = _mm_add_ss(t, u);
    u = _mm_shuffle_ps(u, u, 0x55);
    t = _mm_add_ss(t, u);
    return _mm_cvtss_f32(t);
}
}   // namespace f4m_140022d50

// @f4 0x140022d70
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *   bsthashmap.h:369
namespace f4m_140022d70 {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTHashMapBase_End(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_140022d70

// @f4 0x140022da0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *> >    bsthashmap.h:361
namespace f4m_140022da0 {
void** BSTHashMapBase_End_2(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_140022da0

// @f4 0x140022dd0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *> >    bsthashmap.h:369
namespace f4m_140022dd0 {
void** BSTHashMapBase_End_3(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_140022dd0

// @f4 0x140022e00
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_140022e00 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End() const;
};

Position PagedBuffer::BSTObjectArena_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_140022e00

// @f4 0x140022e40
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1340
namespace f4m_140022e40 {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* unknown020;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl(Object* object, OutputRange* result)
{
    if (object->unknown020 != nullptr)
    {
        Item* item = &object->unknown020[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_140022e40

// @f4 0x140022e70
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1354
namespace f4m_140022e70 {
// src: PDB 1.10.155
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,
// RangeLeaderInfo *,BSTScatterTableDefaultKVStorage> >,8> >::EndImpl

struct BSTScatterTableEntry_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char data[0x18];
};

struct BSTScatterTableIterator_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pCurr; // src: PDB 1.10.155
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pEnd;  // src: PDB 1.10.155
};

struct BSTScatterTableBase_ActorHandle_RangeLeaderInfo { // src: PDB 1.10.155
    char pad0[4];
    unsigned int uiSize;                                      // src: PDB 1.10.155
    char pad8[0x18];
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable; // src: PDB 1.10.155
};

BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* BSTScatterTableBase_EndImpl_2(
    BSTScatterTableBase_ActorHandle_RangeLeaderInfo* aThis,
    BSTScatterTableIterator_ActorHandle_RangeLeaderInfo* result)
{
    BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* pTable = aThis->pTable;
    if (pTable != nullptr) {
        BSTScatterTableEntry_ActorHandle_RangeLeaderInfo* end = &pTable[aThis->uiSize];
        result->pCurr = end;
        result->pEnd = end;
    } else {
        result->pCurr = nullptr;
        result->pEnd = nullptr;
    }
    return result;
}
}   // namespace f4m_140022e70

// @f4 0x140022ea0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1340
namespace f4m_140022ea0 {
void** FUN_00000000(const uint8_t* self, void** result)
{
    typedef uint64_t Item[3];
    Item* items = *reinterpret_cast<Item* const*>(self + 0x20);
    if (items) {
        const uint32_t index = *reinterpret_cast<const uint32_t*>(self + 4);
        Item* end = items + index;
        result[0] = end;
        result[1] = end;
    } else {
        result[0] = nullptr;
        result[1] = nullptr;
    }
    return result;
}
}   // namespace f4m_140022ea0

// @f4 0x140022ed0
// BSNavmeshRaycast::FindExitEdge   bsnavmeshraycast.h:190
namespace f4m_140022ed0 {
extern "C" int BSNavmesh_FindExitEdge(void* a, uint16_t b, void* c, void* d, void* e);

struct S {
    void* p0;
    uint16_t f8;
    char pad[6];
    int f10;
    char pad2[8];
};

bool BSNavmeshRaycast_FindExitEdge(void* unused, S* s, void* arg3, void* arg4)
{
    int r = BSNavmesh_FindExitEdge(s->p0, s->f8, arg3, arg4, (char*)s + 0x18);
    s->f10 = r;
    return r != -1;
}
}   // namespace f4m_140022ed0

// @f4 0x140022f10
// MovementParameters::GetAcceleration   movementparameters.h:94
namespace f4m_140022f10 {
// MovementParameters_GetAcceleration: float getter at offset 0x20.
// src: reasoned â€” movss getter shape.
struct Self140022f10 {
    void* f00; void* f08; void* f10; void* f18;
    float value;
};
float MovementParameters_GetAcceleration(Self140022f10* self) { return self->value; }
}   // namespace f4m_140022f10

// @f4 0x140022f20
// BGSProcedureRange::GetAllowPreferredSpeed   bgsprocedurerange.h:82
namespace f4m_140022f20 {
// Always false (a trivial override).
bool BGSProcedureRange_GetAllowPreferredSpeed()
{
    return false;
}
}   // namespace f4m_140022f20

// @f4 0x140022f30
// MovementParameters::GetAngleAcceleration   movementparameters.h:106
namespace f4m_140022f30 {
class MovementParameters;

float MovementParameters_GetAngleAcceleration(const MovementParameters* parameters)
{
    const char* fields = reinterpret_cast<const char*>(parameters);
    return *reinterpret_cast<const float*>(fields + 0x28);
}
}   // namespace f4m_140022f30

// @f4 0x140022f40
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *   bsthashmap.h:388
namespace f4m_140022f40 {
struct Node
{
    uint32_t value;
    uint8_t unknown004[4];
    uint64_t next;
};

void BSTHashMapBase_GetAt(void* object, Node** node, uint32_t* valueOut, uint64_t* nextOut)
{
    if (*node != nullptr)
    {
        *valueOut = (*node)->value;
        uint64_t next = (*node)->next;
        *nextOut = next;
    }
}
}   // namespace f4m_140022f40

// @f4 0x140022f60
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *   bsthashmap.h:211
namespace f4m_140022f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_140022f60

// @f4 0x140022f70
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *> >    bsthashmap.h:388
namespace f4m_140022f70 {
struct KeyValueNode {
    uint32_t key;
    void* value;
};
// src: reasoned — copies the current optional node's key and value.
void ReadOptionalKeyValue(void* context, KeyValueNode** node, uint32_t* key, void** value)
{
    (void)context;
    if (*node) {
        *key = (*node)->key;
        *value = (*node)->value;
    }
}
}   // namespace f4m_140022f70

// @f4 0x140022f90
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *> >    bsthashmap.h:211
namespace f4m_140022f90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_140022f90

// @f4 0x140022fa0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,Setting *,BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0> > >::GetAt   bsthashmap.h:211
namespace f4m_140022fa0 {
extern "C" bool BSTBTreePolicy_Search(void* a, void* b, void* c);

struct Holder {
    char pad[0x10];
    void* ptr;
};

bool BSTHashMapBase_GetAt_4(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search(p, arg2, &local);
    return false;
}
}   // namespace f4m_140022fa0

// @f4 0x140022fd0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:301
namespace f4m_140022fd0 {
struct HashMapEntry
{
    uint32_t key;
    uint8_t unknown004[0xc];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

HashMapEntry* BSTScatterTableKernel_GetAt_3(HashMap* map, HashMapEntry* buckets, uint32_t hash, uint32_t* key)
{
    HashMapEntry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &buckets[mask & hash];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace f4m_140022fd0

// @f4 0x140023030
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:301
namespace f4m_140023030 {
struct Form;

struct FormEntry {
    uint32_t formId;
    Form* form;
    FormEntry* next;
};

struct FormTable {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormEntry* endOfChain;
};

FormEntry* BSTScatterTableKernel_GetAt_4(const FormTable* table, FormEntry* entries, uint32_t hash,
                        const uint32_t& formId)
{
    FormEntry* result = nullptr;
    if (entries) {
        const size_t bucket = static_cast<size_t>(table->capacity - 1) & hash;
        FormEntry* entry = entries + bucket;
        if (entry && entry->next) {
            const uint32_t wantedId = formId;
            do {
                if (entry->formId == wantedId) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->endOfChain);
        }
    }
    return result;
}
}   // namespace f4m_140023030

// @f4 0x140023090
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::GetAtImpl   bstbtree.h:338
namespace f4m_140023090 {
extern "C" bool BSTBTreePolicy_Search(void* a, void* b, void* c);

struct Holder {
    void* pad;
    void* ptr;
};

bool BSTBTreePolicy_GetAtImpl(Holder* self, void* arg2, void* arg3)
{
    void* local = arg3;
    void* p = self->ptr;
    if (p)
        return BSTBTreePolicy_Search(p, arg2, &local);
    return false;
}
}   // namespace f4m_140023090

// @f4 0x1400230e0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1133
namespace f4m_1400230e0 {
// Looks a 32-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint32_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint32_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1400230e0

// @f4 0x140023190
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1133
namespace f4m_140023190 {
struct LookupEntry
{
    uint32_t key;
    void* value;
    LookupEntry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
    const LookupEntry* end;
    void* allocator;
    const LookupEntry* entries;

    bool Find(const uint32_t& key, const LookupEntry*& result) const;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

__forceinline bool LookupTable::Find(const uint32_t& key, const LookupEntry*& result) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    result = 0;
    if (entries)
    {
        size_t index = size_t(capacity - 1) & hash;
        const LookupEntry* entry = entries + index;
        if (entry && entry->next)
        {
            uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != end);
        }
    }
    return result != 0;
}

bool BSTScatterTableBase_GetAtImpl_2(const LookupTable* table, const uint32_t& key, void*& value)
{
    const LookupEntry* entry;
    bool found = table->Find(key, entry);
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_140023190

// @f4 0x1400232b0
// BSNavmesh::GetCenter   bsnavmesh.inl:107
namespace f4m_1400232b0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float x;
    float y;
    float z;
};

class BSNavmeshTriangle
{
public:
    uint16_t usVertex[3];       // 0x00
    char pad06[0x18 - 0x06];
};

class BSNavmesh
{
public:
    NiPoint3 GetCenter(uint16_t ausTriangle) const;

    virtual ~BSNavmesh();
    char pad10[0x10 - 0x08];
    NiPoint3* Vertices;                 // 0x10
    char pad18[0x28 - 0x18];
    BSNavmeshTriangle* Triangles;       // 0x28
};

extern const float DAT_142c4b19c;      // 1/3

// src: PC_PDB_2019 0x1400232b0
NiPoint3 BSNavmesh::GetCenter(uint16_t ausTriangle) const
{
    const BSNavmeshTriangle& tri = Triangles[ausTriangle];
    const NiPoint3& a = Vertices[tri.usVertex[0]];
    const NiPoint3& b = Vertices[tri.usVertex[1]];
    const NiPoint3& c = Vertices[tri.usVertex[2]];
    return NiPoint3((b.x + a.x + c.x) * DAT_142c4b19c, (b.y + a.y + c.y) * DAT_142c4b19c, (b.z + a.z + c.z) * DAT_142c4b19c);
}
}   // namespace f4m_1400232b0

// @f4 0x140023350
// MovementParameters::GetClassType   movementparameters.h:139
namespace f4m_140023350 {
extern uint32_t DAT_1458ceaf0;

void BSCRC32_GenerateCRC_3(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t MovementParameters_GetClassType()
{
    if (DAT_1458ceaf0 == 0)
    {
        BSCRC32_GenerateCRC_3(&DAT_1458ceaf0, "MovementParameters", 0, 0);
    }
    return DAT_1458ceaf0;
}
}   // namespace f4m_140023350

// @f4 0x1400233e0
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetCurrentHandle   bspointerhandlemanager.h:553
namespace f4m_1400233e0 {
extern "C" uint32_t BSPointerHandleManager_HandleEntries_2[][4];

uint32_t* FUN_Unknown(uint32_t* out, const void* object)
{
    *out = 0;
    if (object) {
        uint32_t flags = *reinterpret_cast<const uint32_t*>(
            static_cast<const uint8_t*>(object) + 0x28);
        const uint8_t shifted = static_cast<uint8_t>(flags >> 10);
        if (shifted & 1) {
            const uint32_t index = flags >> 11;
            *out = (BSPointerHandleManager_HandleEntries_2[index][0] & 0x03E00000u) | index;
        }
    }
    return out;
}
}   // namespace f4m_1400233e0

// @f4 0x140023420
// MovementParameters::GetDeceleration   movementparameters.h:98
namespace f4m_140023420 {
// MovementParameters_GetDeceleration: float getter at offset 0x24.
// src: reasoned â€” movss getter shape.
struct Self140023420 {
    void* f00; void* f08; void* f10; void* f18;
    int   f20;
    float value;
};
float MovementParameters_GetDeceleration(Self140023420* self) { return self->value; }
}   // namespace f4m_140023420

// @f4 0x140023430
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::GetDefaultTypeName   ipackagedata.h:148
namespace f4m_140023430 {
extern uint8_t kPackageDataIntTypeName_f[];

// Returns the address of a static object.
void* BGSPackageDataTypeCheck_GetDefaultTypeName()
{
    return kPackageDataIntTypeName_f;
}
}   // namespace f4m_140023430

// @f4 0x140023440
// TESForm::GetDeleted   tesform.h:581
namespace f4m_140023440 {
struct Record_140023440
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetDeleted(const Record_140023440* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140023440

// @f4 0x140023450
// BSPathingRequest::GetDestination   bspathingrequest.h:137
namespace f4m_140023450 {
struct Object_140023450
{
    uint8_t unk00[0x58];
    uint8_t value; // 0x58
};

// Returns the address of the member at offset 0x58.
uint8_t* BSPathingRequest_GetDestination(Object_140023450* object)
{
    return &object->value;
}
}   // namespace f4m_140023450

// @f4 0x140023460
// TESForm::GetDisabled   tesform.h:614
namespace f4m_140023460 {
struct Record_140023460
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};

unsigned char TESForm_GetDisabled(const Record_140023460* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 11);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace f4m_140023460

// @f4 0x140023470
// TESForm::GetDisabledOrDeleted   tesform.h:619
namespace f4m_140023470 {
class TESFileArray;
bool TESForm_GetDisabledOrDeleted(const TESForm* form)
{
    const uint8_t disabled = static_cast<uint8_t>(form->iFormFlags >> 11);
    const uint8_t deleted = static_cast<uint8_t>(form->iFormFlags >> 5);
    return (disabled & 1) || (deleted & 1);
}
}   // namespace f4m_140023470

// @f4 0x140023490
// BSPathingSolution::GetFirstNode   bspathingsolution.h:573
namespace f4m_140023490 {
// BSPathingSolution_GetFirstNode: small accessor; the real name is unknown (Q9).
// The object stores an entries pointer at +0x90 and a 32-bit count/flag at +0xA0.
// The accessor yields the pointer only when that count/flag is non-zero.
struct EntryHolder {
    uint8_t preceding[0x90];   // +0x00: earlier fields, not used here
    void* entries;             // +0x90
    uint64_t gap;              // +0x98: intervening field
    uint32_t count;            // +0xA0
};

void* BSPathingSolution_GetFirstNode(EntryHolder* self)
{
    if (self->count == 0)
        return nullptr;
    return self->entries;
}
}   // namespace f4m_140023490

// @f4 0x1400234b0
// Actor::GetFlag   actor.h:2961
namespace f4m_1400234b0 {
// The object holding the bit field tested here.  src: reasoned name
struct FlagHolder {
    char pad000[0x43c];
    uint32_t bits;  // +0x43c
};

// Tells whether the given bit of the holder's field is set.  src: reasoned name
bool IsBitSet(FlagHolder* self, uint32_t bit)
{
    if (self->bits & (1u << bit))
        return true;

    return false;
}
}   // namespace f4m_1400234b0

// @f4 0x1400234c0
// TESForm::GetFormID   tesform.h:903
namespace f4m_1400234c0 {
// Object read by this accessor: the word of interest sits at 0x14.
struct Source14
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

uint32_t TESForm_GetFormID(Source14* self)
{
    return self->unk14;
}
}   // namespace f4m_1400234c0

// @f4 0x1400234d0
// CFilter::GetGroup   bhkcollisionfilter.h:149
namespace f4m_1400234d0 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int CFilter_GetGroup(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_1400234d0

// @f4 0x1400234e0
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetHandle   bspointerhandlemanager.h:534
namespace f4m_1400234e0 {
extern "C" int BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(void* self);

struct Arg {
    char pad[0x28];
    int flags;
};

int* BSPointerHandleManagerInterface_GetHandle(int* out, Arg* arg)
{
    if (arg && (arg->flags & 0x3ff) == 0) {
        *out = BSUntypedPointerHandle_hNull;
        return out;
    }
    BSPointerHandleManagerInterface_CreateHandle(out);
    return out;
}
}   // namespace f4m_1400234e0

// @f4 0x140023560
// MovementParameters::GetMaxSpeed   movementparameters.h:90
namespace f4m_140023560 {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float MovementParameters_GetMaxSpeed();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::MovementParameters_GetMaxSpeed() {
    return unk1C;
}
}   // namespace f4m_140023560

// @f4 0x140023570
// IMovementState::GetMovementSpeed   imovementstate.h:95
namespace f4m_140023570 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void IMovementState_GetMovementSpeed(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_140023570

// @f4 0x140023580
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:236
namespace f4m_140023580 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeFollowerInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeFollowerInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSTScatterTableKernel_GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntryKernel::BSTScatterTableKernel_GetNewEntry(BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeFollowerInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140023580

// @f4 0x1400235e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:236
namespace f4m_1400235e0 {
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, RangeLeaderInfo*>: one slot of the hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>> and values RangeLeaderInfo*: the counts of a hash table.
struct BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSTScatterTableKernel_GetNewEntry_2(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entries)
{
    BSPointerHandleActorBSUntypedPointerHandle215RangeLeaderInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1400235e0

// @f4 0x1400236c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::GetParamRequired   bgsprocedure.h:354
namespace f4m_1400236c0 {
// One 24-byte entry of a static table; its first byte is a flag.
struct TableEntry1400236c0 {
    uint8_t flag;
    uint8_t unk01[7];
    void* unk08;
    void* unk10;
};

extern TableEntry1400236c0 DAT_1436cc150[];

struct TableOwner1400236c0 {
    uint8_t BGSProcedureTyped_GetParamRequired(uint32_t index);
};

// Returns the flag of a table entry.
uint8_t TableOwner1400236c0::BGSProcedureTyped_GetParamRequired(uint32_t index)
{
    return DAT_1436cc150[index].flag;
}
}   // namespace f4m_1400236c0

// @f4 0x1400236e0
// IMovementState::GetPathingLocation   imovementstate.h:92
namespace f4m_1400236e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void IMovementState_GetPathingLocation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_1400236e0

// @f4 0x1400236f0
// BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1400236f0 {
// Object read by this accessor: the pointer it holds sits at 0.
struct Source00
{
    void* unk00;
};

void* BSTSmartPointer_GetPtr(Source00* self)
{
    return self->unk00;
}
}   // namespace f4m_1400236f0

// @f4 0x140023700
// BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_140023700 {
// Object read by this accessor: the pointer it holds sits at 0.
struct RawHolder
{
    void* unk00;
};

void* BSTSmartPointer_GetPtr_2(RawHolder* self)
{
    return self->unk00;
}
}   // namespace f4m_140023700

// @f4 0x140023710
// GetPtr   bstsmartpointer.h:74
namespace f4m_140023710 {
// Object read by this accessor: the pointer it holds sits at 0.
struct PointerField
{
    void* unk00;
};

void* GetPtr_f(PointerField* self)
{
    return self->unk00;
}
}   // namespace f4m_140023710

// @f4 0x140023720
// MovementParameters::GetRotationSpeedMult   movementparameters.h:102
namespace f4m_140023720 {
struct Value
{
    uint32_t elements[3];
};

struct Source
{
    char prefix[16];
    Value value;
};

void MovementParameters_GetRotationSpeedMult(const Source* source, Value* destination)
{
    *destination = source->value;
}
}   // namespace f4m_140023720

// @f4 0x140023740
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:460
namespace f4m_140023740 {
// src: PC_PDB_2019 0x140023740

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_HandleEntries_2[];

// Owns the slot table BSPointerHandleManager_HandleEntries_2; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries_2[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<Actor*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140023740

// @f4 0x140023870
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:427
namespace f4m_140023870 {
struct TESForm {
    virtual ~TESForm();
    uint8_t baseFormBytes[0x18];
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCountAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refCountAndHandle);
    }

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    uint32_t GetHandleEntryIndex() const {
        return static_cast<uint32_t>(refCountAndHandle) >> 11;
    }
};

struct TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct HandleEntry {
    uint32_t flags;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_HandleEntries_2[];

template <class T>
class NiPointer {
public:
    T* ptr;

    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = nullptr;
            old->DecRefCount();
        }
    }

    NiPointer& operator=(T* rhs) {
        if (ptr != rhs) {
            T* old = ptr;
            if (rhs) {
                rhs->IncRefCount();
            }
            ptr = rhs;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectRefHandle {
    uint32_t value;

    // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer  // src: reasoned
    bool BSPointerHandleManagerInterface_GetSmartPointer_2(NiPointer<TESObjectREFR>& outRef) const;
};

bool ObjectRefHandle::BSPointerHandleManagerInterface_GetSmartPointer_2(NiPointer<TESObjectREFR>& outRef) const {
    uint32_t raw = value;
    if (raw != 0) {
        uint32_t index = raw & 0x1FFFFFu;
        uint32_t age = raw & 0x03E00000u;
        const HandleEntry& entry = BSPointerHandleManager_HandleEntries_2[index];
        outRef = static_cast<TESObjectREFR*>(entry.object);

        uint32_t flags = entry.flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x03E00000u) != age ||
            outRef.ptr->GetHandleEntryIndex() != index) {
            outRef.Reset();
        }
    } else {
        outRef = nullptr;
    }
    return outRef.ptr != nullptr;
}
}   // namespace f4m_140023870

// @f4 0x140023a30
// MovementParameters::GetType   movementparameters.h:135
namespace f4m_140023a30 {
extern int DAT_1458ceaf0;
void BSCRC32_GenerateCRC_3(void*, const char*, int, int);

int MovementParameters_GetType()
{
    if (DAT_1458ceaf0 == 0)
    {
        BSCRC32_GenerateCRC_3(&DAT_1458ceaf0, "MovementParameters", 0, 0);
    }
    return DAT_1458ceaf0;
}
}   // namespace f4m_140023a30

// @f4 0x140023a70
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::GetTypeName   ipackagedata.h:143
namespace f4m_140023a70 {
// Static data object of the package data type check.
extern uint8_t kPackageDataIntTypeName_f[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataInt>, virtual slot 1)
struct BGSPackageDataTypeCheck140023a70 {
    void* BGSPackageDataTypeCheck_GetTypeName();
};

// Returns the address of the static type data.
void* BGSPackageDataTypeCheck140023a70::BGSPackageDataTypeCheck_GetTypeName()
{
    return kPackageDataIntTypeName_f;
}
}   // namespace f4m_140023a70

// @f4 0x140023a80
// BSNavmeshTriangle::GetVert   bsnavmeshtriangle.h:375
namespace f4m_140023a80 {
unsigned short BSNavmeshTriangle_GetVert(const unsigned short* values, unsigned int index)
{
    return values[index];
}
}   // namespace f4m_140023a80

// @f4 0x140023a90
// BSNavmesh::GetVertex   bsnavmesh.inl:33
namespace f4m_140023a90 {
// Private stand-in (Q5 debt): owner of triple-int records behind a header.
struct TriplesOwner {
    char pad0000[0x10];
    int (*records)[3];           // 0x10
};

// Addresses the record at the given index.
int* BSNavmesh_GetVertex(TriplesOwner* self, unsigned short index)
{
    return &self->records[index][0];
}
}   // namespace f4m_140023a90

// @f4 0x140023aa0
// Main::GetWorldSceneGraph   main.h:228
namespace f4m_140023aa0 {
// Global pointer this accessor returns.
extern void* Main_spWorldRoot;

// Returns the global pointer.
void* Main_GetWorldSceneGraph()
{
    return Main_spWorldRoot;
}
}   // namespace f4m_140023aa0

// @f4 0x140023ab0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::HandleUnderflow   bstbtree.h:800
namespace f4m_140023ab0 {
struct Setting;

struct SettingTreeEntry {
    const char *name;
    Setting *setting;
};

struct SettingTreeNode {
    SettingTreeEntry entries[4];
    SettingTreeNode *branches[5];
    unsigned count;

    void copy(unsigned dest, const SettingTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(SettingTreeEntry) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(SettingTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct SettingTree {
    SettingTreeNode *root;
    void *storage;
    SettingTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the setting collection tree.
    void RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node, unsigned &underflow, unsigned index);
};

void SettingTree::RestoreUnderflow(SettingTreeNode *parent, SettingTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        SettingTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 1) / 2;
        node->copy(1, parent, index, 1);
        node->branches[2] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 2, (transfer - 1) * sizeof(SettingTreeEntry),
                         right->entries, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(node->branches + 3, (transfer - 1) * sizeof(SettingTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(SettingTreeEntry),
                         right->entries + transfer, remain * sizeof(SettingTreeEntry));
                memmove_s(right->branches + 1, remain * sizeof(SettingTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(SettingTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 1;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(2, right, 0, 2);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(SettingTreeEntry),
                         parent->entries + index + 1, (count - index) * sizeof(SettingTreeEntry));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(SettingTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(SettingTreeNode *));
            }
            parent->count = count;
            node->count = 4;
            underflow = count < 2;
        }
    } else {
        --index;
        SettingTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 1) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 1);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(SettingTreeEntry),
                         left->entries + firstMoved, (transfer - 1) * sizeof(SettingTreeEntry));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(SettingTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(SettingTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 1;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(2, parent, index, 1);
            left->copy(3, node, 0, 1);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 4;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 2;
        }
    }
}
}   // namespace f4m_140023ab0

// @f4 0x140023fe0
// BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >::Hash   bstscattertable.h:1634
namespace f4m_140023fe0 {
extern "C" int BSCRC32_GenerateCRC_2(int* out, int val, void* arg);

int BSTScatterTableDefaultHashPolicy_Hash(void* a, int* p)
{
    int result;
    BSCRC32_GenerateCRC_2(&result, *p, nullptr);
    return result;
}
}   // namespace f4m_140023fe0

// @f4 0x1400240b0
// SettingT<GameSettingCollection>::InitCollection   setting.h:1137
namespace f4m_1400240b0 {
struct MemoryManager;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, int alignment, int flags);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void* GameSettingCollection_ctor(void* memory);
extern void* SettingT_pCollection;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void SettingT_InitCollection() {
    if (SettingT_pCollection == 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x138, 0, 0);
        if (memory != 0) {
            SettingT_pCollection = GameSettingCollection_ctor(memory);
        } else {
            SettingT_pCollection = 0;
        }
    }
}
}   // namespace f4m_1400240b0

// @f4 0x140024120
// SettingT<INISettingCollection>::InitCollection   setting.h:1137
namespace f4m_140024120 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* SettingT_pCollection_2;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, uint32_t, uint32_t, uint32_t);

class INISettingCollection {
public:
    virtual void anchor() {}
    uint8_t f8;
    char pad9[0x107];
    void* f110;
    void* f118;
    void* f120;
};

void SettingT_InitCollection_2()
{
    if (SettingT_pCollection_2)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    INISettingCollection* p = (INISettingCollection*)MemoryManager_Allocate(&DAT_1438cc980, 0x128, 0, 0);
    if (p) {
        p->f110 = nullptr;
        p->f8 = 0;
        p->f118 = nullptr;
        p->f120 = nullptr;
        p->INISettingCollection::INISettingCollection();
        SettingT_pCollection_2 = p;
    } else {
        SettingT_pCollection_2 = nullptr;
    }
}
}   // namespace f4m_140024120

// @f4 0x1400241b0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1400241b0 {
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

void BSTArray_InitialReserve(void* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x10, &functor, count, 0x1c);
}
}   // namespace f4m_1400241b0

// @f4 0x140024230
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140024230 {
struct Arr {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(void*, void*, void*, uint32_t, uint32_t, uint32_t);
void BSPathingNode_ctor(void*, void*);

bool BSTArray_Insert(Arr* self, uint32_t index, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    bool ok = BSTArrayBase_InsertUninitialized(&self->base, &functor, self->data, self->capacity, index, 0x48);
    if (ok) {
        void* p = (char*)self->data + (uint64_t)index * 72;
        if (p)
            BSPathingNode_ctor(p, value);
    }
    return ok;
}
}   // namespace f4m_140024230

// @f4 0x1400242c0
// BSPathingSolution::InsertPathingNode   bspathingsolution.h:427
namespace f4m_1400242c0 {
extern "C" uint8_t BSTArray_Insert(void* p);
uint32_t BSPathingSolution_InsertPathingNode(void* self)
{
    return (uint32_t)BSTArray_Insert((char*)self + 0x90);
}
}   // namespace f4m_1400242c0

// @f4 0x1400242e0
// BSTArray<BSPathingNode,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1400242e0 {
extern "C" uint32_t BSTArrayBase_InsertUninitialized(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* items,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: BSTArrayHeapAllocator insertion wrapper
uint32_t InsertUninitialized72(BSTArrayHeapAllocator* allocator, uint32_t index)
{
    const uint32_t capacity = allocator->capacity;
    void* const items = allocator->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    return BSTArrayBase_InsertUninitialized(
        reinterpret_cast<BSTArrayBase*>(allocator + 1),
        functor, items, capacity, index, 0x48);
}
}   // namespace f4m_1400242e0

// @f4 0x140024370
// Actor::IsOnMount   actor.h:2411
namespace f4m_140024370 {
struct ExtraData;
struct ExtraDataRecords
{
    ExtraData* first;
    ExtraData** tailLink;
    const uint8_t* typeBits;
};

struct ExtraDataReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraDataList
{
    void* dispatch;
    ExtraDataRecords records;
    ExtraDataReadLock lock;
};

void BSReadWriteLock_LockForRead(ExtraDataReadLock* lock);
void BSReadWriteLock_UnlockRead(ExtraDataReadLock* lock);
bool BaseExtraList_HasExtra(const ExtraDataRecords* records, uint8_t type);

struct ExtraDataReadScope
{
    ExtraDataReadLock* lock;

    void Enter(ExtraDataReadLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Actor
{
    std::aligned_storage<0x100, 8>::type referenceState;
    ExtraDataList* extraData;
    std::aligned_storage<0x334, 4>::type actorState;
    uint32_t flags;

    bool SkipExtraDataCheck() const { return (flags >> 1) & 1; }
};

bool Actor_IsOnMount(const Actor* actor)
{
    if (!actor->SkipExtraDataCheck())
    {
        ExtraDataList* extraData = actor->extraData;
        ExtraDataReadScope scope;
        scope.Enter(reinterpret_cast<ExtraDataReadLock*>(
            reinterpret_cast<uintptr_t>(extraData) + offsetof(ExtraDataList, lock)));
        const bool present = BaseExtraList_HasExtra(&extraData->records, 0xa9);
        scope.Leave();
        if (present)
            return true;
    }
    return false;
}
}   // namespace f4m_140024370

// @f4 0x1400243e0
// Actor::IsSneaking   actor.h:708
namespace f4m_1400243e0 {
struct ActorState
{
    const void* vtable;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

struct Actor
{
    uint8_t actorHeader[0x128];
    ActorState state;
};

bool ActorState_DoGetMoveModeBits(const ActorState* state, uint16_t mask);
bool PowerArmor_QActorInPowerArmor(Actor* actor);
bool Actor_IsOnMount(Actor* actor);

bool Actor_IsSneaking(Actor* actor)
{
    if ((actor->state.actionFlags & 0x3800) == 0x800 &&
        (!ActorState_DoGetMoveModeBits(&actor->state, 0x400) || PowerArmor_QActorInPowerArmor(actor)) &&
        !Actor_IsOnMount(actor))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1400243e0

// @f4 0x1400244d0
// BSSpinLock::Lock   bsspinlock.h:87
namespace f4m_1400244d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
// BSSpinLock::Lock
void BSSpinLock_Lock(BSSpinLock* lock, const char* formal)
{
    unsigned long currentThreadId;

    currentThreadId = GetCurrentThreadId();
    if (lock->owningThread == currentThreadId) {
        _InterlockedIncrement((long*)&lock->lockCount);
    } else {
        unsigned int spinCount = 0;
        while (_InterlockedCompareExchange((long*)&lock->lockCount, 1, 0) != 0) {
            unsigned long sleepMs;
            if (spinCount < 0x2710) {
                ++spinCount;
                sleepMs = 0;
            } else {
                sleepMs = 1;
            }
            Sleep(sleepMs);
        }
        lock->owningThread = (unsigned int)currentThreadId;
        _mm_mfence();
    }
}
}   // namespace f4m_1400244d0

// @f4 0x140024550
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140024550 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMovementMessageUpdateRequestImmediate*));
}
}   // namespace f4m_140024550

// @f4 0x140024580
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140024580 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleActorBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140024580

// @f4 0x1400245b0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::MoveLeft   bstbtree.h:934
namespace f4m_1400245b0 {
// One key/value pair of the settings B-tree: an interned name and the setting it names (16 bytes). Setting.h does not
// declare SettingCollectionMap<Setting>::Entry yet, so this stands in for that nested type.
struct SettingCollectionMapEntry
{
    BSFixedString key;    // 0x00
    Setting*      value;  // 0x08
};

// Arena allocator the settings tree allocates its nodes from (an empty policy class).
struct BSTObjectArenaHeapAlloc
{
};

// Policy of a B-tree over the settings. A node holds four entries, one child pointer more than entries, then the
// number of entries in use.
template <class Key, class T, class Entry, class Allocator, unsigned int ulNodeSize, unsigned int ulNodeLevelCount>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry        entries[4];       // 0x00
        Node*        children[5];      // 0x40
        unsigned int uiUsedEntries;    // 0x68
    };

private:
    static void MoveLeft(Node* apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount);
};

// Moves auiCount entries, and the child pointers that follow them, from index auiStart to index auiDest of the node.
// src: PC_PDB_2019 0x1400245b0
template <class Key, class T, class Entry, class Allocator, unsigned int ulNodeSize, unsigned int ulNodeLevelCount>
void BSTBTreePolicy<Key, T, Entry, Allocator, ulNodeSize, ulNodeLevelCount>::MoveLeft(Node* apNode, unsigned int auiDest, unsigned int auiStart, unsigned int auiCount)
{
    // Q14: the distance lives in a local; the game's code holds that value from the entry on (MoveRight is built the same way).
    const unsigned int uiDistance = auiStart - auiDest;
    if (uiDistance && auiCount)
    {
        memmove_s(&apNode->entries[auiDest], sizeof(Entry) * auiCount, &apNode->entries[auiStart], sizeof(Entry) * auiCount);
        memmove_s(&apNode->children[auiDest] + 1, sizeof(Node*) * auiCount, &apNode->children[auiStart] + 1, sizeof(Node*) * auiCount);
    }
}

// The settings tree is built on this policy.
typedef BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMapEntry, BSTObjectArenaHeapAlloc, 128, 0> SettingTreePolicy;
template class BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMapEntry, BSTObjectArenaHeapAlloc, 128, 0>;
}   // namespace f4m_1400245b0

// @f4 0x140024650
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::MoveRight   bstbtree.h:916
namespace f4m_140024650 {
// One key/value pair of the settings B-tree: an interned name and the setting it names (16 bytes). Setting.h does not
// declare SettingCollectionMap<Setting>::Entry yet, so this stands in for that nested type.
struct SettingCollectionMapEntry
{
    BSFixedString key;    // 0x00
    Setting*      value;  // 0x08
};

// Arena allocator the settings tree allocates its nodes from (an empty policy class).
struct BSTObjectArenaHeapAlloc
{
};

// Policy of a B-tree over the settings. A node holds four entries, one child pointer more than entries, then the
// number of entries in use.
template <class Key, class T, class Entry, class Allocator, unsigned int ulNodeSize, unsigned int ulNodeLevelCount>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry        entries[4];       // 0x00
        Node*        children[5];      // 0x40
        unsigned int uiUsedEntries;    // 0x68
    };

private:
    static void MoveRight(Node* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
};

// Moves auiCount entries, and the child pointers that follow them, from index auiStart to index auiDest of the node.
// src: PC_PDB_2019 0x140024650
template <class Key, class T, class Entry, class Allocator, unsigned int ulNodeSize, unsigned int ulNodeLevelCount>
void BSTBTreePolicy<Key, T, Entry, Allocator, ulNodeSize, ulNodeLevelCount>::MoveRight(Node* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    // Q14: the distance lives in a local; the game's code holds that value from the entry on (MoveLeft is built the same way).
    const unsigned int uiDistance = auiDest - auiStart;
    if (uiDistance && auiCount)
    {
        memmove_s(&apNode->entries[auiDest], sizeof(Entry) * auiCount, &apNode->entries[auiStart], sizeof(Entry) * auiCount);
        memmove_s(&apNode->children[auiDest] + 1, sizeof(Node*) * auiCount, &apNode->children[auiStart] + 1, sizeof(Node*) * auiCount);
    }
}

// The settings tree is built on this policy.
typedef BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMapEntry, BSTObjectArenaHeapAlloc, 128, 0> SettingTreePolicy;
template class BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMapEntry, BSTObjectArenaHeapAlloc, 128, 0>;
}   // namespace f4m_140024650

// @f4 0x1400246f0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1400246f0 {
extern "C" __declspec(dllimport) int memcpy_s(void*, size_t, const void*, size_t);

void BSTBTreePolicy_MoveToNode(void* base, uint32_t dest, void* src, uint32_t srcIdx, uint32_t count)
{
    if (count == 0)
        return;
    uint64_t n1 = (uint64_t)count * 16;
    memcpy_s((char*)base + (uint64_t)dest * 16, n1,
             (char*)src + (uint64_t)srcIdx * 16, n1);
    uint64_t n2 = (uint64_t)count * 8;
    memcpy_s((char*)base + (uint64_t)dest * 8 + 0x48, n2,
             (char*)src + (uint64_t)srcIdx * 8 + 0x48, n2);
}
}   // namespace f4m_1400246f0

// @f4 0x1400247e0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1400247e0 {
struct PoolEntry
{
    PoolEntry*& NextFree()
    {
        return *reinterpret_cast<PoolEntry**>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

struct EntryPool
{
    uint32_t allocationFlags;
    uint32_t allocatedUnits;
    void* blocks;
    PoolEntry* freeList;
};

PoolEntry* BSTObjectArenaHeapAlloc_Allocate(EntryPool* pool, size_t size);

PoolEntry* BSTBTreePolicy_NewNode(EntryPool* pool)
{
    PoolEntry* entry = pool->freeList;
    if (entry)
    {
        pool->freeList = entry->NextFree();
    }
    else
    {
        entry = BSTObjectArenaHeapAlloc_Allocate(pool, 0x80);
        pool->allocatedUnits += 4;
    }

    entry->NextFree() = 0;
    entry->UsedCount() = 0;
    return entry;
}
}   // namespace f4m_1400247e0

// @f4 0x140024890
// SettingCollection<Setting>::Open   setting.h:376
namespace f4m_140024890 {
class Setting;
template <class T> class SettingCollection;

// src: RTTI and CommonLibF4, SettingCollection<Setting>::Open, slot 5.
extern "C" bool SettingCollection_Open(SettingCollection<Setting>*, bool /* write */)
{
    return false;
}
}   // namespace f4m_140024890

// @f4 0x1400248a0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1400248a0 {
struct Owner1400248a0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEnd();
};

// Returns the address of the member block at offset 0x100.
void* Owner1400248a0::BSTObjectArena_PageEnd()
{
    return unk100;
}
}   // namespace f4m_1400248a0

// @f4 0x1400248b0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1400248b0 {
struct Owner1400248b0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_PageEndT();
};

// Returns the address of the member block at offset 0x100.
void* Owner1400248b0::BSTObjectArena_PageEndT()
{
    return unk100;
}
}   // namespace f4m_1400248b0

// @f4 0x1400248c0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_1400248c0 {
// A read-only word at offset 8.
struct DwordAt08
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArray_QAllocSize(DwordAt08* self)
{
    return self->unk08;
}
}   // namespace f4m_1400248c0

// @f4 0x1400248d0
// BSTArrayHeapAllocator::QAllocSize   bstarray.h:875
namespace f4m_1400248d0 {
// A read-only word at offset 8 (distinct from the DwordAt08 type already in this unit).
struct DwordAt08B
{
    void* unk00;      // 00
    uint32_t unk08;   // 08
};

uint32_t BSTArrayHeapAllocator_QAllocSize(DwordAt08B* self)
{
    return self->unk08;
}
}   // namespace f4m_1400248d0

// @f4 0x1400248e0
// TESRace::QAngleTolerance   tesrace.h:542
namespace f4m_1400248e0 {
struct Obj {
    char m_pad_0x0[0x1d4];
    float m_value;
};

float TESRace_QAngleTolerance(Obj* self) { return self->m_value; }
}   // namespace f4m_1400248e0

// @f4 0x1400248f0
// BSTArrayHeapAllocator::QBuffer   bstarray.inl:1546
namespace f4m_1400248f0 {
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* BSTArrayHeapAllocator_QBuffer(SlotObject* self)
{
    return self->unk00;
}
}   // namespace f4m_1400248f0

// @f4 0x140024900
// SettingT<GameSettingCollection>::QCollection   setting.h:1131
namespace f4m_140024900 {
extern void* SettingT_pCollection;
void SettingT_InitCollection();

void* SettingT_QCollection()
{
    SettingT_InitCollection();
    return SettingT_pCollection;
}
}   // namespace f4m_140024900

// @f4 0x140024920
// SettingT<INISettingCollection>::QCollection   setting.h:1131
namespace f4m_140024920 {
extern void* SettingT_pCollection_2;
void SettingT_InitCollection_2();

void* SettingT_QCollection_2()
{
    SettingT_InitCollection_2();
    return SettingT_pCollection_2;
}
}   // namespace f4m_140024920

// @f4 0x1400249a0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::QExpectedParamName   bgsprocedure.h:342
namespace f4m_1400249a0 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo kProcedureRangeParamTypes_f[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName(const void* object, uint32_t index)
{
    return kProcedureRangeParamTypes_f[index].name;
}
}   // namespace f4m_1400249a0

// @f4 0x1400249c0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::QExpectedParamType   bgsprocedure.h:336
namespace f4m_1400249c0 {
extern void* DAT_1436cc148[1];

void* BGSProcedureTyped_QExpectedParamType(void* self, uint32_t idx)
{
    return DAT_1436cc148[(uint64_t)idx * 3];
}
}   // namespace f4m_1400249c0

// @f4 0x1400249e0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::QExpectedParamTypeName   bgsprocedure.h:348
namespace f4m_1400249e0 {
struct ProcedureParameterType
{
    virtual ~ProcedureParameterType();
    virtual const void* GetTypeInfo() const;
};

struct ProcedureParameterInfo
{
    const ProcedureParameterType* type;
    const char* name;
    const void* defaultValue;
};

extern const ProcedureParameterInfo DAT_1436cc148[];

struct RangeProcedure
{
    const void* BGSProcedureTyped_QExpectedParamTypeName(uint32_t parameterIndex) const;
};

const void* RangeProcedure::BGSProcedureTyped_QExpectedParamTypeName(uint32_t parameterIndex) const
{
    return DAT_1436cc148[parameterIndex].type->GetTypeInfo();
}
}   // namespace f4m_1400249e0

// @f4 0x140024a00
// TESObjectREFR::QExtra   tesobjectrefr.h:674
namespace f4m_140024a00 {
struct Owner140024a00 {
    uint8_t unk000[0x100];
    void* unk100;

    void* TESObjectREFR_QExtra();
};

// Returns the pointer stored at offset 0x100.
void* Owner140024a00::TESObjectREFR_QExtra()
{
    return unk100;
}
}   // namespace f4m_140024a00

// @f4 0x140024a10
// BSPathingRequest::QGoal   bspathingrequest.h:281
namespace f4m_140024a10 {
struct Object_140024a10
{
    uint8_t unk00[0x48];
    uint8_t value; // 0x48
};

// Returns the address of the member at offset 0x48.
uint8_t* BSPathingRequest_QGoal(Object_140024a10* object)
{
    return &object->value;
}
}   // namespace f4m_140024a10

// @f4 0x140024a20
// BSTSingletonExplicit<BSPathing>::QInstance   bstsingleton.h:336
namespace f4m_140024a20 {
extern void* DAT_1458ceb18;

// Returns the pointer stored in the global DAT_1458ceb18.
void* BSTSingletonExplicit_QInstance()
{
    return DAT_1458ceb18;
}
}   // namespace f4m_140024a20

// @f4 0x140024a30
// BSTSingletonSDM<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140024a30 {
extern void* DAT_1458ceb20;

// Returns the pointer stored in the global DAT_1458ceb20.
void* BSTSingletonSDM_QInstance()
{
    return DAT_1458ceb20;
}
}   // namespace f4m_140024a30

// @f4 0x140024a40
// BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140024a40 {
extern void* DAT_1458ceb30;

// Returns the pointer stored in the global DAT_1458ceb30.
void* BSTSingletonSDM_QInstance_2()
{
    return DAT_1458ceb30;
}
}   // namespace f4m_140024a40

// @f4 0x140024a50
// BSTSingletonSDM<PlayerCamera,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_140024a50 {
extern void* DAT_1458ceb28;

// Returns the pointer stored in the global DAT_1458ceb28.
void* BSTSingletonSDM_QInstance_3()
{
    return DAT_1458ceb28;
}
}   // namespace f4m_140024a50

// @f4 0x140024a60
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::QInstance   bstsingleton.h:138
namespace f4m_140024a60 {
extern void* DAT_1458ceb20;

// Returns the pointer stored in the global DAT_1458ceb20.
void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1458ceb20;
}
}   // namespace f4m_140024a60

// @f4 0x140024a70
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::QInstance   bstsingleton.h:138
namespace f4m_140024a70 {
extern void* DAT_1458ceb30;

// Returns the pointer stored in the global DAT_1458ceb30.
void* BSTSingletonSDMBase_QInstance_2()
{
    return DAT_1458ceb30;
}
}   // namespace f4m_140024a70

// @f4 0x140024a80
// BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstance   bstsingleton.h:138
namespace f4m_140024a80 {
extern void* DAT_1458ceb28;

// Returns the pointer stored in the global DAT_1458ceb28.
void* BSTSingletonSDMBase_QInstance_3()
{
    return DAT_1458ceb28;
}
}   // namespace f4m_140024a80

// @f4 0x140024a90
// BSTSingletonSDMBase<BSTSDMTraits<BGSRangeFormationsSingleton,BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140024a90 {
extern void* DAT_1458ceb20;

// Returns the address of the global slot DAT_1458ceb20.
void** BSTSingletonSDMBase_QInstancePtr()
{
    return &DAT_1458ceb20;
}
}   // namespace f4m_140024a90

// @f4 0x140024aa0
// BSTSingletonSDMBase<BSTSDMTraits<MenuTopicManager,BSTSingletonSDMOpStaticBuffer<MenuTopicManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140024aa0 {
extern void* DAT_1458ceb30;

// Returns the address of the global slot DAT_1458ceb30.
void** BSTSingletonSDMBase_QInstancePtr_2()
{
    return &DAT_1458ceb30;
}
}   // namespace f4m_140024aa0

// @f4 0x140024ab0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,BSTSingletonSDMOpStaticBuffer<PlayerCamera> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_140024ab0 {
extern void* DAT_1458ceb28;

// Returns the address of the global slot DAT_1458ceb28.
void** BSTSingletonSDMBase_QInstancePtr_3()
{
    return &DAT_1458ceb28;
}
}   // namespace f4m_140024ab0

// @f4 0x140024ac0
// BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::QInstanceS   ipackagedata.h:153
namespace f4m_140024ac0 {
class BGSPackageDataInt {};
template <class A, class B>
class BGSPackageDataTypeCheck {
public:
    virtual void anchor() {}
};

extern uint32_t DAT_1458ceb10;
extern void* DAT_1458ceb08;
extern char QInstanceS_2_destroy_Instance;
void atexit_f(void*);

void* BGSPackageDataTypeCheck_QInstanceS()
{
    uint32_t f = DAT_1458ceb10;
    if ((f & 1) == 0) {
        DAT_1458ceb10 = f | 1;
        BGSPackageDataTypeCheck<BGSPackageDataInt, BGSPackageDataInt> tmp;
        DAT_1458ceb08 = *(void**)&tmp;
        atexit_f(&QInstanceS_2_destroy_Instance);
    }
    return &DAT_1458ceb08;
}
}   // namespace f4m_140024ac0

// @f4 0x140024ce0
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::QType   bgsprocedure.h:313
namespace f4m_140024ce0 {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes> {
public:
    virtual const BSFixedString& BGSProcedureTyped_QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::BGSProcedureTyped_QType() const
{
    return BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140024ce0

// @f4 0x140024cf0
// BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::QType   bgstypeditem.h:46
namespace f4m_140024cf0 {
extern char BGSTypedItem_TypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BGSTypedItem_QType() const;
};

const void* BGSProcedureRangeExecState::BGSTypedItem_QType() const
{
    return &BGSTypedItem_TypeName;
}
}   // namespace f4m_140024cf0

// @f4 0x140024d00
// BGSPackageDataBasicTemplate<IPackageData,int,kPackageDataIntTypeName,&iPackageDataIntDefault>::QTypeS   bgsnamedpackagedata.h:383
namespace f4m_140024d00 {
extern void* kPackageDataIntTypeName_f;

// Returns the address of the global slot kPackageDataIntTypeName_f.
void** BGSPackageDataBasicTemplate_QTypeS()
{
    return &kPackageDataIntTypeName_f;
}
}   // namespace f4m_140024d00

// @f4 0x140024d10
// BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::QTypeS   bgsprocedure.h:314
namespace f4m_140024d10 {
extern void* BGSProcedureTyped_ProcedureTypeName;

// Returns the address of the global slot BGSProcedureTyped_ProcedureTypeName.
void** BGSProcedureTyped_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName;
}
}   // namespace f4m_140024d10

// @f4 0x140024d20
// HandleDetail::AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *>::QValue   handletypes.h:118
namespace f4m_140024d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d20

// @f4 0x140024d30
// HandleDetail::AsKeyStorage<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *>::QValue   handletypes.h:118
namespace f4m_140024d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* HandleDetail_AsKeyStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d30

// @f4 0x140024d40
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140024d40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d40

// @f4 0x140024d50
// BSTScatterTableEntry<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140024d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140024d50

// @f4 0x140024d60
// SettingCollectionMap<Setting>::Entry::QValue   setting.h:622
namespace f4m_140024d60 {
struct Object_140024d60
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t SettingCollectionMap_Entry_QValue(const Object_140024d60* object)
{
    return object->value;
}
}   // namespace f4m_140024d60

// @f4 0x140024d70
// BSNavmesh::QWaypoints   bsnavmesh.h:475
namespace f4m_140024d70 {
// Returns the address of the member that starts 0x1F0 bytes into the object.
void* BSNavmesh_QWaypoints(uint8_t* object)
{
    return object + 0x1F0;
}
}   // namespace f4m_140024d70

// @f4 0x140024d80
// BSTSingletonExplicit<BSPathing>::QinstancePtr   bstsingleton.h:306
namespace f4m_140024d80 {
extern void* DAT_1458ceb18;

// Returns the address of the global slot DAT_1458ceb18.
void** BSTSingletonExplicit_QinstancePtr()
{
    return &DAT_1458ceb18;
}
}   // namespace f4m_140024d80

// @f4 0x140024d90
// RandomFloatTwoPi   bsrandom.h:101
namespace f4m_140024d90 {
namespace BSRandom
{
    float FloatTwoPi();
}

// src: PC_PDB_2019 0x140024d90
float RandomFloatTwoPi()
{
    return BSRandom::FloatTwoPi();
}
}   // namespace f4m_140024d90

// @f4 0x140024da0
// BSPathingStream::Trait<float>::Read   bspathingstream.h:314
namespace f4m_140024da0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void BSPathingStream_Trait_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_140024da0

// @f4 0x140024db0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount> >::Read   bspathingstream.h:326
namespace f4m_140024db0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSPathingStream_Trait_Read_2(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_140024db0

// @f4 0x140024dc0
// BSPathingStream::Trait<BSPathingLocation>::Read   bspathingstream.h:69
namespace f4m_140024dc0 {
void BSPathingLocation_Read(void*, void*);

bool BSPathingStream_Trait_Read_3(void* a, void* b)
{
    BSPathingLocation_Read(b, a);
    return true;
}
}   // namespace f4m_140024dc0

// @f4 0x140024ee0
// SettingCollection<Setting>::ReadSettings   setting.h:498
namespace f4m_140024ee0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool SettingCollection_ReadSettings(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140024ee0

// @f4 0x140024fa0
// SettingCollectionMap<Setting>::ReadSettings   setting.h:719
namespace f4m_140024fa0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_140024fa0
{
    explicit ScopedMemoryContext_140024fa0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140024fa0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class Collection_140024fa0;

struct Closure_140024fa0
{
    bool* result;
    Collection_140024fa0* owner;
};

struct Node_140024fa0;
void BSTBTreePolicy_IterateNode(Node_140024fa0* node, Closure_140024fa0* closure) throw();

class Collection_140024fa0
{
public:
    bool SettingCollectionMap_ReadSettings();

    char pad00[0x110];
    void* items;                // 0x110
    char pad118[0x128 - 0x118];
    Node_140024fa0* root;       // 0x128
};

bool Collection_140024fa0::SettingCollectionMap_ReadSettings()
{
    ScopedMemoryContext_140024fa0 scope(0x63);
    bool result = items != 0;
    if (result)
    {
        Closure_140024fa0 closure = { &result, this };
        if (root)
            BSTBTreePolicy_IterateNode(root, &closure);
    }
    return result;
}
}   // namespace f4m_140024fa0

// @f4 0x140025020
// SettingCollection<Setting>::ReadSettingsFromProfile   setting.h:389
namespace f4m_140025020 {
// Always false (a trivial override).
bool SettingCollection_ReadSettingsFromProfile()
{
    return false;
}
}   // namespace f4m_140025020

// @f4 0x140025030
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::Reallocate   bstarray.h:844
namespace f4m_140025030 {
class PinnedArrayAllocator;
void BSTArrayHeapAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Reallocate()
{
    BSTArrayHeapAllocator_Reallocate(allocator);
}
}   // namespace f4m_140025030

// @f4 0x140025040
// BSTEventSource<MovementMessageUpdateRequestImmediate>::RegisterSink   bstevent.h:131
namespace f4m_140025040 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140025040

// @f4 0x1400251f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:916
namespace f4m_1400251f0 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1400251f0

// @f4 0x140025300
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:916
namespace f4m_140025300 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_5(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140025300

// @f4 0x1400254e0
// BSSimpleList<Setting *>::Remove   bssimplelist.inl:125
namespace f4m_1400254e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1400254e0

// @f4 0x140025610
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140025610 {
void BSTArrayBase_MoveItems(void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t moveCount, uint32_t elemSize);

struct ArrayAlloc {  // src: reasoned
    uint32_t* data;
    uint32_t capacity;
};

struct BSTArrayBase {  // src: RTTI
    uint32_t size;

    void ResizeZeroIfAllocated(const uint32_t* buf) {
        if (buf) {
            size = 0;
        }
    }
};

struct Uint32Array {  // src: reasoned
    ArrayAlloc alloc;
    BSTArrayBase base;

    void Clear() {
        base.ResizeZeroIfAllocated(alloc.data);
    }

    void BSTArray_Remove(uint32_t index, uint32_t count);  // src: reasoned
};

void Uint32Array::BSTArray_Remove(uint32_t index, uint32_t count) {
    if (count == base.size) {
        Clear();
    } else {
        BSTArrayBase_MoveItems(&base, alloc.data, index, index + count, base.size - index - count, sizeof(uint32_t));
        base.size -= count;
    }
}
}   // namespace f4m_140025610

// @f4 0x140025670
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *   bsthashmap.h:238
namespace f4m_140025670 {
// Removes a 32-bit key from the owner's scatter table; returns whether it was there.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Removes the key from the chain of its bucket. The last argument is a one-byte out flag that this callee
    // leaves unset.
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, bool& flag);

    bool Remove(const uint32_t& key)
    {
        uint32_t hash = HashKey(key);
        bool flag;
        return BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, flag);
    }

    unsigned char unknown000[0x20];
    Entry* entries;
};

class TableOwner
{
public:
    bool BSTHashMapBase_Remove(const uint32_t& key);

    unsigned char unknown000[8];
    ScatterTable table;
};

bool TableOwner::BSTHashMapBase_Remove(const uint32_t& key)
{
    return table.Remove(key);
}
}   // namespace f4m_140025670

// @f4 0x1400256d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:691
namespace f4m_1400256d0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_1400256d0

// @f4 0x1400256f0
// SettingCollectionList<Setting>::Remove   setting.h:872
namespace f4m_1400256f0 {
extern "C" void BSSimpleList_Remove(void*, void*, void*, void*);
void SettingCollectionList_Remove(void* self, void* arg)
{
    BSSimpleList_Remove((char*)self + 0x118, &arg, 0, 0);
}
}   // namespace f4m_1400256f0

// @f4 0x140025720
// SettingCollectionMap<Setting>::Remove   setting.h:664
namespace f4m_140025720 {
struct Setting {
    const void* dispatch;
    union {
        bool boolean;
        int32_t integer;
        float real;
        const char* string;
    } value;
    const char* key;
};

struct SettingTreeNode;
struct SettingTreeState {
    uint32_t size;
    uint32_t allocated;
    SettingTreeNode* root;
    SettingTreeNode* available;
};

struct SettingKeyCompare {};
struct SettingTree {
    SettingKeyCompare compare;
    SettingTreeState state;
};

struct SettingCollectionMap {
    const void* dispatch;
    char settingFile[260];
    void* handle;
    SettingTree settings;
    void SettingCollectionMap_Remove(const Setting* setting);
};

BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
bool BSTBTreePolicy_RemoveImpl(SettingTreeState* state, const BSFixedString* key);
void BSFixedString_dtor(BSFixedString* string);

// RTTI: SettingCollectionMap<Setting>, slot 2 (Remove).
void SettingCollectionMap::SettingCollectionMap_Remove(const Setting* setting)
{
    if (setting && setting->key) {
        BSFixedString key;
        BSTBTreePolicy_RemoveImpl(&settings.state, BSFixedString_ctor(&key, setting->key));
        BSFixedString_dtor(&key);
    }
}
}   // namespace f4m_140025720

// @f4 0x140025760
// BSSimpleList<Setting *>::RemoveAll   bssimplelist.inl:19
namespace f4m_140025760 {
// BSSimpleList_RemoveAll: empties a singly linked list (BSSimpleList, name after CommonLibF4): each node after the head is
// unlinked and handed to the callback, or, without one, deleted (a node's destructor empties its own tail). The list
// is a private stand-in until include/ has it.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct SimpleList
{
    typedef void (*NodeCallback)(SimpleList* node, void* argument);

    ~SimpleList() { BSSimpleList_RemoveAll(0, 0); }
    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    void BSSimpleList_RemoveAll(NodeCallback callback, void* argument);

    void* item;
    SimpleList* next;
};

void SimpleList::BSSimpleList_RemoveAll(NodeCallback callback, void* argument)
{
    while (next)
    {
        SimpleList* rest = next->next;
        next->next = 0;
        if (callback)
            callback(next, argument);
        else
            delete next;
        next = rest;
    }
    item = 0;
}
}   // namespace f4m_140025760

// @f4 0x140025830
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140025830 {
class Actor;

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

// A handle to an object.  src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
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
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140025830
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >);
}   // namespace f4m_140025830

// @f4 0x1400258d0
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTDefaultScatterTable<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *> >    bsthashmap.h:410
namespace f4m_1400258d0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void BSTScatterTableBase_RemoveAtImpl(uint8_t* field, void* value);

void* BSTHashMapBase_RemoveAt(Object* object, void* value)
{
    BSTScatterTableBase_RemoveAtImpl(&object->unknown008, value);
    return value;
}
}   // namespace f4m_1400258d0

// @f4 0x1400258f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1442
namespace f4m_1400258f0 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashIterator
{
    HashEntry* entry;
    HashEntry* limit;

    void Set(HashEntry* current, HashEntry* end)
    {
        entry = current;
        limit = end;
    }
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* BSTScatterTableBase_RemoveAtImpl(HashTable* table, HashIterator* result, const HashIterator& position)
{
    HashEntry* entry = position.entry;
    if (entry)
    {
        HashEntry* removed = entry->next;
        if (removed)
        {
            if (removed == table->chainEnd)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                const size_t index = size_t(table->capacity - 1) & size_t(hash);
                HashEntry* head = table->entries + index;
                if (head != entry)
                {
                    HashEntry* predecessor = head;
                    while (predecessor->next != entry)
                        predecessor = predecessor->next;
                    predecessor->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->key = removed->key;
                entry->value = removed->value;
                entry->next = removed->next;
                if (removed < entry)
                    ++entry;
            }
            removed->next = nullptr;
            ++table->freeCount;
        }

        HashEntry* limit = position.limit;
        bool occupied = false;
        while (!occupied && entry < limit)
        {
            if (entry->next)
                occupied = true;
            else
                ++entry;
        }
    }
    result->Set(entry, position.limit);
    return result;
}
}   // namespace f4m_1400258f0

// @f4 0x1400259f0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::RemoveEntryFromNonLeaf   bstbtree.h:767
namespace f4m_1400259f0 {
// One entry of a setting tree node: 16 bytes (layout not used here).
struct SettingTreeEntry
{
	void* m_key;
	void* m_value;
};

// A node of the settings B-tree: up to four entries, five children, the entry count at +0x68.
struct SettingTreeNode
{
	SettingTreeEntry m_entries[4];
	SettingTreeNode* m_children[5];
	unsigned int m_count;
};

class SettingTree
{
public:
	void RestoreUnderflow(SettingTreeNode* a_node, SettingTreeNode* a_child, unsigned int& a_underflow, unsigned int a_index);

	void BSTBTreePolicy_RemoveEntryFromNonLeaf(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index);
};

// Replaces entry a_index of a_target by the last entry of the rightmost leaf under a_node (the in-order predecessor),
// with the child pointer that follows it, and reports whether that leaf fell below two entries; on the way back up
// each level repairs an underflow through RestoreUnderflow.
void SettingTree::BSTBTreePolicy_RemoveEntryFromNonLeaf(SettingTreeNode* a_target, SettingTreeNode* a_node, unsigned int& a_underflow, unsigned int a_index)
{
	unsigned int last = a_node->m_count - 1;
	SettingTreeNode* child = a_node->m_children[last + 1];
	if (child)
	{
		BSTBTreePolicy_RemoveEntryFromNonLeaf(a_target, child, a_underflow, a_index);
		if (a_underflow)
			RestoreUnderflow(a_node, child, a_underflow, a_node->m_count);
		return;
	}

	a_node->m_children[last + 1] = a_target->m_children[a_index + 1];
	memcpy_s(&a_target->m_entries[a_index], sizeof(SettingTreeEntry), &a_node->m_entries[last], sizeof(SettingTreeEntry));
	memcpy_s(a_target->m_children + 1 + a_index, sizeof(SettingTreeNode*), a_node->m_children + 1 + last, sizeof(SettingTreeNode*));
	a_node->m_count = last;
	a_underflow = last < 2;
}
}   // namespace f4m_1400259f0

// @f4 0x140025af0
// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140025af0 {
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
}   // namespace f4m_140025af0

// @f4 0x140025b50
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140025b50 {
class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ActorHandle, BSTArrayHeapAllocator> ActorHandleArray;
typedef BSTArrayIterator<ActorHandle> ActorHandleIterator;

template<>
// src: PC_PDB_2019 0x140025b50
ActorHandleIterator ActorHandleArray::RemoveFast(ActorHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ActorHandle));
    --size;
    return ActorHandleIterator(*this, index);
}
}   // namespace f4m_140025b50

// @f4 0x140025be0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140025be0 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_RemoveFast_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 4  /* sizeof(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>) */);
    size -= count;
}
}   // namespace f4m_140025be0

// @f4 0x140025c40
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140025c40 {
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
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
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
}   // namespace f4m_140025c40

// @f4 0x140025cc0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::RemoveImpl   bstbtree.h:326
namespace f4m_140025cc0 {
// BSTBTreePolicy<BSFixedString,Setting*,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>
// (the kit's Setting.h does not model SettingCollectionMap<T>::Entry yet, so placeholder names are used)
class BSFixedString;

struct SettingEntry_140025cc0
{
    void* key;
    void* value;
};

class BTreePolicy_140025cc0
{
public:
    struct Node
    {
        SettingEntry_140025cc0 entries[4];  // 0x00
        Node* children[5];                  // 0x40
        uint32_t count;                     // 0x68
    };
    struct NoOpFunctor {};

    bool BSTBTreePolicy_RemoveImpl(const BSFixedString& arKey);

    uint32_t uiSize;    // 0x00
    Node* pRoot;        // 0x08
    Node* pFreeList;    // 0x10
};

bool BSTBTreePolicy_RemoveEntry(BTreePolicy_140025cc0* tree, BTreePolicy_140025cc0::Node* node, uint32_t& underflow,
                   const BSFixedString& key, BTreePolicy_140025cc0::NoOpFunctor& functor);

// src: PC_PDB_2019 0x140025cc0 (RemoveImpl)
bool BTreePolicy_140025cc0::BSTBTreePolicy_RemoveImpl(const BSFixedString& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        uint32_t underflow = 0;
        bool removed = BSTBTreePolicy_RemoveEntry(this, root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeList;
            root->count = 0;
            pFreeList = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace f4m_140025cc0

// @f4 0x140025d50
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1159
namespace f4m_140025d50 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_2(uint32_t* crcOut, uint32_t key, uint32_t init);

// AlwaysMatchFunctor  // src: PDB 1.10.155
struct AlwaysMatchFunctor {
    char unused;
};

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_RemoveImpl(ScatterTable* self, const uint32_t* aKey)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace f4m_140025d50

// @f4 0x140025db0
// BGSSaveGameBuffer::SaveData   bgssavegamebuffer.h:87
namespace f4m_140025db0 {
struct Arr { char pad[8]; char* data; uint32_t cap; uint32_t pos; };

extern "C" void BGSSaveGameBuffer_ExpandBuffer(Arr* self, uint32_t n);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(Arr* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void BGSSaveGameBuffer_SaveData(Arr* self, void* arg2, uint32_t type, uint32_t arg5)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)arg2;
        uint32_t n = self->pos + type;
        if (n > self->cap)
            BGSSaveGameBuffer_ExpandBuffer(self, n);
        *(uint32_t*)(self->data + self->pos) = value;
        self->pos = n;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, arg2, type, 4, arg5);
    }
}
}   // namespace f4m_140025db0

// @f4 0x140025e20
// SettingCollectionMap<Setting>::Entry::Set   setting.h:611
namespace f4m_140025e20 {
extern "C" void BSFixedString_op_assign_2(void* a, void* b);

void SettingCollectionMap_Entry_Set(void* self, void* a, void* b)
{
    BSFixedString_op_assign_2(self, a);
    *(void**)((char*)self + 8) = b;
}
}   // namespace f4m_140025e20

// @f4 0x140025e50
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140025e50 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSProcedureRangeExecState_WaypointRecordArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace f4m_140025e50

// @f4 0x140025ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Ac   bstscattertable.h:370
namespace f4m_140025ec0 {
class BSTScatterTable {
public:
    struct Entry {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_4(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140025ec0

// @f4 0x140026010
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:370
namespace f4m_140026010 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140026010

// @f4 0x140026160
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_140026160 {
struct Chunk {
    char pad[0x40];
    Chunk* next;
    char pad2[0x20];
    uint32_t zero;
};
struct S {
    uint32_t a;
    uint32_t count;
    Chunk* cur;
    Chunk* free;
};
extern Chunk* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t);
extern void BSTBTreePolicy_InsertEntry(S*, Chunk**, void*, void*, void*, bool);

void BSTBTreePolicy_SetAtImpl_2(S* self, void* a, void* b)
{
    if (self->cur == nullptr) {
        Chunk* chunk;
        if (self->free) {
            chunk = self->free;
            self->free = chunk->next;
        } else {
            chunk = BSTObjectArenaHeapAlloc_Allocate(self, 0x80);
            self->count += 4;
        }
        chunk->zero = 0;
        self->cur = chunk;
        chunk->next = nullptr;
    }
    void* tmp;
    BSTBTreePolicy_InsertEntry(self, &self->cur, a, b, &tmp, false);
}
}   // namespace f4m_140026160

// @f4 0x1400261f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeFollowerInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Acto   bstscattertable.h:1077
namespace f4m_1400261f0 {
// Inserts a key and its value into a scatter table keyed by 32-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_2(Entry* table, uint32_t hash, const uint32_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_2();  // grows the table
    void BSTScatterTableBase_SetAtImpl_4(const uint32_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_4(const uint32_t& key, const TableValue& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_2();
}
}   // namespace f4m_1400261f0

// @f4 0x140026280
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,RangeLeaderInfo *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor,   bstscattertable.h:1077
namespace f4m_140026280 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140026280
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140026280* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140026280* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_5(HashMap_140026280* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140026280

// @f4 0x140026520
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140026520 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSProcedureRangeExecState_WaypointRecordArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140026520

// @f4 0x1400265b0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1400265b0 {
struct Array_1400265b0 : BSTArrayHeapAllocator, BSTArrayBase {
    void clear() {
        if (data) {
            size = 0;
        }
    }

    // src: reasoned name
    bool __fastcall Resize(uint32_t a_newSize);
};

extern "C" {
    bool __fastcall BSTArrayHeapAllocator_Allocate(void* a_alloc, uint32_t a_cap, uint32_t a_elemSz);
    bool __fastcall BSTArrayHeapAllocator_Reallocate(void* a_alloc, uint32_t a_cap, uint32_t a_oldSize, uint32_t a_copyIdx, uint32_t a_zero, uint32_t a_elemSz);
}

static __forceinline void ConstructRange_1400265b0(uint32_t* a_start, uint32_t a_count) {
    if (a_count != 0) {
        size_t i = a_count;
        do {
            new (a_start) uint32_t();
            ++a_start;
        } while (--i);
    }
}

bool __fastcall Array_1400265b0::Resize(uint32_t a_newSize) {
    bool ok = true;
    if (a_newSize == 0) {
        clear();
    } else if (a_newSize == size) {
        ok = true;
    } else if (a_newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, a_newSize, sizeof(uint32_t));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, a_newSize, size, 0, 0, sizeof(uint32_t));
        }
        if (ok) {
            ConstructRange_1400265b0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
        }
    } else if (a_newSize >= size) {
        ConstructRange_1400265b0(reinterpret_cast<uint32_t*>(data) + size, a_newSize - size);
    }
    if (ok) {
        size = a_newSize;
    }
    return ok;
}
}   // namespace f4m_1400265b0

// @f4 0x1400266c0
// bhkPickData::SetStartEnd   bhkworld.h:773
namespace f4m_1400266c0 {
// 0x1400266c0
// bhkPickData::SetStartEnd(NiPoint3 const& arStart, NiPoint3 const& arEnd)
//
// Both points are scaled by the shared BGS->Havok float scale into hkVector4f
// temporaries built lane by lane (W = 0). The cast direction is their difference
// with its W lane taken from the zero vector, its negative zeros cleared, and the
// inverse direction is built with the SET_MAX reciprocal (rcpps plus one Newton
// step, a huge signed value on zero lanes); the integer octant mask for the query
// rides in the W lane of the inverse direction.

extern "C" { extern const float fBS2HkScaleSC_f; }
extern "C" { extern const __declspec(align(16)) hkInt32 DAT_143828480[4]; }

class hknpRayCastQuery
{
public:
    char m_pad0[0x20];
    hkVector4f m_from;            // +0x20
    hkVector4f m_direction;       // +0x30
    hkVector4f m_invDirection;    // +0x40
};

class bhkPickData
{
public:
    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd);

    hknpRayCastQuery npCastQuery;  // +0x00
};

// src: PC_PDB_2019 0x1400266c0
void bhkPickData::SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd)
{
    hkVector4f to;
    to.m_quad.m128_f32[0] = fBS2HkScaleSC_f * arEnd.x;
    to.m_quad.m128_f32[1] = fBS2HkScaleSC_f * arEnd.y;
    to.m_quad.m128_f32[2] = fBS2HkScaleSC_f * arEnd.z;
    to.m_quad.m128_f32[3] = 0.0f;

    hkVector4f from;
    from.m_quad.m128_f32[0] = fBS2HkScaleSC_f * arStart.x;
    from.m_quad.m128_f32[1] = fBS2HkScaleSC_f * arStart.y;
    from.m_quad.m128_f32[2] = fBS2HkScaleSC_f * arStart.z;
    from.m_quad.m128_f32[3] = 0.0f;

    hkVector4f zero;
    zero.setZero();

    hkVector4f dir;
    dir.setSub(to, from);
    dir.m_quad = _mm_shuffle_ps(dir.m_quad, _mm_unpackhi_ps(dir.m_quad, *(const __m128*)DAT_143828480), 0xc4);
    dir.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(zero.m_quad, dir.m_quad), dir.m_quad);

    hkVector4f zeroM;
    zeroM.setZero();

    hkVector4f inv;
    hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>::apply(inv.m_quad, dir);
    inv.setInt24W(zeroM.lessEqual(dir).getMask() & 7);

    npCastQuery.m_from = from;
    npCastQuery.m_direction = dir;
    npCastQuery.m_invDirection = inv;
}
}   // namespace f4m_1400266c0

// @f4 0x140026870
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ShiftLeft   bstbtree.h:898
namespace f4m_140026870 {
struct WideSlot {
    uint64_t first;
    uint64_t second;
};

struct SlotTable {
    void BSTBTreePolicy_ShiftLeft(uint32_t index, uint32_t last);

    WideSlot wide[4];
    uint64_t unk40;
    uint64_t narrow[8];
};

// Removes the entries from index up to last by shifting both arrays down.
void SlotTable::BSTBTreePolicy_ShiftLeft(uint32_t index, uint32_t last) {
    uint32_t count = last - index;
    if (count) {
        memmove_s(wide + index, count * sizeof(WideSlot), wide + index + 1, count * sizeof(WideSlot));
        memmove_s(narrow + index, count * sizeof(uint64_t), narrow + index + 1, count * sizeof(uint64_t));
    }
}
}   // namespace f4m_140026870

// @f4 0x1400268e0
// BSTBTreePolicy<BSFixedString,Setting *,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1400268e0 {
// src: Fallout 4 executable; shifts two overlapping ranges one element forward.
void ShiftInsertRanges(uint8_t* base, uint32_t index, uint32_t endIndex)
{
    const uint32_t count = endIndex - index;
    if (count != 0) {
        const size_t firstBytes = static_cast<size_t>(count) * 16;
        const size_t start = index;
        uint8_t* const first = base + start * 16;
        memmove_s(first + 16, firstBytes, first, firstBytes);

        const size_t secondBytes = static_cast<size_t>(count) * 8;
        const uint8_t* const second = (base + 0x48) + start * 8;
        memmove_s(base + (start + 10) * 8, secondBytes, second, secondBytes);
    }
}
}   // namespace f4m_1400268e0

// @f4 0x140026a20
// NiPoint3A::Unitize   nipoint3.h:272
namespace f4m_140026a20 {
extern __m128 DirectX_g_XMInfinity;

void NiPoint3A_Unitize(void* p)
{
    float* pf = (float*)p;
    __m128 v = _mm_load_ps(pf);
    __m128 s = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(s, s, 0x99);
    s = _mm_add_ss(s, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    s = _mm_add_ss(s, t);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(s, s, 0));
    __m128 zero = _mm_setzero_ps();
    __m128 cd = _mm_load_ps((float*)&DirectX_g_XMInfinity);
    __m128 m1 = _mm_cmpneq_ps(len, zero);
    __m128 m2 = _mm_cmpneq_ps(cd, len);
    __m128 r = _mm_and_ps(_mm_div_ps(v, len), m1);
    r = _mm_and_ps(r, m2);
    _mm_store_ps(pf, r);
}
}   // namespace f4m_140026a20

// @f4 0x140026a70
// BSAutoLockDefaultPolicy<BSSpinLock>::Unlock   bsautolock.h:46
namespace f4m_140026a70 {
void BSAutoLockDefaultPolicy_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_140026a70

// @f4 0x140026a90
// BSAutoLockReadLockPolicy<BSReadWriteLock>::Unlock   bsautolock.h:63
namespace f4m_140026a90 {
extern "C" void BSReadWriteLock_UnlockRead(void* self);
// src: PC_PDB_2019 0x140026a90
void BSAutoLockReadLockPolicy_Unlock(void* self) { BSReadWriteLock_UnlockRead(self); }
}   // namespace f4m_140026a90

// @f4 0x140026aa0
// BSSpinLock::Unlock   bsspinlock.h:125
namespace f4m_140026aa0 {
void BSSpinLock_Unlock(BSSpinLock* lock)
{
    uint32_t c = lock->lockCount;
    uint32_t next = c - 1;
    if (next == 0) {
        lock->owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)c);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_140026aa0

// @f4 0x140026ac0
// BSTEventSource<MovementMessageUpdateRequestImmediate>::UnregisterSink   bstevent.h:166
namespace f4m_140026ac0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140026ac0

// @f4 0x140026c80
// BSPathingStream::Trait<BSPathingLocation>::Write   bspathingstream.h:64
namespace f4m_140026c80 {
bool BSPathingLocation_Write(void*, void*);

bool BSPathingStream_Trait_Write(void* a, void* b)
{
    BSPathingLocation_Write(b, a);
    return true;
}
}   // namespace f4m_140026c80

// @f4 0x140026ca0
// MovementParameters::Write   movementparameters.h:146
namespace f4m_140026ca0 {
struct S {
    char pad[0x10];
    float f10, f14, f18, f1c, f20, f24, f28;
};

class Sink {
public:
    virtual void a() {}
    virtual void set(float v) {}
};

void MovementParameters_Write(S* self, Sink* sink)
{
    sink->set(self->f1c);
    sink->set(self->f20);
    sink->set(self->f24);
    sink->set(self->f10);
    sink->set(self->f14);
    sink->set(self->f18);
    sink->set(self->f28);
}
}   // namespace f4m_140026ca0

// @f4 0x140026d20
// SettingCollection<Setting>::WriteSettings   setting.h:487
namespace f4m_140026d20 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool SettingCollection_WriteSettings(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140026d20

// @f4 0x140026d30
// SettingCollectionList<Setting>::WriteSettings   setting.h:907
namespace f4m_140026d30 {
struct Node {
    void* payload;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual void c() {}
    virtual bool check(void* p) { return false; }
};

struct S : Iface {
    char pad[0x108];
    uint64_t flag;
    Node first;
};

bool SettingCollectionList_WriteSettings(S* self)
{
    bool b = self->flag != 0;
    if (b) {
        Node* n = &self->first;
        while (n) {
            b = (uint8_t)(b & self->check(n->payload));
            n = n->next;
        }
    }
    return b;
}
}   // namespace f4m_140026d30

// @f4 0x140026da0
// SettingCollectionMap<Setting>::WriteSettings   setting.h:697
namespace f4m_140026da0 {
struct CheckContext {
    bool* result;
    void* owner;
};

extern "C" void BSTBTreePolicy_IterateNode_2(void* context, CheckContext* check);

bool SettingCollectionMap_WriteSettings(void* owner)
{
    unsigned char* fields = static_cast<unsigned char*>(owner);
    bool result = *reinterpret_cast<void**>(fields + 0x110) != 0;
    if (result) {
        CheckContext check;
        check.owner = owner;
        void* context = *reinterpret_cast<void**>(fields + 0x128);
        check.result = &result;
        if (context)
            BSTBTreePolicy_IterateNode_2(context, &check);
    }
    return result;
}
}   // namespace f4m_140026da0

// @f4 0x140026ed0
// hkBaseObject::__first_virtual_table_function__   hkbaseobject.h:38
namespace f4m_140026ed0 {
class hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
};

// src: PC_PDB_2019 0x140026ed0
void hkBaseObject::__first_virtual_table_function__()
{
}
}   // namespace f4m_140026ed0

// @f4 0x140026ee0
// hkAtomic::CasImpl<32>::apply   hkatomicprimitives_win32.inl:30
namespace f4m_140026ee0 {
bool hkAtomic_CasImpl_apply(long* target, long* expected, long* desired)
{
    long expectedValue = *expected;
    long desiredValue = *desired;
    return _InterlockedCompareExchange(target, desiredValue, expectedValue) == expectedValue;
}
}   // namespace f4m_140026ee0

// @f4 0x140026ef0
// hkVector4_AdvancedInterface::unrollf_setReciprocal<1,3>::apply   hkssevector4.inl:1044
namespace f4m_140026ef0 {
extern "C" const __m128 DAT_142c4b200;

namespace hkMath
{
	extern "C" __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];
}

#undef _mm_set_ps1
#define _mm_set_ps1(x) (DAT_142c4b200)
#define hkSse_floatTwo hkMath_hkSse_floatTwo


#undef hkSse_floatTwo
#undef _mm_set_ps1

// src: PC_PDB_2019 0x140026ef0
void hkVector4_AdvancedInterface_unrollf_setReciprocal_apply(hkQuadFloat32& self, hkVector4fParameter a)
{
	hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>::apply(self, a);
}
}   // namespace f4m_140026ef0

// @f4 0x140026f40
// hkVector4_AdvancedInterface::unrollf_setReciprocal<1,0>::apply   hkssevector4.inl:1005
namespace f4m_140026f40 {
void hkVector4_AdvancedInterface_unrollf_setReciprocal_apply_2(__m128* result, const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    *result = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_140026f40

// @f4 0x140026f60
// BSTArray<BSNavmeshWaypoint,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140026f60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026f60

// @f4 0x140026f80
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140026f80 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_2(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026f80

// @f4 0x140026fa0
// BSTArray<BGSProcedureRangeExecState::WaypointRecord,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_140026fa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_3(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026fa0

// @f4 0x140026fc0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140026fc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


Object2* BSTArray_begin_4(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 == 0)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = apArg1->m0;
    return apArg2;
}
}   // namespace f4m_140026fc0

// @f4 0x140026fe0
// BSTObjectArena<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140026fe0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_140026fe0

// @f4 0x140027200
// hknpClosestHitCollector::getHits   hknpclosesthitcollector.inl:38
namespace f4m_140027200 {
class hknpCollisionResult;
class hknpClosestHitCollector { public: unsigned __int64 prefix[3]; unsigned char hitStorage[1]; virtual const hknpCollisionResult* getHits() const; };
// src: PC_PDB_2019 0x140027200
const hknpCollisionResult* hknpClosestHitCollector::getHits() const {
 return reinterpret_cast<const hknpCollisionResult*>(hitStorage);
}
}   // namespace f4m_140027200

// @f4 0x140027210
// hkMemoryRouter::getInstance   hkmemoryrouter.h:150
namespace f4m_140027210 {
// src: PC_PDB_2019 0x140027210

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
};

hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
}
}   // namespace f4m_140027210

// @f4 0x140027220
// hkReferencedObject::getMemorySizeAndFlags   hkreferencedobject.inl:30
namespace f4m_140027220 {
class hkBaseObject {
    unsigned int unk00;
    unsigned int unk04;
};

class hkReferencedObject : public hkBaseObject {
public:
    // src: PC_PDB_2019 0x140027220
    int getMemorySizeAndFlags() const;

private:
    unsigned int m_memSizeAndRefCount;
    unsigned int unk0c;
};

int hkReferencedObject::getMemorySizeAndFlags() const {
    return static_cast<int>(m_memSizeAndRefCount >> 16);
}
}   // namespace f4m_140027220

// @f4 0x140027230
// hknpClosestHitCollector::getNumHits   hknpclosesthitcollector.inl:33
namespace f4m_140027230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hknpClosestHitCollector
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool hasHit() const;
    virtual int unknown028() const;
    virtual const void* unknown030() const;
};

int hknpClosestHitCollector_getNumHits(const hknpClosestHitCollector* object)
{
    return object->hasHit() == true;
}
}   // namespace f4m_140027230

// @f4 0x140027260
// hknpClosestHitCollector::hasHit   hknpclosesthitcollector.inl:28
namespace f4m_140027260 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};


bool hknpClosestHitCollector_hasHit(Object* apArg1)
{
    return (apArg1->m80 != 0);
}
}   // namespace f4m_140027260

// @f4 0x140027270
// hkMemoryRouter::heap   hkmemoryrouter.h:96
namespace f4m_140027270 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
};

class hkLifoAllocator {
public:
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
};

class hkMemoryRouter {
public:
    hkLifoAllocator m_stack;             // 0x00, 80 bytes
    hkMemoryAllocator* m_temp;           // 0x50
    hkMemoryAllocator* m_heap;           // 0x58
    hkMemoryAllocator* m_debug;          // 0x60
    hkMemoryAllocator* m_solver;         // 0x68
    void* m_userData;                    // 0x70
    unsigned int m_refObjLocalStore;     // 0x78
    hkMemoryAllocator& heap();
};

// src: PC_PDB_2019 0x140027270
hkMemoryAllocator& hkMemoryRouter::heap() {
    return *m_heap;
}
}   // namespace f4m_140027270

// @f4 0x140027280
// hkcdRay_setDirection   hkcdray.inl:11
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_140027280 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: PC_PDB_2019 0x140027280
void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f packedDirection;
    packedDirection.setXYZ_W(direction, fraction);
    packedDirection.zeroIfTrue(packedDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(packedDirection);
    invDirection.setInt24W(packedDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    // Q14: Keep the direction local until both ray fields are ready to store.
    ray->m_direction = packedDirection;
    ray->m_invDirection = invDirection;
}
}   // namespace f4m_140027280
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140027330
// ourFree   newoverloads.h:140
namespace f4m_140027330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ourFree_f(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
}
}   // namespace f4m_140027330

// @f4 0x140027370
// ourMalloc   newoverloads.h:61
namespace f4m_140027370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Allocate(void*, void*, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ourMalloc_f(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Allocate(DAT_1438cc980, apArg1, 0, 0);
}
}   // namespace f4m_140027370

// @f4 0x1400273b0
// hkReferencedObject::removeReference   hkreferencedobject.inl:149
namespace f4m_1400273b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkBaseObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount; // +0x8
    void removeReference() const;
};

// src: PC_PDB_2019 0x1400273b0
void hkReferencedObject::removeReference() const
{
    hkReferencedObject* o = const_cast<hkReferencedObject*>(this);
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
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
}   // namespace f4m_1400273b0

// @f4 0x1400273f0
// hknpClosestHitCollector::reset   hknpclosesthitcollector.inl:21
namespace f4m_1400273f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    unsigned char m80; // +0x80
};


extern __m128 DAT_143828670;

int hknpClosestHitCollector_reset(Object* apArg1)
{
    apArg1->m10 = DAT_143828670;
    apArg1->m78 = 0;
    apArg1->m40 = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    apArg1->m4c = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    apArg1->m64 = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    return 0xffff;
}
}   // namespace f4m_1400273f0

// @f4 0x140027460
// hkcdRay::setEndPoints   hkcdray.inl:24
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140027460 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_f

// src: reasoned name (hkcdRay from the SDK's hkcdRay.h/.inl, members under their real names)
struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f direction; direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}
}   // namespace f4m_140027460
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1429a0a70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a0a80 {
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
}   // namespace f4m_1429a0a80

// @f4 0x1429a0aa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a0ab0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock_2;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock_2);
}
}   // namespace f4m_1429a0ab0

// @f4 0x1429a0ab0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a0ac0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a0ac0

// @f4 0x1429a0ac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429a0ad0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a0ad0

// @f4 0x1429a0ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a0ae0 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a0ae0

// @f4 0x1429a0ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429a0af0 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a0af0

// @f4 0x1429a0af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a0b00 {
void destroy_MaxKeyValue_5();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_5()
{
    return atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429a0b00

// @f4 0x1429a0b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a0b10 {
void destroy_MaxKeyValue_6();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_6()
{
    return atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429a0b10

// @f4 0x1429a0b10
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a0b20 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_1429a0b20

// @f4 0x1429a0b30
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_1429a0b40 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_ProcedureTypeName_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_ProcedureTypeName_2() {
    BSFixedString_ctor_3(&BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_1429a0b40

// @f4 0x1429a0b50
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0b60 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_1429a0b60

// @f4 0x1429a0b70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0b80 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_1429a0b80

// @f4 0x1429a0b90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0ba0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_1429a0ba0

// @f4 0x1429a0bb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0bc0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_1429a0bc0

// @f4 0x1429a0bd0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0be0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_1429a0be0

// @f4 0x1429a0bf0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0c00 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_6;
void BSFixedString_ctor_3(GlobalObject* object);
void destroy_TypeName_6();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_6()
{
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_6);
    return atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_1429a0c00

// @f4 0x1429a0c10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0c20 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_1429a0c20

// @f4 0x1429a0c30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0c40 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_1429a0c40

// @f4 0x1429a0c50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0c60 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_1429a0c60

// @f4 0x1429a0c70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0c80 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_1429a0c80

// @f4 0x1429a0c90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0ca0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_11();
extern uint64_t BGSTypedItem_TypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_11() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_11);
    atexit_f(destroy_TypeName_11);
}
}   // namespace f4m_1429a0ca0

// @f4 0x1429a0cb0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_1429a0cc0 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_12();
extern uint64_t BGSTypedItem_TypeName_12;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_12() {
    BSFixedString_ctor_3(&BGSTypedItem_TypeName_12);
    atexit_f(destroy_TypeName_12);
}
}   // namespace f4m_1429a0cc0

// @f4 0x1429a0cd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a0ce0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a0ce0

// @f4 0x1429a0cf0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a0d00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a0d00

// @f4 0x1429a0d10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a0d20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a0d20

// @f4 0x1429a0d20
// `anonymous namespace'::`dynamic initializer for 'bRangingDebugDraw''   bgsprocedurerange.cpp:156
namespace f4m_1429a0d30 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection_2;   // the INISettingCollection singleton
extern Setting DAT_1436cc2e0;   // INISetting "bRangingDebugDraw:Pathfinding"
void SettingT_InitCollection_2();   // creates the INISettingCollection singleton on first use
void destroy_bRangingDebugDraw();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRangingDebugDraw:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bRangingDebugDraw:Pathfinding" (the key of the setting at DAT_1436cc2e0)
void InitINISetting_bRangingDebugDraw_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&DAT_1436cc2e0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bRangingDebugDraw);
}
}   // namespace f4m_1429a0d30

// @f4 0x1429a0de0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a0df0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a0df0

// @f4 0x1429a0e00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a0e10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a0e10

// @f4 0x1429a0e20
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429a0e30 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429a0e30

// @f4 0x1429a0eb0
// `anonymous namespace'::`dynamic initializer for 'fMinDistToRunC''   bgsprocedurerange.cpp:276
namespace f4m_1429a0ec0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc460;
void DestroyINISetting_fMinDistToRun_Pathing();
int atexit_f(void (*apFunc)());

// src: STRING "fMinDistToRun:Pathing"
void InitINISetting_fMinDistToRun_Pathing()
{
    INISettingCollection::Register(&DAT_1436cc460, 1400.0f);
    atexit_f(DestroyINISetting_fMinDistToRun_Pathing);
}
}   // namespace f4m_1429a0ec0

// @f4 0x1429a0f20
// `anonymous namespace'::`dynamic initializer for 'fMinDistToWalkFastC''   bgsprocedurerange.cpp:278
namespace f4m_1429a0f30 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection_2();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection_2;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc490;
void DestroyINISetting_fMinDistToWalkFast_Pathing();
int atexit_f(void (*apFunc)());

// src: STRING "fMinDistToWalkFast:Pathing"
void InitINISetting_fMinDistToWalkFast_Pathing()
{
    INISettingCollection::Register(&DAT_1436cc490, 500.0f);
    atexit_f(DestroyINISetting_fMinDistToWalkFast_Pathing);
}
}   // namespace f4m_1429a0f30

// @f4 0x1429a0f90
// `anonymous namespace'::`dynamic initializer for 'fRangingComfortZoneEndSC''   bgsprocedurerange.cpp:167
namespace f4m_1429a0fa0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc3e8;
void DestroyGameSetting_fRangingComfortZoneEndSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingComfortZoneEndSC"
void InitGameSetting_fRangingComfortZoneEndSC()
{
    GameSettingCollection::Register(&DAT_1436cc3e8, 640.0f);
    atexit_f(DestroyGameSetting_fRangingComfortZoneEndSC);
}
}   // namespace f4m_1429a0fa0

// @f4 0x1429a1000
// `anonymous namespace'::`dynamic initializer for 'fRangingComfortZoneFalloffDistanceSC''   bgsprocedurerange.cpp:168
namespace f4m_1429a1010 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc400;
void DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingComfortZoneFalloffDistanceSC"
void InitGameSetting_fRangingComfortZoneFalloffDistanceSC()
{
    GameSettingCollection::Register(&DAT_1436cc400, 64.0f);
    atexit_f(DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC);
}
}   // namespace f4m_1429a1010

// @f4 0x1429a1070
// `anonymous namespace'::`dynamic initializer for 'fRangingComfortZoneFarHScaleSC''   bgsprocedurerange.cpp:162
namespace f4m_1429a1080 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc370;
void DestroyGameSetting_fRangingComfortZoneFarHScaleSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingComfortZoneFarHScaleSC"
void InitGameSetting_fRangingComfortZoneFarHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc370, 2.0f);
    atexit_f(DestroyGameSetting_fRangingComfortZoneFarHScaleSC);
}
}   // namespace f4m_1429a1080

// @f4 0x1429a10e0
// `anonymous namespace'::`dynamic initializer for 'fRangingComfortZoneNearHScaleSC''   bgsprocedurerange.cpp:161
namespace f4m_1429a10f0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc358;
void DestroyGameSetting_fRangingComfortZoneNearHScaleSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingComfortZoneNearHScaleSC"
void InitGameSetting_fRangingComfortZoneNearHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc358, 5.0f);
    atexit_f(DestroyGameSetting_fRangingComfortZoneNearHScaleSC);
}
}   // namespace f4m_1429a10f0

// @f4 0x1429a1150
// `anonymous namespace'::`dynamic initializer for 'fRangingComfortZoneStartSC''   bgsprocedurerange.cpp:166
namespace f4m_1429a1160 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc3d0;
void DestroyGameSetting_fRangingComfortZoneStartSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingComfortZoneStartSC"
void InitGameSetting_fRangingComfortZoneStartSC()
{
    GameSettingCollection::Register(&DAT_1436cc3d0, 256.0f);
    atexit_f(DestroyGameSetting_fRangingComfortZoneStartSC);
}
}   // namespace f4m_1429a1160

// @f4 0x1429a11c0
// `anonymous namespace'::`dynamic initializer for 'fRangingCompanionFailsAtDistanceRatio''   bgsprocedurerange.cpp:170
namespace f4m_1429a11d0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc430;
void DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingCompanionFailsAtDistanceRatio"
void InitGameSetting_fRangingCompanionFailsAtDistanceRatio()
{
    GameSettingCollection::Register(&DAT_1436cc430, 5.0f);
    atexit_f(DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio);
}
}   // namespace f4m_1429a11d0

// @f4 0x1429a1230
// `anonymous namespace'::`dynamic initializer for 'fRangingGoalRadiusSC''   bgsprocedurerange.cpp:159
namespace f4m_1429a1240 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc328;
void DestroyGameSetting_fRangingGoalRadiusSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingGoalRadiusSC"
void InitGameSetting_fRangingGoalRadiusSC()
{
    GameSettingCollection::Register(&DAT_1436cc328, 32.0f);
    atexit_f(DestroyGameSetting_fRangingGoalRadiusSC);
}
}   // namespace f4m_1429a1240

// @f4 0x1429a12a0
// `anonymous namespace'::`dynamic initializer for 'fRangingLeaderLOSHScaleSC''   bgsprocedurerange.cpp:163
namespace f4m_1429a12b0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc388;
void DestroyGameSetting_fRangingLeaderLOSHScaleSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingLeaderLOSHScaleSC"
void InitGameSetting_fRangingLeaderLOSHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc388, 1.5f);
    atexit_f(DestroyGameSetting_fRangingLeaderLOSHScaleSC);
}
}   // namespace f4m_1429a12b0

// @f4 0x1429a1380
// `anonymous namespace'::`dynamic initializer for 'fRangingSearchDistanceSC''   bgsprocedurerange.cpp:157
namespace f4m_1429a1390 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc2f8;
void DestroyGameSetting_fRangingSearchDistanceSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingSearchDistanceSC"
void InitGameSetting_fRangingSearchDistanceSC()
{
    GameSettingCollection::Register(&DAT_1436cc2f8, 760.0f);
    atexit_f(DestroyGameSetting_fRangingSearchDistanceSC);
}
}   // namespace f4m_1429a1390

// @f4 0x1429a13f0
// `anonymous namespace'::`dynamic initializer for 'fRangingStickyHScaleSC''   bgsprocedurerange.cpp:160
namespace f4m_1429a1400 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc340;
void DestroyGameSetting_fRangingStickyHScaleSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingStickyHScaleSC"
void InitGameSetting_fRangingStickyHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc340, 2.0f);
    atexit_f(DestroyGameSetting_fRangingStickyHScaleSC);
}
}   // namespace f4m_1429a1400

// @f4 0x1429a1460
// `anonymous namespace'::`dynamic initializer for 'fRangingTargetDirDoesNotCrossLeaderHScaleSC''   bgsprocedurerange.cpp:165
namespace f4m_1429a1470 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc3b8;
void DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingTargetDirDoesNotCrossLeaderHScaleSC"
void InitGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc3b8, 4.0f);
    atexit_f(DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC);
}
}   // namespace f4m_1429a1470

// @f4 0x1429a14d0
// `anonymous namespace'::`dynamic initializer for 'fRangingTargetInCameraFrustumHScaleSC''   bgsprocedurerange.cpp:164
namespace f4m_1429a14e0 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc3a0;
void DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingTargetInCameraFrustumHScaleSC"
void InitGameSetting_fRangingTargetInCameraFrustumHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc3a0, 2.5f);
    atexit_f(DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC);
}
}   // namespace f4m_1429a14e0

// @f4 0x1429a1540
// `anonymous namespace'::`dynamic initializer for 'fRangingearchHeightSC''   bgsprocedurerange.cpp:158
namespace f4m_1429a1550 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1436cc310;
void DestroyGameSetting_fRangingearchHeightSC();
int atexit_f(void (*apFunc)());

// src: STRING "fRangingearchHeightSC"
void InitGameSetting_fRangingearchHeightSC()
{
    GameSettingCollection::Register(&DAT_1436cc310, 64.0f);
    atexit_f(DestroyGameSetting_fRangingearchHeightSC);
}
}   // namespace f4m_1429a1550

// @f4 0x1429a15b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a15c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a15c0

// @f4 0x1429a15d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a15e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a15e0

// @f4 0x1429a15f0
// `dynamic initializer for 'kProcedureRangeParamTypes''   bgsprocedurerange.cpp:418
namespace f4m_1429a1600 {
// Fills the parameter table of a package procedure (MaxRadius, MaxDistance, Offset, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char DAT_142c49c98;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1a8;
extern uint32_t DAT_1458cd1b0;
void QInstanceS_2_destroy_Instance_2();
extern const char DAT_142c49cc8;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1b8;
extern uint32_t DAT_1458cd1c0;
void QInstanceS_2_destroy_Instance_3();
extern const char DAT_142c49cf0;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1c8;
extern uint32_t DAT_1458cd1d0;
void QInstanceS_2_destroy_Instance_4();
extern const char DAT_142c4b0d0;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458ceb08;
extern uint32_t DAT_1458ceb10;
void QInstanceS_2_destroy_Instance_5();
extern PackageDataParam kProcedureRangeParamTypes_f[15];

int atexit_f(void (*function)());

void init_kProcedureRangeParamTypes()
{
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[0].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[0].unk10 = false;
    kProcedureRangeParamTypes_f[1].name = "MaxRadius";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[1].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[1].unk10 = false;
    kProcedureRangeParamTypes_f[2].name = "MaxDistance";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[2].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[2].unk10 = false;
    kProcedureRangeParamTypes_f[3].name = "Offset";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[3].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[3].unk10 = false;
    kProcedureRangeParamTypes_f[4].name = "Meander";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureRangeParamTypes_f[4].typeCheck = &DAT_1458cd1b8;
    kProcedureRangeParamTypes_f[4].unk10 = false;
    kProcedureRangeParamTypes_f[5].name = "MeanderMinAmplitude";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[5].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[5].unk10 = false;
    kProcedureRangeParamTypes_f[6].name = "MeanderMaxAmplitude";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[6].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[6].unk10 = false;
    kProcedureRangeParamTypes_f[7].name = "MeanderMinWavelength";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[7].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[7].unk10 = false;
    kProcedureRangeParamTypes_f[8].name = "MeanderMaxWavelength";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[8].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[8].unk10 = false;
    kProcedureRangeParamTypes_f[9].name = "IdleWanderMinRadius";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[9].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[9].unk10 = false;
    kProcedureRangeParamTypes_f[10].name = "IdleWanderMaxRadius";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[10].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[10].unk10 = false;
    kProcedureRangeParamTypes_f[11].name = "Leader";
    if (!(DAT_1458cd1b0 & 1))
    {
        DAT_1458cd1b0 |= 1;
        DAT_1458cd1a8.vtable = &DAT_142c49c98;
        atexit_f(QInstanceS_2_destroy_Instance_2);
    }
    kProcedureRangeParamTypes_f[11].typeCheck = &DAT_1458cd1a8;
    kProcedureRangeParamTypes_f[11].unk10 = false;
    kProcedureRangeParamTypes_f[12].name = "IdleWhenLeaderStops";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        atexit_f(QInstanceS_2_destroy_Instance_3);
    }
    kProcedureRangeParamTypes_f[12].typeCheck = &DAT_1458cd1b8;
    kProcedureRangeParamTypes_f[12].unk10 = false;
    kProcedureRangeParamTypes_f[13].name = "FormationGroup";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        atexit_f(QInstanceS_2_destroy_Instance_5);
    }
    kProcedureRangeParamTypes_f[13].typeCheck = &DAT_1458ceb08;
    kProcedureRangeParamTypes_f[13].unk10 = false;
    kProcedureRangeParamTypes_f[14].name = "FormationRowSpacing";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        atexit_f(QInstanceS_2_destroy_Instance_4);
    }
    kProcedureRangeParamTypes_f[14].typeCheck = &DAT_1458cd1c8;
    kProcedureRangeParamTypes_f[14].unk10 = false;
}
}   // namespace f4m_1429a1600

// @f4 0x1429a1a40
// `anonymous namespace'::`dynamic initializer for 'uRangingCompanionFailsBeforeWarpAttempt''   bgsprocedurerange.cpp:169
namespace f4m_1429a1a50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1436cc418[];
void SettingT_InitCollection();
void destroy_uRangingCompanionFailsBeforeWarpAttempt();
int atexit_f(void (*callback)());

// src: string uRangingCompanionFailsBeforeWarpAttempt; registers the game setting and its exit handler.
int RegisteruRangingCompanionFailsBeforeWarpAttempt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1436cc418);
    etMemContextS = previousCategory;
    return atexit_f(destroy_uRangingCompanionFailsBeforeWarpAttempt);
}
}   // namespace f4m_1429a1a50

// @f4 0x1429a1aa0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a1ab0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cead4;
extern "C" float DAT_1458cead8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cead4 = v;
    DAT_1458cead8 = v;
}
}   // namespace f4m_1429a1ab0

// @f4 0x1429a1ad0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a1ae0 {
// bhkConvert_init_vHk2BSScaleSC: static initialiser: sets all three components of the global point
// vHk2BSScaleSC_f to the global value fHk2BSScaleSC.

struct Point3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC;
extern Point3 vHk2BSScaleSC_f;

void bhkConvert_init_vHk2BSScaleSC()
{
    float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = value;
    vHk2BSScaleSC_f.y = value;
    vHk2BSScaleSC_f.z = value;
}
}   // namespace f4m_1429a1ae0

// @f4 0x142b51bb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b51bc0 {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry DAT_1458cd038;

// Walks the table backwards from its end, releasing each object reference.
void destroy_HandleEntries() {
    int index = 0x1fffff;
    CountedEntry* cursor = &DAT_1458cd038;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace f4m_142b51bc0

// @f4 0x142b51c10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b51c20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b51c20

// @f4 0x142b51c20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b51c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b51c30

// @f4 0x142b51c30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b51c40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b51c40

// @f4 0x142b51c40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b51c50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b51c50

// @f4 0x142b51c50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b51c60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b51c60

// @f4 0x142b51c60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b51c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b51c70

// @f4 0x142b51c70
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142b51c80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142b51c80

// @f4 0x142b51c80
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName''
namespace f4m_142b51c90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_4() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142b51c90

// @f4 0x142b51c90
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142b51ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142b51ca0

// @f4 0x142b51ca0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142b51cb0

// @f4 0x142b51cb0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142b51cc0

// @f4 0x142b51cc0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142b51cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142b51cd0

// @f4 0x142b51cd0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51ce0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142b51ce0

// @f4 0x142b51ce0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51cf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142b51cf0

// @f4 0x142b51cf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51d00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142b51d00

// @f4 0x142b51d00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142b51d10

// @f4 0x142b51d10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142b51d20

// @f4 0x142b51d20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142b51d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_21() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142b51d30

// @f4 0x142b51d30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142b51d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_22() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142b51d40

// @f4 0x142b51d40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142b51d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_12;
void BSFixedString_dtor(void *object);

void destroy_TypeName_23() { BSFixedString_dtor(&BGSTypedItem_TypeName_12); }
}   // namespace f4m_142b51d50

// @f4 0x142b51d50
// `BGSPackageDataTypeCheck<BGSPackageDataInt,BGSPackageDataInt>::QInstanceS'::`2'::`dynamic atexit destructor for 'Instance''
namespace f4m_142b51d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49858;
extern void* DAT_1458ceb08;

void QInstanceS_2_destroy_Instance_5()
{
    DAT_1458ceb08 = &DAT_142c49858;
}
}   // namespace f4m_142b51d60

// @f4 0x142b51d60
// `BGSProcedureRange::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureRange''
namespace f4m_142b51d70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureRange_f;

void InitSDM_2_destroy_autoRegBGSProcedureRange_2()
{
    autoRegBGSProcedureRange_f = &DAT_142c49d38;
}
}   // namespace f4m_142b51d70

// @f4 0x142b51d70
// `anonymous namespace'::`dynamic atexit destructor for 'bRangingDebugDraw''
namespace f4m_142b51d80 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bRangingDebugDraw:Pathfinding".
extern SettingT<INISettingCollection> DAT_1436cc2e0;

// Exit-time destructor of the INI setting "bRangingDebugDraw:Pathfinding".  src: STRING "bRangingDebugDraw:Pathfinding" (the setting's key)
void DestroyINISetting_bRangingDebugDraw_Pathfinding()
{
    DAT_1436cc2e0.~SettingT();
}
}   // namespace f4m_142b51d80

// @f4 0x142b51df0
// `anonymous namespace'::`dynamic atexit destructor for 'fMinDistToJogC''
namespace f4m_142b51e00 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinDistToJog:Pathing".
extern SettingT<INISettingCollection> DAT_1436cc478;

// Exit-time destructor of the INI setting "fMinDistToJog:Pathing".  src: STRING "fMinDistToJog:Pathing" (the setting's key)
void DestroyINISetting_fMinDistToJog_Pathing()
{
    DAT_1436cc478.~SettingT();
}
}   // namespace f4m_142b51e00

// @f4 0x142b51e30
// `anonymous namespace'::`dynamic atexit destructor for 'fMinDistToRunC''
namespace f4m_142b51e40 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinDistToRun:Pathing".
extern SettingT<INISettingCollection> DAT_1436cc460;

// Exit-time destructor of the INI setting "fMinDistToRun:Pathing".  src: STRING "fMinDistToRun:Pathing" (the setting's key)
void DestroyINISetting_fMinDistToRun_Pathing()
{
    DAT_1436cc460.~SettingT();
}
}   // namespace f4m_142b51e40

// @f4 0x142b51e70
// `anonymous namespace'::`dynamic atexit destructor for 'fMinDistToWalkFastC''
namespace f4m_142b51e80 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinDistToWalkFast:Pathing".
extern SettingT<INISettingCollection> DAT_1436cc490;

// Exit-time destructor of the INI setting "fMinDistToWalkFast:Pathing".  src: STRING "fMinDistToWalkFast:Pathing" (the setting's key)
void DestroyINISetting_fMinDistToWalkFast_Pathing()
{
    DAT_1436cc490.~SettingT();
}
}   // namespace f4m_142b51e80

// @f4 0x142b51eb0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingComfortZoneEndSC''
namespace f4m_142b51ec0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneEndSC".
extern SettingT<GameSettingCollection> DAT_1436cc3e8;

// Exit-time destructor of the game setting "fRangingComfortZoneEndSC".  src: STRING "fRangingComfortZoneEndSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneEndSC()
{
    DAT_1436cc3e8.~SettingT();
}
}   // namespace f4m_142b51ec0

// @f4 0x142b51ef0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingComfortZoneFalloffDistanceSC''
namespace f4m_142b51f00 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneFalloffDistanceSC".
extern SettingT<GameSettingCollection> DAT_1436cc400;

// Exit-time destructor of the game setting "fRangingComfortZoneFalloffDistanceSC".  src: STRING "fRangingComfortZoneFalloffDistanceSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC()
{
    DAT_1436cc400.~SettingT();
}
}   // namespace f4m_142b51f00

// @f4 0x142b51f30
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingComfortZoneFarHScaleSC''
namespace f4m_142b51f40 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneFarHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc370;

// Exit-time destructor of the game setting "fRangingComfortZoneFarHScaleSC".  src: STRING "fRangingComfortZoneFarHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneFarHScaleSC()
{
    DAT_1436cc370.~SettingT();
}
}   // namespace f4m_142b51f40

// @f4 0x142b51f70
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingComfortZoneNearHScaleSC''
namespace f4m_142b51f80 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneNearHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc358;

// Exit-time destructor of the game setting "fRangingComfortZoneNearHScaleSC".  src: STRING "fRangingComfortZoneNearHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneNearHScaleSC()
{
    DAT_1436cc358.~SettingT();
}
}   // namespace f4m_142b51f80

// @f4 0x142b51fb0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingComfortZoneStartSC''
namespace f4m_142b51fc0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingComfortZoneStartSC".
extern SettingT<GameSettingCollection> DAT_1436cc3d0;

// Exit-time destructor of the game setting "fRangingComfortZoneStartSC".  src: STRING "fRangingComfortZoneStartSC" (the setting's key)
void DestroyGameSetting_fRangingComfortZoneStartSC()
{
    DAT_1436cc3d0.~SettingT();
}
}   // namespace f4m_142b51fc0

// @f4 0x142b51ff0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingCompanionFailsAtDistanceRatio''
namespace f4m_142b52000 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingCompanionFailsAtDistanceRatio".
extern SettingT<GameSettingCollection> DAT_1436cc430;

// Exit-time destructor of the game setting "fRangingCompanionFailsAtDistanceRatio".  src: STRING "fRangingCompanionFailsAtDistanceRatio" (the setting's key)
void DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio()
{
    DAT_1436cc430.~SettingT();
}
}   // namespace f4m_142b52000

// @f4 0x142b52030
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingGoalRadiusSC''
namespace f4m_142b52040 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingGoalRadiusSC".
extern SettingT<GameSettingCollection> DAT_1436cc328;

// Exit-time destructor of the game setting "fRangingGoalRadiusSC".  src: STRING "fRangingGoalRadiusSC" (the setting's key)
void DestroyGameSetting_fRangingGoalRadiusSC()
{
    DAT_1436cc328.~SettingT();
}
}   // namespace f4m_142b52040

// @f4 0x142b52070
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingLeaderLOSHScaleSC''
namespace f4m_142b52080 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingLeaderLOSHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc388;

// Exit-time destructor of the game setting "fRangingLeaderLOSHScaleSC".  src: STRING "fRangingLeaderLOSHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingLeaderLOSHScaleSC()
{
    DAT_1436cc388.~SettingT();
}
}   // namespace f4m_142b52080

// @f4 0x142b520b0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingRetainCurrentWaypointTimeoutSC''
namespace f4m_142b520c0 {
struct GameSetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct GameSettingCollection;
struct GameSettingCollectionDispatch
{
    void (*destroy)(GameSettingCollection* collection);
    bool (*add)(GameSettingCollection* collection, GameSetting* setting);
    bool (*remove)(GameSettingCollection* collection, GameSetting* setting);
};

struct GameSettingCollection
{
    const GameSettingCollectionDispatch* dispatch;
};

extern GameSetting DAT_1436cc448;
extern GameSettingCollection* SettingT_pCollection;
extern const char DAT_142c4a918[];

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void destroy_fRangingRetainCurrentWaypointTimeoutSC()
{
    DAT_1436cc448.dispatch = DAT_142c4a918;
    SettingT_InitCollection();
    GameSettingCollection* collection = SettingT_pCollection;
    collection->dispatch->remove(collection, &DAT_1436cc448);
    return Setting_dtor(&DAT_1436cc448);
}
}   // namespace f4m_142b520c0

// @f4 0x142b520f0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingSearchDistanceSC''
namespace f4m_142b52100 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingSearchDistanceSC".
extern SettingT<GameSettingCollection> DAT_1436cc2f8;

// Exit-time destructor of the game setting "fRangingSearchDistanceSC".  src: STRING "fRangingSearchDistanceSC" (the setting's key)
void DestroyGameSetting_fRangingSearchDistanceSC()
{
    DAT_1436cc2f8.~SettingT();
}
}   // namespace f4m_142b52100

// @f4 0x142b52130
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingStickyHScaleSC''
namespace f4m_142b52140 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingStickyHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc340;

// Exit-time destructor of the game setting "fRangingStickyHScaleSC".  src: STRING "fRangingStickyHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingStickyHScaleSC()
{
    DAT_1436cc340.~SettingT();
}
}   // namespace f4m_142b52140

// @f4 0x142b52170
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingTargetDirDoesNotCrossLeaderHScaleSC''
namespace f4m_142b52180 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingTargetDirDoesNotCrossLeaderHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc3b8;

// Exit-time destructor of the game setting "fRangingTargetDirDoesNotCrossLeaderHScaleSC".  src: STRING "fRangingTargetDirDoesNotCrossLeaderHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC()
{
    DAT_1436cc3b8.~SettingT();
}
}   // namespace f4m_142b52180

// @f4 0x142b521b0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingTargetInCameraFrustumHScaleSC''
namespace f4m_142b521c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingTargetInCameraFrustumHScaleSC".
extern SettingT<GameSettingCollection> DAT_1436cc3a0;

// Exit-time destructor of the game setting "fRangingTargetInCameraFrustumHScaleSC".  src: STRING "fRangingTargetInCameraFrustumHScaleSC" (the setting's key)
void DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC()
{
    DAT_1436cc3a0.~SettingT();
}
}   // namespace f4m_142b521c0

// @f4 0x142b521f0
// `anonymous namespace'::`dynamic atexit destructor for 'fRangingearchHeightSC''
namespace f4m_142b52200 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRangingearchHeightSC".
extern SettingT<GameSettingCollection> DAT_1436cc310;

// Exit-time destructor of the game setting "fRangingearchHeightSC".  src: STRING "fRangingearchHeightSC" (the setting's key)
void DestroyGameSetting_fRangingearchHeightSC()
{
    DAT_1436cc310.~SettingT();
}
}   // namespace f4m_142b52200

// @f4 0x142b52230
// `anonymous namespace'::`dynamic atexit destructor for 'uRangingCompanionFailsBeforeWarpAttempt''
namespace f4m_142b52240 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uRangingCompanionFailsBeforeWarpAttempt".
extern SettingT<GameSettingCollection> DAT_1436cc418;

// Exit-time destructor of the game setting "uRangingCompanionFailsBeforeWarpAttempt".  src: STRING "uRangingCompanionFailsBeforeWarpAttempt" (the setting's key)
void DestroyGameSetting_uRangingCompanionFailsBeforeWarpAttempt()
{
    DAT_1436cc418.~SettingT();
}
}   // namespace f4m_142b52240
