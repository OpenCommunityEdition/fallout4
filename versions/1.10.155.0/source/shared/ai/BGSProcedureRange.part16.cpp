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

// @f4 0x1400242c0
// BSPathingSolution::InsertPathingNode   bspathingsolution.h:427
namespace f4m_1400242c0 {
extern "C" uint8_t BSTArray_Insert(void* p);
uint32_t BSPathingSolution_InsertPathingNode(void* self)
{
    return (uint32_t)BSTArray_Insert((char*)self + 0x90);
}
}   // namespace f4m_1400242c0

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

// @f4 0x142b51c90
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142b51ca0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142b51ca0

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
