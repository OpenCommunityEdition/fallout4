#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "Actor.h"

// @f4 0x140f24c60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f24c70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f24c70

// @f4 0x140f24cb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f24cc0 {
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
}   // namespace f4m_140f24cc0

// @f4 0x140f24d00
// MovementAvoidanceManager::MovementAvoidanceManager   movementavoidancemanager.cpp:31
namespace f4m_140f24d10 {
class IMovementAvoidanceManager;
class MovementAvoidanceManager;

extern IMovementAvoidanceManager* DAT_145ad2fc0;    // IMovementAvoidanceManager* pInstanceS
extern MovementAvoidanceManager* DAT_145a6bd98;     // MovementAvoidanceManager* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() throw();
};

struct AvoidanceLock_140f24d10 : BSSpinLock
{
    AvoidanceLock_140f24d10() throw() { owningThread = 0; lockCount = 0; }
};

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class IMovementAvoidanceManager : public BSTSingletonSDM<IMovementAvoidanceManager>
{
public:
    IMovementAvoidanceManager() throw() {}
    virtual ~IMovementAvoidanceManager();
};

class MovementAvoidanceManager : public IMovementAvoidanceManager, public BSTSingletonSDM<MovementAvoidanceManager>
{
public:
    MovementAvoidanceManager();
    virtual ~MovementAvoidanceManager();

    struct AvoidanceData { char pad[0x10]; };
    struct Actors : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
    {
        Actors() throw() {}
    };

    AvoidanceLock_140f24d10 Lock;   // 0x0c
    Actors HighActors;      // 0x18
};

template <>
inline BSTSingletonSDM<IMovementAvoidanceManager>::BSTSingletonSDM() throw()
{
    DAT_145ad2fc0 = static_cast<IMovementAvoidanceManager*>(this);
}

template <>
inline BSTSingletonSDM<MovementAvoidanceManager>::BSTSingletonSDM() throw()
{
    DAT_145a6bd98 = static_cast<MovementAvoidanceManager*>(this);
}

// src: PC_PDB_2019 0x140f24d10
MovementAvoidanceManager::MovementAvoidanceManager()
{
}
}   // namespace f4m_140f24d10

// @f4 0x140f24d90
// MovementAvoidanceManager::~MovementAvoidanceManager   movementavoidancemanager.cpp:37
namespace f4m_140f24da0 {
extern void* DAT_145a6bd98;
extern void* DAT_145ad2fc0;

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_140f24da0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_140f24da0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager() throw()
    {
        DAT_145ad2fc0 = 0;
    }
};

class MovementAvoidanceBase_140f24da0 : public IMovementAvoidanceManager
{
public:
    virtual ~MovementAvoidanceBase_140f24da0() throw()
    {
        DAT_145a6bd98 = 0;
    }
};

class MovementAvoidanceManager : public MovementAvoidanceBase_140f24da0
{
public:
    virtual ~MovementAvoidanceManager() throw();

    char pad08[0x10];
    Array_140f24da0 items;      // 0x18
};

MovementAvoidanceManager::~MovementAvoidanceManager() throw()
{
}
}   // namespace f4m_140f24da0

// @f4 0x140f24e10
// MovementAvoidanceManager::Update   movementavoidancemanager.cpp:134
namespace f4m_140f24e20 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1458cee98[];
extern unsigned char hPlayer[];
void BSSpinLock_Lock(__int64, int);
void BSTArray_CopyTo(__int64, __int64);
unsigned char CollectHighActorsAvoidanceData_op_call(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);

void MovementAvoidanceManager_Update(__int64 a0)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1042;
    __int64 v1043;
    unsigned int v1044;
    __int64 v_lh2;
    unsigned char v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    int v_lh0;
    __int64 v1050;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    int v_lh1;
    __int64 v1079;
    __int64 v1080;
    unsigned int v1081;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1110;
    unsigned int v1111;
    __int64 v1112;
    __int64 v1126;
    __int64 t19;
    int v_w_rax;
    __int64 t23;
    int t25;
    v1005 = (__int64)((__int64)(*(__int64*)DAT_1458cee98));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (unsigned int)(*(int*)((char*)(v1005) + 32));
    v1009 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1006);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1006));
    BSTArrayBase_ctor((__int64)(v1009));
    v1023 = (__int64)((__int64)DAT_142c49db8);
    v1024 = (unsigned int)(v1008 + (unsigned int)1);
    v1025 = (unsigned int)((unsigned int)(v1006) + (unsigned int)44);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1026 = (__int64)((__int64)&lframe + (__int64)16);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1026);
    BSTArrayBase_InitialReserve((__int64)(v1028), (__int64)(v1027), (int)((int)(v1024)), (int)((int)(v1025)));
    v1042 = (__int64)((__int64)(*(__int64*)DAT_1458cee98));
    v1043 = (__int64)((__int64)&lframe + (__int64)16);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1044 = (unsigned int)((unsigned int)(v1006));
    v_lh2 = (__int64)(v1043);
    v1045 = (unsigned char)((unsigned char)1);
    if ((unsigned int)*(int*)((char*)(v1042) + 80) > v1044) {
        L140f24ea0:;
        if (v1045 != (unsigned char)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1042) + 64));
            v1047 = (unsigned int)(v1044);
            v1048 = (__int64)((__int64)&v_lh0);
            v1049 = (unsigned int)(*(int*)((char*)(v1046) + (v1047)*4));
            v_lh0 = (int)(v1049);
            v1050 = (__int64)((__int64)&v_lh2);
            v1045 = (unsigned char)CollectHighActorsAvoidanceData_op_call((__int64)(v1050), (__int64)(v1048));
            v1044 = (unsigned int)(v1044 + (unsigned int)1);
            if (v1044 < (unsigned int)*(int*)((char*)(v1042) + 80)) goto L140f24ea0;
        }
    }
    v1063 = (unsigned int)((int)(*(int*)hPlayer));
    v1064 = (__int64)((__int64)&v_lh1);
    v1065 = (__int64)((__int64)&v_lh2);
    v_lh1 = (int)(v1063);
    CollectHighActorsAvoidanceData_op_call((__int64)(v1065), (__int64)(v1064));
    v1079 = (__int64)(v1007 + (__int64)12);
    v1080 = (__int64)(v1079);
    v1081 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1080), (int)((int)(v1081)));
    v1095 = (__int64)(v1007 + (__int64)24);
    v1096 = (__int64)((__int64)&lframe + (__int64)16);
    BSTArray_CopyTo((__int64)(v1096), (__int64)(v1095));
    if (v1079 != (__int64)0) {
        v1110 = (unsigned int)(*(int*)((char*)(v1079) + 4));
        v1111 = (unsigned int)(v1110 + (unsigned int)(-1));
        if (v1111 == (unsigned int)0) {
            *(int*)((char*)(v1079)) = (int)((unsigned int)(v1006));
            _mm_mfence();
            t19 = (__int64)((__int64)&*(int*)((char*)(v1079) + 4));
            v_w_rax = (int)_InterlockedCompareExchange((long*)(t19), (long)((int)(v1006)), (long)((int)(v1110)));
            goto L140f24f21;
        }
        t23 = (__int64)((__int64)&*(int*)((char*)(v1079) + 4));
        t25 = (int)_InterlockedDecrement((long*)(t23));
    }
    L140f24f21:;
    if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1006) {
        v1112 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1112));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1006));
    }
    v1126 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1126));
    return;
}
}   // namespace f4m_140f24e20

// @f4 0x140f25390
// MovementAvoidanceManager::GetAvoidancePriority   movementavoidancemanager.cpp:197
namespace f4m_140f253a0 {
class MovementAvoidanceManager;

// src: reasoned layout: the two-part result (both parts -2 when there is nothing to report)
struct AvoidanceResult {
    int32_t first;
    int32_t second;
};

extern AvoidanceResult MovementAvoidancePriority_MaxPrioritySC;  // the empty result (-2, -2)

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x41 is the type this needs)
struct AvoidanceForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function: the actor's value interface at +0x128 of the form (slots 5 and 14)
class AvoidanceActorValues {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual float v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual float v14();
};

AvoidanceForm* TESForm_GetFormByNumericID(uint32_t formID);  // TESForm::GetFormByID (modding-community name)
void MovementAvoidanceManager_GetAvoidancePriorityHelper(MovementAvoidanceManager* manager, AvoidanceForm* form, uint32_t formID, float a, float b,
                   AvoidanceResult* result);  // the avoidance computation for the form

// src: RTTI (slot 3 of MovementAvoidanceManager's vtable); the function's name is not known. Clears the result,
// then fills it for the form with that ID (type 0x41) from the two values its interface at +0x128 gives.
void MovementAvoidanceManager_GetAvoidancePriority(MovementAvoidanceManager* manager, uint32_t formID, AvoidanceResult* result)
{
    result->first = MovementAvoidancePriority_MaxPrioritySC.first;
    result->second = MovementAvoidancePriority_MaxPrioritySC.second;
    AvoidanceForm* form = TESForm_GetFormByNumericID(formID);
    if (form && form->formType == 0x41) {
        AvoidanceActorValues* values = reinterpret_cast<AvoidanceActorValues*>(reinterpret_cast<char*>(form) + 0x128);
        MovementAvoidanceManager_GetAvoidancePriorityHelper(manager, form, formID, values->v14(), values->v05(), result);
    }
}
}   // namespace f4m_140f253a0

// @f4 0x140f25450
// MovementAvoidanceManager::GetAvoidancePriority   movementavoidancemanager.cpp:217
namespace f4m_140f25460 {
class MovementAvoidanceManager;

// src: reasoned layout: the two-part result (both parts -2 when there is nothing to report)
struct AvoidanceResult {
    int32_t first;
    int32_t second;
};

extern AvoidanceResult MovementAvoidancePriority_MaxPrioritySC;  // the empty result (-2, -2)

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x41 is the type this needs)
struct AvoidanceForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

AvoidanceForm* TESForm_GetFormByNumericID(uint32_t formID);  // TESForm::GetFormByID (modding-community name)
void MovementAvoidanceManager_GetAvoidancePriorityHelper(MovementAvoidanceManager* manager, AvoidanceForm* form, uint32_t formID, float a, float b,
                   AvoidanceResult* result);  // the avoidance computation for the form

// src: RTTI (slot 2 of MovementAvoidanceManager's vtable); the function's name is not known. Clears the result,
// then fills it for the form with that ID when the form has type 0x41.
void MovementAvoidanceManager_GetAvoidancePriority_2(MovementAvoidanceManager* manager, uint32_t formID, float a, float b, AvoidanceResult* result)
{
    result->first = MovementAvoidancePriority_MaxPrioritySC.first;
    result->second = MovementAvoidancePriority_MaxPrioritySC.second;
    AvoidanceForm* form = TESForm_GetFormByNumericID(formID);
    if (form && form->formType == 0x41) {
        MovementAvoidanceManager_GetAvoidancePriorityHelper(manager, form, formID, a, b, result);
    }
}
}   // namespace f4m_140f25460

// @f4 0x140f254e0
// MovementAvoidanceManager::CanActorDetectActorForAvoidance   movementavoidancemanager.cpp:260
namespace f4m_140f254f0 {
class TESWorldSpace;

class TESForm
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual TESWorldSpace* GetWorldspace() const;     // slot 242 (+0x790)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad08[0xc];
    unsigned int iFormID;       // +0x14
    char pad18[2];
    unsigned char cFormType;    // +0x1a
};

class Actor : public TESForm
{
public:
    bool CanDetectActor(Actor* apTarget);
    bool QFlag26() const { return (uiActorFlags >> 26) & 1; }
    char pad20[0x2d0 - 0x20];
    unsigned int uiActorFlags;  // +0x2d0
};

extern Actor* pPlayer_f;   // the player

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const = 0;
};

class MovementAvoidanceManager : public IMovementAvoidanceManager
{
public:
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const;
};


static inline bool CanDetectPlayerInWorld(Actor* apActor)
{
    if (pPlayer_f->GetWorldspace())
    {
        Actor* pPlayer = pPlayer_f;
        if (apActor->GetWorldspace() == pPlayer->GetWorldspace())
            return true;
    }
    return apActor->CanDetectActor(pPlayer_f);
}

// src: PC_PDB_2019 0x140f254f0
bool MovementAvoidanceManager::CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const
{
    bool bResult = true;
    if (aiOtherActor == pPlayer_f->iFormID)
    {
        TESForm* pForm = TESForm::GetFormByNumericID(aiThisActor);
        if (pForm && pForm->cFormType == 0x41)
        {
            Actor* pActor = static_cast<Actor*>(pForm);
            bResult = pActor->QFlag26() ? true : CanDetectPlayerInWorld(pActor);
        }
    }
    return bResult;
}
}   // namespace f4m_140f254f0

// @f4 0x140f255a0
// MovementAvoidanceManager::GetAvoidancePriorityHelper   movementavoidancemanager.cpp:237
namespace f4m_140f255b0 {
extern "C" bool Actor_ShouldBeAvoided(void* self);
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" bool MovementControllerNPC_GetAIDriven(void* self);
extern "C" float DAT_142c4b1b8;
extern "C" uint32_t MovementAvoidancePriority_MaxPrioritySC;
extern "C" uint32_t DAT_1438a92e4;
extern "C" uint32_t MovementAvoidancePriority_StaticPrioritySC;
extern "C" uint32_t DAT_1438a92ec;
extern "C" uint32_t MovementAvoidancePriority_MinPrioritySC;
extern "C" uint32_t DAT_146594b3c;

struct OutPair_140f255b0 {
    uint32_t a;
    uint32_t b;
};

extern "C" void MovementAvoidanceManager_GetAvoidancePriorityHelper(void* self, void* obj, uint32_t arg3, float arg4, float arg5, OutPair_140f255b0* out)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(obj, 0);
    if (!r) {
        if (Actor_ShouldBeAvoided(obj)) {
            void* p = Actor_QMovementControllerNPC(obj);
            if (*reinterpret_cast<void**>(p) != nullptr) {
                void* q = Actor_QMovementControllerNPC(obj);
                if (MovementControllerNPC_GetAIDriven(*reinterpret_cast<void**>(q))) {
                    void* r2 = Actor_QMovementControllerNPC(obj);
                    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(r2)) + 0x128;
                    void** vtbl2 = *reinterpret_cast<void***>(base);
                    bool r3 = reinterpret_cast<bool(*)(uint8_t*)>(vtbl2[4])(base);
                    if (r3 && arg5 >= DAT_142c4b1b8) {
                        out->a = static_cast<uint32_t>(static_cast<int64_t>(arg4));
                        out->b = arg3;
                        return;
                    }
                    out->a = MovementAvoidancePriority_MaxPrioritySC;
                    out->b = DAT_1438a92e4;
                    return;
                }
            }
            out->a = MovementAvoidancePriority_StaticPrioritySC;
            out->b = DAT_1438a92ec;
            return;
        }
    }
    out->a = MovementAvoidancePriority_MinPrioritySC;
    out->b = DAT_146594b3c;
}
}   // namespace f4m_140f255b0

// @f4 0x140f256e0
// <lambda_a8010a47c6d6882e42fde881c4e9f649>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f256f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a8010a47_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f256f0

// @f4 0x140f25760
// <lambda_48a3ad93496e30203f6a148a2317ad46>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f25770 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_48a3ad93_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f25770

// @f4 0x140f257f0
// <lambda_50f6dee2fab8ebbc10f157de7e5bdb8a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f25800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_50f6dee2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f25800

// @f4 0x140f25810
// <lambda_50f6dee2fab8ebbc10f157de7e5bdb8a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f25820 {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* DAT_1438ccfd8;

bool BSResource_EntryDB_Force(ResourceRegistry* registry, const ResourceHandle& handle);

bool lambda_50f6dee2(const ResourceHandle& handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f25820

// @f4 0x140f25860
// <lambda_17be0609c9aeb69d8b9bc8003ec8a1cd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f25870 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f25870 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f25870 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f25870* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140f25870* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_17be0609_op_call(void* context, Entry140f25870** item)
{
    EntryManager140f25870* manager = DAT_1438ccfd0;
    Entry140f25870* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f25870

// @f4 0x140f258b0
// <lambda_17be0609c9aeb69d8b9bc8003ec8a1cd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f258c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_17be0609(ManagedObject* const& object)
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
}   // namespace f4m_140f258c0

// @f4 0x140f25910
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::Add<IMovementAvoidanceManager::AvoidanceData,float>   bstarray.inl:641
namespace f4m_140f25920 {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// One avoidance record: six floats, three integer fields and two more floats.
// src: reasoned name
struct AvoidanceRecord
{
    float m_f00;    // +0x00
    float m_f04;    // +0x04
    float m_f08;    // +0x08
    float m_f0c;    // +0x0c
    float m_f10;    // +0x10
    float m_f14;    // +0x14
    int32_t m_i18;  // +0x18
    int32_t m_i1c;  // +0x1c
    int32_t m_i20;  // +0x20
    float m_f24;    // +0x24
    float m_f28;    // +0x28
};

// The avoidance storage: a scrap array of 0x30-byte records.  src: reasoned name
struct AvoidanceStorage : public BSScrapArrayAllocator
{
public:
    void* m_pItems;          // +0x08
    uint32_t m_uiCapacity;   // +0x10
    uint32_t m_uiUnused14;   // +0x14
    BSTArrayBase m_base;     // +0x18
};

void ConstructWeightedAvoidanceRecords(AvoidanceStorage* self, uint32_t index,
                                       uint32_t count, const AvoidanceRecord& record,
                                       float weight);

// Appends one avoidance record and fills it in, returning its index or -1.
// src: reasoned name
uint32_t BSTArray_Add(AvoidanceStorage* self, const AvoidanceRecord* record, float weight)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t index = self->m_base.AddUninitialized(allocator, capacity, 0x30);
    if (index != 0xFFFFFFFF)
    {
        AvoidanceRecord copy;
        copy.m_f00 = record->m_f00;
        copy.m_f04 = record->m_f04;
        copy.m_f08 = record->m_f08;
        copy.m_f0c = record->m_f0c;
        copy.m_f10 = record->m_f10;
        copy.m_f14 = record->m_f14;
        copy.m_i18 = record->m_i18;
        copy.m_i1c = record->m_i1c;
        copy.m_i20 = record->m_i20;
        copy.m_f24 = record->m_f24;
        copy.m_f28 = record->m_f28;
        ConstructWeightedAvoidanceRecords(self, index, 1, copy, weight);
    }
    return index;
}
}   // namespace f4m_140f25920

// @f4 0x140f25b80
// ArrayQuickSortRecursive<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_140f25b90 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140f25b90

// @f4 0x140f25c10
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::ConstructItems<IMovementAvoidanceManager::AvoidanceData const &>   bstarray.inl:1352
namespace f4m_140f25c20 {
struct AvoidancePoint {
    float x, y, z;
    AvoidancePoint(const AvoidancePoint &p) : x(p.x), y(p.y), z(p.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &key) : index(key.index), detail(key.detail) {}
};

struct AvoidanceRecord {
    AvoidancePoint position;
    AvoidancePoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameterA, parameterB;
};

void BSTArray_ConstructItems(AvoidanceRecord **storage, unsigned first, unsigned count, const AvoidanceRecord &value) {
    AvoidanceRecord *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) AvoidanceRecord(value);
}
}   // namespace f4m_140f25c20

// @f4 0x140f25e20
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::ConstructItems<IMovementAvoidanceManager::AvoidanceData,float>   bstarray.inl:1366
namespace f4m_140f25e30 {
struct AvoidancePoint {
    float x, y, z;
    AvoidancePoint(const AvoidancePoint &p) : x(p.x), y(p.y), z(p.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &key) : index(key.index), detail(key.detail) {}
};

struct AvoidanceRecord {
    AvoidancePoint position;
    AvoidancePoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameterA, parameterB;
};

struct WeightedAvoidanceRecord {
    AvoidanceRecord obstacle;
    float weight;

    WeightedAvoidanceRecord(const AvoidanceRecord& value, float weight)
        : obstacle(value), weight(weight) {}
};

class ScrapHeap;
struct AvoidanceStorage {
    ScrapHeap* heap;
    WeightedAvoidanceRecord* entries;
};

// src: reasoned from the neighboring avoidance record constructor
void ConstructWeightedAvoidanceRecords(AvoidanceStorage* storage, unsigned first, unsigned count,
                                      const AvoidanceRecord& value, float weight)
{
    WeightedAvoidanceRecord* next = storage->entries + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) WeightedAvoidanceRecord(value, weight);
}
}   // namespace f4m_140f25e30

// @f4 0x140f26050
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::CopyTo<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140f26060 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f26060Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140f26060Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown140f26060Point {
    Unknown140f26060Point& operator=(const Unknown140f26060Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The priority of an avoiding actor.  src: PC_PDB_2019 (MovementAvoidancePriority layout)
struct Unknown140f26060Priority {
    Unknown140f26060Priority& operator=(const Unknown140f26060Priority& other)
    {
        iPriority = other.iPriority;
        iTieBreaker = other.iTieBreaker;
        return *this;
    }

    uint32_t iPriority;
    uint32_t iTieBreaker;
};

// One actor to avoid.  src: PC_PDB_2019 (IMovementAvoidanceManager::AvoidanceData layout)
struct Unknown140f26060AvoidanceData {
    Unknown140f26060Point Location;
    Unknown140f26060Point MovementDirection;
    Unknown140f26060Priority Priority;
    uint32_t ActorID;
    float ActorRadius;
    float MovementSpeed;
};

// A position in an array.
class Unknown140f26060Iterator {
public:
    explicit Unknown140f26060Iterator(const Unknown140f26060AvoidanceData* item) : item(item) {}
    const Unknown140f26060AvoidanceData*& Get() { return item; }
    const Unknown140f26060AvoidanceData& operator*() const { return *item; }
    Unknown140f26060Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f26060Iterator& other) const { return item != other.item; }

    const Unknown140f26060AvoidanceData* item;
};

class Unknown140f26060HeapArray;

// BSTArray<AvoidanceData, BSTArrayHeapAllocator>::SetSize and ::ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_SetSize(Unknown140f26060HeapArray* array, uint32_t size);
void BSTArray_ConstructItems(Unknown140f26060HeapArray* array, uint32_t index, uint32_t count, const Unknown140f26060AvoidanceData& item);

// A BSTArray<AvoidanceData> on the heap allocator.
class Unknown140f26060HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f26060AvoidanceData& operator[](uint32_t index) { return static_cast<Unknown140f26060AvoidanceData*>(data)[index]; }
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140f26060ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray<AvoidanceData> on the scrap allocator.
class Unknown140f26060ScrapArray {
public:
    Unknown140f26060Iterator begin() const
    {
        const Unknown140f26060AvoidanceData* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown140f26060AvoidanceData*>(allocator.data);
        }
        return Unknown140f26060Iterator(first);
    }
    Unknown140f26060Iterator end() const
    {
        const Unknown140f26060AvoidanceData* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140f26060AvoidanceData*>(allocator.data) + base.size;
        }
        return Unknown140f26060Iterator(last);
    }

    // CopyTo: copies every entry of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo(Unknown140f26060HeapArray& arDestArray) const;

    Unknown140f26060ScrapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140f26060
bool Unknown140f26060ScrapArray::BSTArray_CopyTo(Unknown140f26060HeapArray& arDestArray) const
{
    if (arDestArray.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize(&arDestArray, base.size);
        return true;
    } else {
        if (arDestArray.capacity < base.size) {
            Unknown140f26060Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, base.size, sizeof(Unknown140f26060AvoidanceData))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown140f26060Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown140f26060AvoidanceData));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140f26060

// @f4 0x140f26270
// ProcessLists::ForHighProcessArray<`anonymous namespace'::CollectHighActorsAvoidanceData>   processlists.h:413
namespace f4m_140f26280 {
extern "C" bool CollectHighActorsAvoidanceData_op_call(void* self, uint32_t* value);

struct Cls_140838e50 {
    uint8_t unk00[0x40];
    uint32_t* data;
    uint8_t unk48[0x8];
    uint32_t count;
};

extern "C" void ProcessLists_ForHighProcessArray(Cls_140838e50* self, void* arg)
{
    uint32_t i = 0;
    bool ok = true;
    if (self->count > 0) {
        do {
            if (!ok) {
                break;
            }
            uint32_t value = self->data[i];
            ok = CollectHighActorsAvoidanceData_op_call(arg, &value);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_140f26280

// @f4 0x140f262d0
// QuickSort<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,TupleUtils::SecondObjectSortingFunctor<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140f262e0 {
// The array whose elements are being sorted: the element buffer sits at +0x08 and
// the element count at +0x18.  A partition/search context is threaded through the
// helper calls in the second argument.
struct SortableArray {
    void*       reserved0;
    void*       elements;
    void*       reserved10;
    uint32_t    count;
};

struct SortContext;

uint32_t ArrayPartitionRecursive(SortableArray* array, SortContext* context, uint32_t begin, uint32_t end);
void ArrayQuickSortRecursive_f(SortableArray* array, SortContext* context, uint32_t begin, uint32_t end);

// Top level sort driver: partition the whole range, then sort the two sides.
void QuickSort_f(SortableArray* array, SortContext* context)
{
    uint32_t n = array->count;
    if (n <= 1)
        return;

    uint32_t last = n - 1;
    if (last == 0)
        return;

    uint32_t pivot = ArrayPartitionRecursive(array, context, 0, last);
    if (pivot != 0)
        ArrayQuickSortRecursive_f(array, context, 0, pivot - 1);
    if (pivot < array->count - 1)
        ArrayQuickSortRecursive_f(array, context, pivot + 1, last);
}
}   // namespace f4m_140f262e0

// @f4 0x140f26350
// BSScrapArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float> >::BSScrapArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float> >   bsscraparray.inl:23
namespace f4m_140f26360 {
struct InitializedOwner140f26360 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140f26360* BSScrapArray_ctor(InitializedOwner140f26360* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140f26360

// @f4 0x140f26380
// BSScrapArray<IMovementAvoidanceManager::AvoidanceData>::BSScrapArray<IMovementAvoidanceManager::AvoidanceData>   bsscraparray.inl:35
namespace f4m_140f26390 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IMovementAvoidanceManager::AvoidanceData>: a BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>.
class IMovementAvoidanceManager_AvoidanceDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IMovementAvoidanceManager_AvoidanceDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IMovementAvoidanceManager_AvoidanceDataScrapArray* IMovementAvoidanceManager_AvoidanceDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
    return this;
}
}   // namespace f4m_140f26390

// @f4 0x140f263f0
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140f26400 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f26400

// @f4 0x140f26420
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140f26430 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
class IMovementAvoidanceManager_AvoidanceDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IMovementAvoidanceManager_AvoidanceDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IMovementAvoidanceManager_AvoidanceDataScrapBSTArray* IMovementAvoidanceManager_AvoidanceDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
    return this;
}
}   // namespace f4m_140f26430

// @f4 0x140f26490
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f264a0 {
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
}   // namespace f4m_140f264a0

// @f4 0x140f266b0
// BSScrapArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float> >::~BSScrapArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float> >
namespace f4m_140f266c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f266c0

// @f4 0x140f266e0
// BSScrapArray<IMovementAvoidanceManager::AvoidanceData>::~BSScrapArray<IMovementAvoidanceManager::AvoidanceData>
namespace f4m_140f266f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f266f0

// @f4 0x140f26710
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140f26720 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f26720

// @f4 0x140f26740
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::~BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140f26750 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140f26750

// @f4 0x140f26770
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::~BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f26780 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementAvoidanceManager_AvoidanceDataArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f26780

// @f4 0x140f26d10
// BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>::`scalar deleting destructor'
namespace f4m_140f26d20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTTuple_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140f26d20

// @f4 0x140f26d60
// IMovementAvoidanceManager::AvoidanceData::`scalar deleting destructor'
namespace f4m_140f26d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IMovementAvoidanceManager_AvoidanceData_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140f26d70

// @f4 0x140f26db0
// IMovementAvoidanceManager::`scalar deleting destructor'
namespace f4m_140f26dc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d473e8[];
extern char* DAT_145ad2fc0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* IMovementAvoidanceManager_scalar_deleting_destructor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d473e8;
    DAT_145ad2fc0 = 0;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140f26dc0

// @f4 0x140f26e10
// MovementAvoidanceManager::`scalar deleting destructor'
namespace f4m_140f26e20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAvoidanceManager;

void MovementAvoidanceManager_dtor(MovementAvoidanceManager* object);  // MovementAvoidanceManager's destructor

// src: RTTI (slot 0 of MovementAvoidanceManager's vtable, .?AVMovementAvoidanceManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementAvoidanceManager* object, unsigned int flags)
{
    MovementAvoidanceManager_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f26e20

// @f4 0x140f26e70
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::Add   bstarray.inl:616
namespace f4m_140f26e80 {
class ScrapHeap;

// IMovementAvoidanceManager::AvoidanceData  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct AvoidanceData {
    AvoidanceData() : index(0xFFFFFFFF), count(0) {}

    uint8_t unset00[0x18];  // src: reasoned (not set by the constructor)
    uint32_t index;  // src: reasoned (-1: none)
    uint32_t count;  // src: reasoned (0)
    uint8_t unset20[0xC];  // src: reasoned (not set by the constructor)
};

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
struct AvoidanceDataArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t AvoidanceDataArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AvoidanceData));
    if (index != (uint32_t)-1) {
        new (&static_cast<AvoidanceData*>(data)[index]) AvoidanceData;
    }
    return index;
}
}   // namespace f4m_140f26e80

// @f4 0x140f26ed0
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f26ee0 {
extern void BSTArray_ConstructItems(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize2C(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x2c);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140f26ee0

// @f4 0x140f26f40
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f26f50 {
struct BSTTupleIMovementAvoidanceManager_AvoidanceDataFloat;  // BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>
class ScrapHeap;

// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>, BSScrapArrayAllocator>
struct BSTTupleIMovementAvoidanceManager_AvoidanceDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIMovementAvoidanceManager_AvoidanceDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>) */);
}
}   // namespace f4m_140f26f50

// @f4 0x140f26f80
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f26f90 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData
class ScrapHeap;

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementAvoidanceManager_AvoidanceDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
}
}   // namespace f4m_140f26f90

// @f4 0x140f26fc0
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f26fd0 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementAvoidanceManager_AvoidanceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
}
}   // namespace f4m_140f26fd0

// @f4 0x140f27000
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f27010 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f27010

// @f4 0x140f27030
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f27040 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140f27040

// @f4 0x140f27060
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f27070 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementAvoidanceManager_AvoidanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f27070

// @f4 0x140f27130
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f27140 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 44);
}
}   // namespace f4m_140f27140

// @f4 0x140f271b0
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140f271c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_140f271c0

// @f4 0x140f271f0
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140f27200 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 44);
}
}   // namespace f4m_140f27200

// @f4 0x140f27230
// BSTArray<IMovementAvoidanceManager::AvoidanceData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f27240 {
// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// src: PC_PDB_2019 (IMovementAvoidanceManager::AvoidanceData, 0x2c bytes; only its constructor is used here)
class IMovementAvoidanceManager
{
public:
    struct AvoidanceData
    {
        AvoidanceData() : uiAvoidanceID(0xFFFFFFFF), uiFlags(0) {}

        float fData[6];             // 00
        uint32_t uiAvoidanceID;     // 18
        uint32_t uiFlags;           // 1c
        float fExtra[3];            // 20
    };
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize(uint32_t aiNewSize);   // SetSize (not bound in the symbol map yet)

    T* GetData() const { return (T*)this->data; }
    uint32_t GetCapacity() const { return this->capacity; }

private:
    __forceinline void ConstructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = GetData() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            new (pItem) T();
            ++pItem;
        }
    }
    __forceinline void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = GetData() + auiStart;
        for (uint32_t i = auiCount; i != 0; --i)
        {
            pItem->~T();
            ++pItem;
        }
    }
};

// src: PC_PDB_2019 0x140f27240
template <class T, class Allocator>
bool BSTArray<T, Allocator>::BSTArray_SetSize(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (GetData())
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = GetCapacity();
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                ConstructItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructItems(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}

template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::BSTArray_SetSize(uint32_t aiNewSize);
}   // namespace f4m_140f27240

// @f4 0x140f27330
// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_140f27340 {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t size);

struct FUN_140f27340_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void BSTArray_Swap(FUN_140f27340_Struct* self, uint32_t srcIndex, uint32_t destIndex)
{
    uint8_t* base = self->data;
    uint32_t destIdx = destIndex;
    uint8_t* src = base + static_cast<uint64_t>(destIdx) * 0x30;
    uint32_t srcIdx = srcIndex;
    uint8_t* dest = base + static_cast<uint64_t>(srcIdx) * 0x30;
    uint8_t out[0x30];
    BSTArrayInternal_SwapElements(dest, src, out, 0x30);
}
}   // namespace f4m_140f27340

// @f4 0x140f27370
// BSTArrayInternal::SwapItems<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>,48>::Swap   bstarray.inl:1231
namespace f4m_140f27380 {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_Swap(void* first, void* second)
{
    char temporary[0x30];
    BSTArrayInternal_SwapElements(first, second, temporary, 0x30);
}
}   // namespace f4m_140f27380

// @f4 0x142aae5b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aae5c0 {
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
}   // namespace f4m_142aae5c0

// @f4 0x142aae5e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aae5f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aae5f0

// @f4 0x142aae5f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aae600 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aae600

// @f4 0x142aae600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aae610 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aae610

// @f4 0x142aae610
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aae620 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aae620

// @f4 0x142aae620
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aae630 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aae630

// @f4 0x142aae640
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aae650 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aae650

// @f4 0x142aae660
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aae670 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aae670

// @f4 0x142aae6e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aae6f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aae6f0

// @f4 0x142aae700
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aae710 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aae710

// @f4 0x142aae720
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aae730 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aae730

// @f4 0x142aae740
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aae750 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aae750

// @f4 0x142aae760
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aae770 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad2fb4;
extern float DAT_145ad2fb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad2fb4 = fBS2HkScaleSC_f;
	DAT_145ad2fb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aae770

// @f4 0x142aae790
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aae7a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad2fa4;
extern float DAT_145ad2fa8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad2fa4 = fHk2BSScaleSC;
	DAT_145ad2fa8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aae7a0

// @f4 0x142be4fb0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be4fc0 {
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
void DestroyNiPtrArray_142be4fc0() {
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
}   // namespace f4m_142be4fc0

// @f4 0x142be5010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be5020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be5020

// @f4 0x142be5020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be5030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be5030

// @f4 0x142be5030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be5040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be5040
