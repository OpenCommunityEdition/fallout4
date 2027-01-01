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
