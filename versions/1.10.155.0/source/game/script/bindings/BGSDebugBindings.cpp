#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include <cstdlib>

// @f4 0x1413b8f50
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413b8f60 {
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
}   // namespace f4m_1413b8f60

// @f4 0x1413b8f70
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413b8f80 {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool lambda_3763db3e_op_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413b8f80

// @f4 0x1413b8fb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1413b8fc0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413b8fc0

// @f4 0x1413b8fc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413b8fd0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8fd0

// @f4 0x1413b9010
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413b9020 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413b9020 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413b9020 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413b9020* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1413b9020* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1413b9020** item)
{
    EntryManager1413b9020* manager = DAT_1458cd0a0;
    Entry1413b9020* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413b9020

// @f4 0x1413b9070
// <lambda_8e87a220b7fc3cc3ae175f937dc1607f>::operator()   aiprocess.h:1380
namespace f4m_1413b9080 {
void BSTArray_Add(void* target);

int32_t lambda_8e87a220_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_1413b9080

// @f4 0x1413b90a0
// <lambda_c418db3e5b308fe056e2891189dda0ff>::operator()   aiprocess.h:1395
namespace f4m_1413b90b0 {
void BSTArray_Add_2(void* target);

int32_t lambda_c418db3e_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_1413b90b0

// @f4 0x1413b90c0
// <lambda_9cd504357b97daa38289ab6d4d35e93f>::operator()   bgsbasealias.h:166
namespace f4m_1413b90d0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_9cd50435_op_call: notify the optional object, then report success.
int lambda_9cd50435_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1413b90d0

// @f4 0x1413b90f0
// <lambda_9cd504357b97daa38289ab6d4d35e93f>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1413b9100 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_9cd50435(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413b9100

// @f4 0x1413b91e0
// GameScript::`anonymous namespace'::latentST_Debug_CenterOnCellAndWait   bgsdebugbindings.cpp:177
namespace f4m_1413b91f0 {
struct Variable;

struct Obj_1413b91f0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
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
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188(uint32_t arg, void* data) = 0;
};

union First_1413b91f0 {
    uint64_t packed;                    
    uint32_t tag;                       
    float number;                       
};

struct Block_1413b91f0 {
    First_1413b91f0 first;              
    uint64_t unk08;                     
    uint64_t unk10;                     
};

void* BSTSingletonImplicit_QInstance(Obj_1413b91f0* obj, uint32_t arg2, void* arg3, void* arg4);
bool GameScript_LatentPlayerMover_TryMovePlayer(void* result, void* arg4, uint32_t zero, uint32_t arg2, Obj_1413b91f0* obj);
int BSScript_TypeInfo_GetRawType(void* data);
void BSScript_Variable_Cleanup(Variable*);

bool GameScript_latentST_Debug_CenterOnCellAndWait(Obj_1413b91f0* obj, uint32_t arg2, void* arg3, void* arg4)
{
    void* result = BSTSingletonImplicit_QInstance(obj, arg2, arg3, arg4);
    if (GameScript_LatentPlayerMover_TryMovePlayer(result, arg4, 0, arg2, obj))
        return true;

    Block_1413b91f0 block;
    block.first.packed = 0;
    block.first.tag = 4;
    uint64_t bits = block.first.packed;
    block.first.number = 0.0f;
    block.unk10 = 0;
    block.unk08 = bits;

    if (BSScript_TypeInfo_GetRawType(&block.unk08) == 4)
        block.unk10 = block.first.tag;

    obj->unk188(arg2, &block.unk08);
    BSScript_Variable_Cleanup((Variable*)&block.unk08);
    return true;
}
}   // namespace f4m_1413b91f0

// @f4 0x1413b9290
// GameScript::`anonymous namespace'::latentST_Debug_PlayerMoveToAndWait   bgsdebugbindings.cpp:196
namespace f4m_1413b92a0 {
// src: PC_PDB_2019 0x1413b92a0
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kOther, kInt, kFloat = 4, kString, kBool };
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend struct VariableAccess;
};
struct VariableAccess { static void cleanup(Variable& v) { v.Cleanup(); } };
} // namespace BSScript
extern "C" void* BSTSingletonImplicit_QInstance(void);
extern "C" bool GameScript_LatentPlayerMover_TryMovePlayer(void* mover, void const* text, unsigned int one, unsigned int stackID, void* vm);
struct VmTable {
    void* pad[0x188 / 8];
    void (*setVariable)(void* vm, unsigned int stackID, BSScript::Variable* value);
};
struct Frame { BSScript::TypeInfo temp; BSScript::Variable var; };
extern "C" bool GameScript_latentST_Debug_PlayerMoveToAndWait(void* apVM, unsigned int auiStackID, void* a3, BSFixedString const& arg1)
{
    if (GameScript_LatentPlayerMover_TryMovePlayer(BSTSingletonImplicit_QInstance(), (void const*)&arg1, 1, auiStackID, apVM))
        return true;
    Frame frame;
    frame.temp.raw = 0;
    frame.temp.type = BSScript::TypeInfo::kFloat;
    unsigned __int64 saved = frame.temp.raw;
    *(float*)&frame.temp = 0.0f;
    BSScript::Variable& var = frame.var;
    var.VarType.raw = saved;
    var.uiValue = 0;
    if (var.VarType.GetRawType() == BSScript::TypeInfo::kFloat)
        var.uiValue = *(unsigned int*)&frame.temp;
    VmTable* table = *(VmTable**)apVM;
    table->setVariable(apVM, auiStackID, &var);
    BSScript::VariableAccess::cleanup(var);
    return true;
}
}   // namespace f4m_1413b92a0

// @f4 0x1413b9340
// GameScript::`anonymous namespace'::st_Debug_CloseUserLog   bgsdebugbindings.cpp:214
namespace f4m_1413b9350 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& arLogName);
};
extern GameVM* DAT_1458d3308;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "CloseUserLog" (native function of the script class Debug)
void CloseUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arLogName)
{
    DAT_1458d3308->CloseUserLog(arLogName);
}

}
}   // namespace f4m_1413b9350

// @f4 0x1413b9640
// GameScript::`anonymous namespace'::st_Debug_EnableAI   bgsdebugbindings.cpp:336
namespace f4m_1413b9650 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class ProcessLists
{
public:
    void ProcessLists_EnableAI(bool abEnable);   // stores the switch and stops high-process movement when it is off
};
extern ProcessLists* DAT_1458cee98;   // the actor process lists

namespace GameScript {

// src: STRING "EnableAI" (native function of the script class Debug)
void EnableAI(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    DAT_1458cee98->ProcessLists_EnableAI(abEnable);
}

}
}   // namespace f4m_1413b9650

// @f4 0x1413b9660
// GameScript::`anonymous namespace'::st_Debug_EnableCollisions   bgsdebugbindings.cpp:350
namespace f4m_1413b9670 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class TES
{
public:
    void TES_SetCollisionState(bool abDisabled);   // passes the switch to the physics world
};
extern TES* tes;
extern bool TES_bCollisionDisable;   // collisions are off

namespace GameScript {

// src: STRING "EnableCollisions" (native function of the script class Debug)
void EnableCollisions(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    TES_bCollisionDisable = !abEnable;
    tes->TES_SetCollisionState(TES_bCollisionDisable);
}

}
}   // namespace f4m_1413b9670

// @f4 0x1413b9740
// <lambda_da6d0106f826a51eef51f0140b59e8c2>::operator()   bgsdebugbindings.cpp:378
namespace f4m_1413b9750 {
void ActorKnowledge_ClearDetectionState(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_da6d0106_op_call(void* p0, void* p1, char* p2)
{
    char* v1 = *reinterpret_cast<char**>(p2);
    ActorKnowledge_ClearDetectionState(v1);
    return 1;
}
}   // namespace f4m_1413b9750

// @f4 0x1413b9760
// <lambda_da6d0106f826a51eef51f0140b59e8c2>::<helper_func_cdecl>   bgsdebugbindings.cpp:381
namespace f4m_1413b9770 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void ActorKnowledge_ClearDetectionState(unsigned __int64);

unsigned int lambda_da6d0106(void*, Arg1* apArg1)
{
	ActorKnowledge_ClearDetectionState(apArg1->u0);
	return 1;
}
}   // namespace f4m_1413b9770

// @f4 0x1413b97a0
// <lambda_92bab009aa1b143c341c5697f980fff6>::operator()   bgsdebugbindings.cpp:385
namespace f4m_1413b97b0 {
struct RefBase_1413b97b0 {
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
    int pad;
};

struct Target_1413b97b0 {
    char pad[0x20];
    RefBase_1413b97b0 ref;
    char pad2[0x300 - 0x20 - 16];
    void* handler;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* id, Target_1413b97b0** out) throw();
void AIProcess_ForEachActorKnowledge(void* handler, void* arg) throw();

struct Visitor_1413b97b0 {
    void* arg;

    bool lambda_92bab009_op_call(const uint32_t* id);
};

bool Visitor_1413b97b0::lambda_92bab009_op_call(const uint32_t* id)
{
    Target_1413b97b0* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(id, &found);
    Target_1413b97b0* obj = found;
    if (obj) {
        if (obj->handler)
            AIProcess_ForEachActorKnowledge(obj->handler, arg);
        RefBase_1413b97b0* r = &obj->ref;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0)
            r->Destroy();
    }
    return true;
}
}   // namespace f4m_1413b97b0

// @f4 0x1413b9820
// GameScript::`anonymous namespace'::st_Debug_EnableMenus   bgsdebugbindings.cpp:407
namespace f4m_1413b9830 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class UI
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240;
    bool bMenusEnabled;   // 0x248
};
extern UI* DAT_1458d0898;   // the menu system

namespace GameScript {

// src: STRING "EnableMenus" (native function of the script class Debug)
void EnableMenus(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, bool abEnable)
{
    DAT_1458d0898->bMenusEnabled = abEnable;
}

}
}   // namespace f4m_1413b9830

// @f4 0x1413b9840
// GameScript::`anonymous namespace'::st_Debug_GetConfigName   bgsdebugbindings.cpp:421
namespace f4m_1413b9850 {
char* BGSVersion_GetConfigName();
void BSFixedString_ctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetConfigName(char* arg0)
{
    char* result1 = BGSVersion_GetConfigName();
    BSFixedString_ctor(arg0, result1);
    return arg0;
}
}   // namespace f4m_1413b9850

// @f4 0x1413b9870
// GameScript::`anonymous namespace'::st_Debug_GetPlatformName   bgsdebugbindings.cpp:437
namespace f4m_1413b9880 {
char* BGSVersion_GetTargetFileName();
void BSFixedString_ctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetPlatformName(char* arg0)
{
    char* result1 = BGSVersion_GetTargetFileName();
    BSFixedString_ctor(arg0, result1);
    return arg0;
}
}   // namespace f4m_1413b9880

// @f4 0x1413b98a0
// GameScript::`anonymous namespace'::st_Debug_GetVersionNumber   bgsdebugbindings.cpp:453
namespace f4m_1413b98b0 {
char* BGSVersion_GetVersionNumber();
void BSFixedString_ctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_st_Debug_GetVersionNumber(char* arg0)
{
    char* result1 = BGSVersion_GetVersionNumber();
    BSFixedString_ctor(arg0, result1);
    return arg0;
}
}   // namespace f4m_1413b98b0

// @f4 0x1413b98d0
// GameScript::`anonymous namespace'::st_Debug_MessageBox   bgsdebugbindings.cpp:469
namespace f4m_1413b98e0 {
extern void* DAT_1458d0ae8;

void MessageMenuManager_CreateOKMessage(void*, const char*, void*, int, uint32_t, uint8_t);
void* BSFixedString_QString(void*);

void GameScript_st_Debug_MessageBox(void*, void*, void*, void* object)
{
    MessageMenuManager_CreateOKMessage(DAT_1458d0ae8, "DEBUG", BSFixedString_QString(object), 0, 5, 0);
}
}   // namespace f4m_1413b98e0

// @f4 0x1413b9910
// GameScript::`anonymous namespace'::st_Debug_Notification   bgsdebugbindings.cpp:491
namespace f4m_1413b9920 {
void SendHUDMessage_ShowHUDMessage(void*, int, bool, bool);
void* BSFixedString_QString(void*);
uint32_t BSFixedString_QLength(void*);

void GameScript_st_Debug_Notification(void*, void*, void*, void* object)
{
    if (BSFixedString_QLength(object) != 0) {
        SendHUDMessage_ShowHUDMessage(BSFixedString_QString(object), 0, true, true);
    }
}
}   // namespace f4m_1413b9920

// @f4 0x1413b9950
// GameScript::`anonymous namespace'::st_Debug_OpenUserLog   bgsdebugbindings.cpp:508
namespace f4m_1413b9960 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class GameVM
{
public:
    bool OpenUserLog(const BSFixedString& arLogName);
};
extern GameVM* DAT_1458d3308;   // the script virtual machine of the game

namespace GameScript {

// src: STRING "OpenUserLog" (native function of the script class Debug)
bool OpenUserLog(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arLogName)
{
    return DAT_1458d3308->OpenUserLog(arLogName);
}

}
}   // namespace f4m_1413b9960

// @f4 0x1413b9970
// GameScript::`anonymous namespace'::st_Debug_QuitGame   bgsdebugbindings.cpp:523
namespace f4m_1413b9980 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class Main
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    unsigned int unk20;
    bool bQuitGame;   // 0x24
};
extern Main* appMain;   // the main program object

namespace GameScript {

// src: STRING "QuitGame" (native function of the script class Debug)
void QuitGame(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*)
{
    appMain->bQuitGame = true;
}

}
}   // namespace f4m_1413b9980

// @f4 0x1413b9990
// GameScript::`anonymous namespace'::st_Debug_SetGodMode   bgsdebugbindings.cpp:536
namespace f4m_1413b99a0 {
class PlayerCharacter { public: static void SetGodMode(bool); };

void GameScript_st_Debug_SetGodMode(void*, void*, void*, bool enabled)
{
    PlayerCharacter::SetGodMode(enabled);
}
}   // namespace f4m_1413b99a0

// @f4 0x1413b9b70
// GameScript::`anonymous namespace'::st_Debug_StartStackProfiling   bgsdebugbindings.cpp:588
namespace f4m_1413b9b80 {
extern char DAT_142d8dce0;
extern char DAT_142d93650;
extern void* DAT_1458d3308;

void* GameVM_GetProfiler(void* object);
void GameScript_Profiler_RegisterStackForProfile(void* object, uint32_t stackId);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void GameScript_st_Debug_StartStackProfiling(void* vm, uint32_t stackId, void* base)
{
    void* gameVM = GameVM_GetProfiler(DAT_1458d3308);
    if (gameVM != 0) {
        GameScript_Profiler_RegisterStackForProfile(gameVM, stackId);
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = &DAT_142d93650;
        BSFixedString_ctor_2(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 1);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413b9b80

// @f4 0x1413b9c10
// GameScript::`anonymous namespace'::st_Debug_StartStackRootProfiling   bgsdebugbindings.cpp:606
namespace f4m_1413b9c20 {
// GameScript::`anonymous namespace'::st_Debug_StartStackRootProfiling  // src: PDB 1.10.155

struct BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    virtual ~BSIntrusiveRefCounted() {}
    long refCount;
};

struct ObjectTypeInfo : BSIntrusiveRefCounted  // src: PDB 1.10.155
{
    char pad10[0x30];
    unsigned int eLinkedValid;
};

struct SmartTypePtr  // src: PDB 1.10.155
{
    ObjectTypeInfo* pPtr;
};

struct IObjectHandlePolicy;  // src: PDB 1.10.155

struct IObjectHandlePolicyVtbl  // src: PDB 1.10.155
{
    char pad0[0x30];
    unsigned __int64 (__fastcall *EmptyHandle)(IObjectHandlePolicy* self);
};

struct IObjectHandlePolicy  // src: PDB 1.10.155
{
    IObjectHandlePolicyVtbl* vftable;
};

struct IVirtualMachine;  // src: PDB 1.10.155

enum ErrorSeverity : unsigned int  // src: PDB 1.10.155
{
    ERR_WARNING = 1,
    ERR_ERROR = 2,
};

struct ICachedErrorMessage;  // src: PDB 1.10.155

struct IVirtualMachineVtbl  // src: PDB 1.10.155
{
    char pad0[0x40];
    bool (__fastcall *GetScriptObjectType)(IVirtualMachine* self, const BSFixedString* name, SmartTypePtr* out);
    char pad48[0x150];
    IObjectHandlePolicy* (__fastcall *GetObjectHandlePolicy)(IVirtualMachine* self);
    char pad198[0x40];
    void (__fastcall *PostCachedErrorToLogger)(IVirtualMachine* self, const void* msg, unsigned int stackID, ErrorSeverity severity);
};

struct IVirtualMachine  // src: PDB 1.10.155
{
    IVirtualMachineVtbl* vftable;
};

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl: vftable, Message, sCachedValue.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const void* Message;
    BSFixedString sCachedValue;
};

struct Profiler;  // src: PDB 1.10.155

struct StartRootFunctor  // src: PDB 1.10.155
{
    const BSFixedString* arg1;
};

extern unsigned __int64 DAT_1458d3308;
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142d93650[];
extern const unsigned char DAT_142d9ca80[];

extern "C" {
    Profiler* GameVM_GetProfiler(unsigned __int64 instance);
    void GameScript_Profiler_RegisterStackRootForProfile(Profiler* profiler, const BSFixedString* name, unsigned __int64 handle);
    unsigned __int64 BSScript_Object_GetHandle(const void* object);
    void BSScript_IVirtualMachine_PostErrorToLogger(IVirtualMachine* vm, const StartRootFunctor* functor, unsigned int stackID, ErrorSeverity severity);
    void BSFixedString_ctor_2(BSFixedString* self);
    void BSFixedString_dtor(BSFixedString* self);
    void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);
    void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);
}

void GameScript_st_Debug_StartStackRootProfiling(IVirtualMachine* apVM, unsigned int auiStackID, void* formal,
                   const BSFixedString* arg1, const void* arg2)
{
    SmartTypePtr objType;
    StartRootFunctor functor;
    const BSFixedString* messageArg;
    CachedErrorMessage typeError;
    const BSFixedString** typeMessage;
    CachedErrorMessage disabledError;
    const char* disabledText;
    Profiler* profiler;

    profiler = GameVM_GetProfiler(DAT_1458d3308);
    if (profiler != nullptr)
    {
        objType.pPtr = nullptr;
        if (apVM->vftable->GetScriptObjectType(apVM, arg1, &objType) && objType.pPtr != nullptr)
        {
            if ((objType.pPtr->eLinkedValid & 3) == 3)
            {
                unsigned __int64 handle;
                if (arg2 != nullptr)
                {
                    handle = BSScript_Object_GetHandle(arg2);
                }
                else
                {
                    IObjectHandlePolicy* policy = apVM->vftable->GetObjectHandlePolicy(apVM);
                    handle = policy->vftable->EmptyHandle(policy);
                }
                GameScript_Profiler_RegisterStackRootForProfile(profiler, arg1, handle);
            }
            else
            {
                functor.arg1 = arg1;
                BSScript_IVirtualMachine_PostErrorToLogger(apVM, &functor, auiStackID, ERR_ERROR);
            }
        }
        else
        {
            messageArg = arg1;
            BSScript_ICachedErrorMessage_ctor(&typeError);
            typeError.vftable = DAT_142d9ca80;
            typeMessage = &messageArg;
            typeError.Message = typeMessage;
            BSFixedString_ctor_2(&typeError.sCachedValue);
            apVM->vftable->PostCachedErrorToLogger(apVM, &typeError, auiStackID, ERR_ERROR);
            BSFixedString_dtor(&typeError.sCachedValue);
            BSScript_ICachedErrorMessage_dtor(&typeError);
        }

        ObjectTypeInfo* pPtr = objType.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
        {
            delete pPtr;
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&disabledError);
        disabledError.vftable = DAT_142d8dce0;
        disabledText = DAT_142d93650;
        disabledError.Message = disabledText;
        BSFixedString_ctor_2(&disabledError.sCachedValue);
        apVM->vftable->PostCachedErrorToLogger(apVM, &disabledError, auiStackID, ERR_WARNING);
        BSFixedString_dtor(&disabledError.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&disabledError);
    }
}
}   // namespace f4m_1413b9c20

// @f4 0x1413b9de0
// <lambda_eeee8a2b7599902d348807be9d50ed4b>::operator()   bgsdebugbindings.cpp:627
namespace f4m_1413b9df0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString_1413b9df0
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString_1413b9df0() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

extern const char DAT_142d9c028[];

void BSStringT_SPrintF(LocalString_1413b9df0* string, const char* format, ...);
const char* BSFixedString_QString(void* name);

void lambda_eeee8a2b_op_call(void** name, BSFixedString* result)
{
    LocalString_1413b9df0 text;
    BSStringT_SPrintF(&text, DAT_142d9c028, BSFixedString_QString(*name));
    *result = text.c_str();
}
}   // namespace f4m_1413b9df0

// @f4 0x1413b9e60
// <lambda_7e91d12d711383fc0174610f7bf22454>::operator()   bgsdebugbindings.cpp:637
namespace f4m_1413b9e70 {
extern char DAT_142c4bb83[];
extern char DAT_142d9c060[];
struct Buffer_14274e200 {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* BSFixedString_QString(void* name);
void BSStringT_SPrintF(Buffer_14274e200* buffer, const char* format, ...);
void BSFixedString_op_shift_left(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void lambda_7e91d12d_op_call(void** name, void* message)
{
    Buffer_14274e200 buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF(&buffer, DAT_142d9c060, BSFixedString_QString(*name));
    BSFixedString_op_shift_left(message, buffer.text ? buffer.text : DAT_142c4bb83);
}
}   // namespace f4m_1413b9e70

// @f4 0x1413b9f90
// GameScript::`anonymous namespace'::st_Debug_StopStackProfiling   bgsdebugbindings.cpp:673
namespace f4m_1413b9fa0 {
extern char DAT_142d8dce0;
extern char DAT_142d93650;
extern void* DAT_1458d3308;

void* GameVM_GetProfiler(void* object);
void GameScript_Profiler_UnregisterStackForProfile(void* object, uint32_t stackId);
void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_2(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void GameScript_st_Debug_StopStackProfiling(void* vm, uint32_t stackId, void* base)
{
    void* gameVM = GameVM_GetProfiler(DAT_1458d3308);
    if (gameVM != 0) {
        GameScript_Profiler_UnregisterStackForProfile(gameVM, stackId);
    } else {
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.lambda = &DAT_142d93650;
        BSFixedString_ctor_2(&message.cachedMessage);

        void** vmVtable = *(void***)vm;
        typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
        ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
        report(vm, &message, stackId, 1);

        BSFixedString_dtor(&message.cachedMessage);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413b9fa0

// @f4 0x1413ba030
// GameScript::`anonymous namespace'::st_Debug_StopStackRootProfiling   bgsdebugbindings.cpp:691
namespace f4m_1413ba040 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual Object2* vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, int);
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
};

struct StackObj20
{
    void* m0; // +0x0
    const char* m8; // +0x8
};

extern unsigned char DAT_142d8dce0[];
extern void* DAT_1458d3308;
void* GameScript_Profiler_UnregisterStackRootForProfile(void*, void*, void*);
void* GameVM_GetProfiler(void*, int, void*);
void* BSFixedString_ctor_2(void*);
void* BSFixedString_dtor(void*);
void* BSScript_Object_GetHandle(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Debug_StopStackRootProfiling(Object* apArg1, int apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    void* result = GameVM_GetProfiler(DAT_1458d3308, apArg2, apArg3);
    if (result != 0)
    {
        if (apArg5 != 0)
        {
            void* result2 = BSScript_Object_GetHandle(apArg5);
            GameScript_Profiler_UnregisterStackRootForProfile(result, apArg4, result2);
            return;
        }
        Object2* result4 = (Object2*)apArg1->vf51();
        void* result5 = result4->vf6();
        GameScript_Profiler_UnregisterStackRootForProfile(result, apArg4, result5);
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&tmp);
        tmp.m0 = DAT_142d8dce0;
        tmp.m8 = "Script profiling is disabled - profiling request ignored";
        BSFixedString_ctor_2(tmp2);
        apArg1->vf60(&tmp, apArg2, 1);
        BSFixedString_dtor(tmp2);
        BSScript_ICachedErrorMessage_dtor(&tmp);
    }
}
}   // namespace f4m_1413ba040

// @f4 0x1413ba120
// GameScript::`anonymous namespace'::st_Debug_Trace   bgsdebugbindings.cpp:715
namespace f4m_1413ba130 {
// Papyrus Debug.Trace native (name is context only). Severity 0 to 2 goes to the VM trace log;
// anything higher reports an out-of-range error through the VM first.

extern char DAT_143818dc0;        // trace enable flag
extern void *DAT_1458d3308;       // VM singleton pointer
extern char DAT_142d8dfc8;        // error message vtable

struct CachedErrorMessage {
    void *vtable;                 // +0x00
    char *message;                // +0x08
};

struct StringTemporary {
    void *field_00;
};

typedef void (*LogErrorFunction)(void *virtualMachine, CachedErrorMessage *message, uint32_t stackId, uint32_t category);

int BSsprintf(char *buffer, size_t size, const char *format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage *object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage *object);
void BSFixedString_ctor_2(StringTemporary *string);
void BSFixedString_dtor(StringTemporary *string);
const char *BSFixedString_QString(const void *text);
void GameVM_LogMessage(void *virtualMachine, const char *message, uint32_t severity);

void GameScript_st_Debug_Trace(void *virtualMachine, uint32_t stackId, void *unused, const void *text, uint32_t severity)
{
    if (DAT_143818dc0 != 0) {
        if (severity >= 3) {
            char buffer[0x80];
            BSsprintf(buffer, 0x80, "Trace error severity is out of range: %u", severity);
            CachedErrorMessage errorMessage;
            BSScript_ICachedErrorMessage_ctor(&errorMessage);
            errorMessage.vtable = &DAT_142d8dfc8;
            errorMessage.message = buffer;
            StringTemporary messageName;
            BSFixedString_ctor_2(&messageName);
            void **vtable = *reinterpret_cast<void ***>(virtualMachine);
            reinterpret_cast<LogErrorFunction>(vtable[60])(virtualMachine, &errorMessage, stackId, 2);
            BSFixedString_dtor(&messageName);
            BSScript_ICachedErrorMessage_dtor(&errorMessage);
        } else {
            const char *message = BSFixedString_QString(text);
            GameVM_LogMessage(DAT_1458d3308, message, severity);
        }
    }
}
}   // namespace f4m_1413ba130

// @f4 0x1413ba210
// GameScript::`anonymous namespace'::st_Debug_TraceFunction   bgsdebugbindings.cpp:742
namespace f4m_1413ba220 {
extern char DAT_143818dc0;
extern char DAT_142d8dfc8;
extern void* DAT_1458d3308;

struct CachedErrorMessage {
    void* vtable;
    char* text;
};

struct StaticFunctionTag;

struct VirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void TraceStack(const CachedErrorMessage& message, unsigned int stackId, int severity);
};

int BSsprintf(char* buffer, size_t size, const char* format, ...);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor_2(BSFixedString* temp);
void BSFixedString_dtor(BSFixedString* temp);
const char* BSFixedString_QString(const BSFixedString* text);
void GameVM_LogMessage(void* gameVM, const char* text, unsigned int severity);
void GameVM_DumpStackFrameToLog(void* gameVM, unsigned int stackId, int flag);

// Papyrus native body: traces a message through the game VM, or traces a range error when the severity is 3 or more.
void GameScript_st_Debug_TraceFunction(VirtualMachine* virtualMachine, unsigned int stackId, StaticFunctionTag* tag, const BSFixedString* text, unsigned int severity)
{
    if (DAT_143818dc0 != 0) {
        if (severity >= 3) {
            char buffer[0x80];
            BSsprintf(buffer, 0x80, "Trace error severity is out of range: %u", severity);
            CachedErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vtable = &DAT_142d8dfc8;
            message.text = buffer;
            BSFixedString temp;
            BSFixedString_ctor_2(&temp);
            virtualMachine->TraceStack(message, stackId, 2);
            BSFixedString_dtor(&temp);
            BSScript_ICachedErrorMessage_dtor(&message);
        } else {
            const char* plainText = BSFixedString_QString(text);
            GameVM_LogMessage(DAT_1458d3308, plainText, severity);
            GameVM_DumpStackFrameToLog(DAT_1458d3308, stackId, 1);
        }
    }
}
}   // namespace f4m_1413ba220

// @f4 0x1413ba310
// GameScript::`anonymous namespace'::st_Debug_TraceStack   bgsdebugbindings.cpp:772
namespace f4m_1413ba320 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void* vf60(void*, int, uint32_t);
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_142d8dfc8[];
extern unsigned char DAT_143818dc0;
void* BSsprintf(void*, int, const char*, uint32_t);
void* BSFixedString_ctor_2(void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*, int, void*, void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);

void GameScript_st_Debug_TraceStack(Object* apArg1, int apArg2, void* apArg3, void* apArg4, uint32_t apArg5)
{
    unsigned char tmp[128];
    StackObj20 tmp2;
    unsigned char tmp3[16];
    if (DAT_143818dc0 != 0)
    {
        if (apArg5 >= 3)
        {
            BSsprintf(tmp, 0x80, "Trace error severity is out of range: %u", apArg5);
            BSScript_ICachedErrorMessage_ctor(&tmp2);
            tmp2.m0 = DAT_142d8dfc8;
            tmp2.m8 = tmp;
            BSFixedString_ctor_2(tmp3);
            apArg1->vf60(&tmp2, apArg2, 2);
            BSFixedString_dtor(tmp3);
            BSScript_ICachedErrorMessage_dtor(&tmp2);
            return;
        }
        void* result7 = BSFixedString_QString(apArg4, apArg2, apArg3, apArg4);
        BSScript_ICachedErrorMessage_ctor(&tmp2);
        tmp2.m8 = result7;
        tmp2.m0 = DAT_142d8dce0;
        BSFixedString_ctor_2(tmp3);
        apArg1->vf60(&tmp2, apArg2, apArg5);
        BSFixedString_dtor(tmp3);
        BSScript_ICachedErrorMessage_dtor(&tmp2);
    }
}
}   // namespace f4m_1413ba320

// @f4 0x1413ba560
// GameScript::BindDebugToScript   bgsdebugbindings.cpp:842
namespace f4m_1413ba570 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

// Dispatch tables of the BSScript native function classes used by the Debug script.
extern const void* const DAT_142d9a5f8[]; // NativeFunction0<StaticFunctionTag, void>
extern const void* const DAT_142d9a6d8[]; // NativeFunction1<StaticFunctionTag, void, const BSFixedString&>
extern const void* const DAT_142d9c0d8[]; // NativeFunction1<StaticFunctionTag, bool, const BSFixedString&>
extern const void* const DAT_142d9c198[]; // NativeLatentFunction1<StaticFunctionTag, float, const BSFixedString&>
extern const void* const DAT_142d9c448[]; // NativeFunction1<StaticFunctionTag, void, bool>
extern const void* const DAT_142d9c548[]; // NativeFunction0<StaticFunctionTag, BSFixedString>
extern const void* const DAT_142d9c8a8[]; // NativeFunction2<StaticFunctionTag, void, const BSFixedString&, unsigned int>
extern const void* const DAT_142d9c998[]; // NativeFunction3<StaticFunctionTag, bool, const BSFixedString&, const BSFixedString&, unsigned int>

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

// Out-of-line constructors of the functions whose parameter is a script object type.
NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction1_ctor_3(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);
NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction* function, const char* name, const char* scriptClass,
                              NativeCallback callback, VirtualMachine*& machine);

// Native implementations of the Debug script functions.
void GameScript_st_Debug_CenterOnCell();
void GameScript_latentST_Debug_CenterOnCellAndWait();
void GameScript_latentST_Debug_PlayerMoveToAndWait();
void GameScript_st_Debug_CloseUserLog();
void GameScript_st_Debug_DumpAliasData();
void GameScript_st_Debug_DumpEventRegistrations();
void GameScript_st_Debug_EnableAI();
void GameScript_st_Debug_EnableCollisions();
void GameScript_st_Debug_EnableDetection();
void GameScript_st_Debug_EnableMenus();
void GameScript_st_Debug_GetConfigName();
void GameScript_st_Debug_GetPlatformName();
void GameScript_st_Debug_GetVersionNumber();
void GameScript_st_Debug_MessageBox();
void GameScript_st_Debug_Notification();
void GameScript_st_Debug_OpenUserLog();
void GameScript_st_Debug_QuitGame();
void GameScript_st_Debug_SetGodMode_2();
void f_2_st_Debug_ShowRefPosition_Debug_ShowRefPosition();
void GameScript_st_Debug_StartScriptProfiling();
void GameScript_st_Debug_StartStackProfiling();
void GameScript_st_Debug_StartStackRootProfiling();
void GameScript_st_Debug_StopScriptProfiling();
void GameScript_st_Debug_StopStackProfiling();
void GameScript_st_Debug_StopStackRootProfiling();
void GameScript_st_Debug_Trace();
void GameScript_st_Debug_TraceFunction();
void GameScript_st_Debug_TraceStack();
void GameScript_st_Debug_TraceUser();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction3(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second, ScriptType::Kind third)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 3);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    function->parameters[2].type = ScriptType(third);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* NewFunction3(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second, ScriptType::Kind third)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructFunction3(function, name, scriptClass, callback, dispatch, result, first, second, third)
        : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

// Registers the native functions of the Debug script with the virtual machine.
void GameScript_BindDebugToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction1("CenterOnCell", "Debug", GameScript_st_Debug_CenterOnCell, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("CenterOnCellAndWait", "Debug", GameScript_latentST_Debug_CenterOnCellAndWait, DAT_142d9c0d8,
                                                 DAT_142d9c198, ScriptType::kFloat, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("PlayerMoveToAndWait", "Debug", GameScript_latentST_Debug_PlayerMoveToAndWait, DAT_142d9c0d8,
                                                 DAT_142d9c198, ScriptType::kFloat, ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("CloseUserLog", "Debug", GameScript_st_Debug_CloseUserLog, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "CloseUserLog", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor, "DumpAliasData", "Debug", GameScript_st_Debug_DumpAliasData, machine));
    machine->SetCallableFromTasklets("Debug", "DumpAliasData", true);
    machine->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction1_ctor_2, "DumpEventRegistrations", "Debug", GameScript_st_Debug_DumpEventRegistrations, machine));
    machine->SetCallableFromTasklets("Debug", "DumpEventRegistrations", true);
    machine->BindNativeMethod(NewFunction1("EnableAI", "Debug", GameScript_st_Debug_EnableAI, DAT_142d9c448, ScriptType::kNone,
                                           ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableCollisions", "Debug", GameScript_st_Debug_EnableCollisions, DAT_142d9c448,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableDetection", "Debug", GameScript_st_Debug_EnableDetection, DAT_142d9c448,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("EnableMenus", "Debug", GameScript_st_Debug_EnableMenus, DAT_142d9c448,
                                           ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(
        NewFunction0("GetConfigName", "Debug", GameScript_st_Debug_GetConfigName, DAT_142d9c548, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetConfigName", true);
    machine->BindNativeMethod(
        NewFunction0("GetPlatformName", "Debug", GameScript_st_Debug_GetPlatformName, DAT_142d9c548, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetPlatformName", true);
    machine->BindNativeMethod(
        NewFunction0("GetVersionNumber", "Debug", GameScript_st_Debug_GetVersionNumber, DAT_142d9c548, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "GetVersionNumber", true);
    machine->BindNativeMethod(NewFunction1("MessageBox", "Debug", GameScript_st_Debug_MessageBox, DAT_142d9a6d8, ScriptType::kNone,
                                           ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("Notification", "Debug", GameScript_st_Debug_Notification, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->BindNativeMethod(NewFunction1("OpenUserLog", "Debug", GameScript_st_Debug_OpenUserLog, DAT_142d9c0d8,
                                           ScriptType::kBoolean, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "OpenUserLog", true);
    machine->BindNativeMethod(NewFunction0("QuitGame", "Debug", GameScript_st_Debug_QuitGame, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction1("SetGodMode", "Debug", GameScript_st_Debug_SetGodMode_2, DAT_142d9c448, ScriptType::kNone,
                                           ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_3, "ShowRefPosition", "Debug", f_2_st_Debug_ShowRefPosition_Debug_ShowRefPosition, machine));
    machine->BindNativeMethod(NewFunction1("StartScriptProfiling", "Debug", GameScript_st_Debug_StartScriptProfiling, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "StartScriptProfiling", true);
    machine->BindNativeMethod(
        NewFunction0("StartStackProfiling", "Debug", GameScript_st_Debug_StartStackProfiling, DAT_142d9a5f8, ScriptType::kNone));
    machine->SetCallableFromTasklets("Debug", "StartStackProfiling", true);
    machine->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction2_ctor, "StartStackRootProfiling", "Debug", GameScript_st_Debug_StartStackRootProfiling, machine));
    machine->SetCallableFromTasklets("Debug", "StartStackRootProfiling", true);
    machine->BindNativeMethod(NewFunction1("StopScriptProfiling", "Debug", GameScript_st_Debug_StopScriptProfiling, DAT_142d9a6d8,
                                           ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("Debug", "StopScriptProfiling", true);
    machine->BindNativeMethod(
        NewFunction0("StopStackProfiling", "Debug", GameScript_st_Debug_StopStackProfiling, DAT_142d9a5f8, ScriptType::kNone));
    machine->SetCallableFromTasklets("Debug", "StopStackProfiling", true);
    machine->BindNativeMethod(
        NewObjectFunction(BSScript_NativeFunction2_ctor, "StopStackRootProfiling", "Debug", GameScript_st_Debug_StopStackRootProfiling, machine));
    machine->SetCallableFromTasklets("Debug", "StopStackRootProfiling", true);
    machine->BindNativeMethod(NewFunction2("Trace", "Debug", GameScript_st_Debug_Trace, DAT_142d9c8a8, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "Trace", true);
    machine->BindNativeMethod(NewFunction2("TraceFunction", "Debug", GameScript_st_Debug_TraceFunction, DAT_142d9c8a8,
                                           ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceFunction", true);
    machine->BindNativeMethod(NewFunction2("TraceStack", "Debug", GameScript_st_Debug_TraceStack, DAT_142d9c8a8, ScriptType::kNone,
                                           ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceStack", true);
    machine->BindNativeMethod(NewFunction3("TraceUser", "Debug", GameScript_st_Debug_TraceUser, DAT_142d9c998,
                                           ScriptType::kBoolean, ScriptType::kString, ScriptType::kString,
                                           ScriptType::kInteger));
    machine->SetCallableFromTasklets("Debug", "TraceUser", true);

    context.Leave();
}
}   // namespace f4m_1413ba570

// @f4 0x1413bbad0
// `GameScript::BindDebugToScript'::`2'::st_Debug_ShowRefPosition::Debug_ShowRefPosition   bgsdebugbindings.cpp:866
namespace f4m_1413bbae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void f_2_st_Debug_ShowRefPosition_Debug_ShowRefPosition_2()
{
}
}   // namespace f4m_1413bbae0

// @f4 0x1413bbae0
// GameScript::CleanupDebugBindings   bgsdebugbindings.cpp:882
namespace f4m_1413bbaf0 {
extern __declspec(thread) uint32_t etMemContextS;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSLog
{
public:
    ~BSLog();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

namespace BSScript
{
    class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x00
};

extern BSLog* pAliasDumpLog;
extern BSSpinLock kAliasDumpLogLock_f;

// The memory context id of the calling thread, saved and restored around the cleanup.
struct SavedContext
{
    uint32_t value;
};

namespace GameScript
{
    // Deletes the alias dump log under its lock.
    // src: PC_PDB_2019 0x1413bbaf0
    void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>&)
    {
        SavedContext saved = { etMemContextS };
        etMemContextS = 0x17;
        kAliasDumpLogLock_f.Lock();
        delete pAliasDumpLog;
        kAliasDumpLogLock_f.Unlock();
        etMemContextS = saved.value;
    }
}
}   // namespace f4m_1413bbaf0

// @f4 0x1413bbbd0
// <lambda_af6afab6cb18df3dbd412b625de86b94>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413bbbe0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_af6afab6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bbbe0

// @f4 0x1413bbc50
// <lambda_4eaa5818bbbf935e7d96e2ba308fb607>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413bbc60 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4eaa5818_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bbc60

// @f4 0x1413bbd00
// <lambda_06c0e42b760b948f2f79c90b9df1d0c7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413bbd10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_06c0e42b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413bbd10

// @f4 0x1413bbd20
// <lambda_06c0e42b760b948f2f79c90b9df1d0c7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413bbd30 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_06c0e42b(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413bbd30

// @f4 0x1413bbd70
// <lambda_1db732e02a486a6e18722a42e03b3d76>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413bbd80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1db732e0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413bbd80

// @f4 0x1413bbdc0
// <lambda_1db732e02a486a6e18722a42e03b3d76>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413bbdd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1db732e0(ManagedObject* const& object)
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
}   // namespace f4m_1413bbdd0

// @f4 0x1413bbe80
// <lambda_e515f5b91e3988b9197f75c142fb3b18>::operator()   aiprocess.h:1441
namespace f4m_1413bbe90 {
// src: modding community (TESForm_1413bbe90, formType at 0x1A)
struct TESForm_1413bbe90
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_1413bbe90* const& form);

struct FormTypeFilter_1413bbe90
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_e515f5b9_op_call(const FormTypeFilter_1413bbe90* filter, TESForm_1413bbe90* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1413bbe90

// @f4 0x1413bbec0
// <lambda_3c123966bbc451a5b28a63a3240226bd>::operator()   aiprocess.h:1453
namespace f4m_1413bbed0 {
// Callback: runs BSTArray_Add_2 on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void BSTArray_Add_2();
};

struct CallbackContext
{
	uint32_t lambda_3c123966_op_call();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::lambda_3c123966_op_call()
{
	(*target)->BSTArray_Add_2();
	return 1;
}
}   // namespace f4m_1413bbed0

// @f4 0x1413bbef0
// <lambda_e4ed656403a6b32e16490af7f1fc8b1a>::operator()   aiprocess.h:1724
namespace f4m_1413bbf00 {
void ActorKnowledge_ClearDetectionState(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_e4ed6564_op_call(void* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>((p1 + 0x8));
    ActorKnowledge_ClearDetectionState(v1);
    return 1;
}
}   // namespace f4m_1413bbf00

// @f4 0x1413bbf30
// <lambda_7f52398ed48d2faff1884a68b3ddc85e>::operator()   aiprocess.h:1441
namespace f4m_1413bbf40 {
struct Form_1413bbf40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1413bbf40
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1413bbf40** form);

struct Functor_1413bbf40
{
    const uint8_t* formType;
    Collector_1413bbf40** collector;

    uint32_t operator()(Form_1413bbf40** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_7f52398e_op_call(Functor_1413bbf40* self, Form_1413bbf40** form)
{
    return (*self)(form);
}
}   // namespace f4m_1413bbf40

// @f4 0x1413bbf60
// BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> >,BSTArrayHeapAllocator>::ForEach<<lambda_e4ed656403a6b32e16490af7f1fc8b1a> >   bstarray.h:700
namespace f4m_1413bbf70 {
struct MenuEntry;
void ActorKnowledge_ClearDetectionState(MenuEntry* entry);

struct MenuEntryRecord
{
    void* key;
    MenuEntry* entry;
};

struct MenuEntryArray
{
    MenuEntryRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t BSTArray_ForEach() const;
};

uint32_t MenuEntryArray::BSTArray_ForEach() const
{
    MenuEntryRecord* end = 0;
    MenuEntryRecord* current = end;
    const uint32_t length = count;
    if (length)
        current = entries;
    if (count)
        end = entries + count;

    for (; current != end; ++current)
        ActorKnowledge_ClearDetectionState(current->entry);
    return 1;
}
}   // namespace f4m_1413bbf70

// @f4 0x1413bbfb0
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<GameScript::`anonymous namespace'::AliasDumpFunctor>   bstarray.h:676
namespace f4m_1413bbfc0 {
struct Item_1413bbfc0;
int GameScript_AliasDumpFunctor_op_call(void* visitor, Item_1413bbfc0* item);

struct ItemList_1413bbfc0
{
    Item_1413bbfc0** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_1413bbfc0** begin() { return size == 0 ? 0 : data; }
    Item_1413bbfc0** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_2(ItemList_1413bbfc0* list, void* visitor)
{
    Item_1413bbfc0** it = list->begin();
    Item_1413bbfc0** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = GameScript_AliasDumpFunctor_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413bbfc0

// @f4 0x1413bc440
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e91d12d711383fc0174610f7bf22454> >::CachedErrorMessageImpl<<lambda_7e91d12d711383fc0174610f7bf22454> >   bsscripterrorlogger.h:159
namespace f4m_1413bc450 {
extern char DAT_142d9ca80;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d9ca80;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413bc450

// @f4 0x1413bc480
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >   bsscripterrorlogger.h:159
namespace f4m_1413bc490 {
extern char DAT_142d9ca68;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_2(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d9ca68;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413bc490

// @f4 0x1413bc4c0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413bc4d0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c548[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c548;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413bc4d0

// @f4 0x1413bc840
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,bool>::NativeFunction1<BSScript::StaticFunctionTag,void,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413bc850 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c448[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_4(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c448;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413bc850

// @f4 0x1413bc8e0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,BSFixedString const &>::NativeFunction1<BSScript::StaticFunctionTag,bool,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413bc8f0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c0d8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_5(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c0d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413bc8f0

// @f4 0x1413bc980
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,unsigned int>::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413bc990 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c8a8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c8a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413bc990

// @f4 0x1413bcb50
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,bool,BSFixedString const &,BSFixedString const &,unsigned int>::NativeFunction3<BSScript::StaticFunctionTag,bool,BSFixedString const &,BSFixedStri   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413bcb60 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9c998[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9c998;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
		kArray[2].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413bcb60

// @f4 0x1413bcc20
// BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>::NativeLatentFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413bcc30 {
extern const void* const DAT_142d9c198; // ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@MAEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::StaticFunctionTag.
class StaticFunctionTagLatentNativeFunction1_1413bcc30
{
public:
    typedef void* Callback;

    StaticFunctionTagLatentNativeFunction1_1413bcc30(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_ctor_5(BSScript::StaticFunctionTagLatentNativeFunction1_1413bcc30* function, const char* name, const char* className,
                   BSScript::StaticFunctionTagLatentNativeFunction1_1413bcc30::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, float, ...> vtable); float is script type 4
StaticFunctionTagLatentNativeFunction1_1413bcc30::StaticFunctionTagLatentNativeFunction1_1413bcc30(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction1_ctor_5(this, name, className, callback, extra);
    vtable = &DAT_142d9c198;
    extra = TypeInfo(4); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413bcc30

// @f4 0x1413bcc80
// GameScript::`anonymous namespace'::LatentPlayerMover::LatentPlayerMover   bgsdebugbindings.cpp:75
namespace f4m_1413bcc90 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
};
extern void* DAT_142d9be88[];
void BSPrecisionTimer_Initialize(Object* apThis);

Object* GameScript_LatentPlayerMover_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142d9be88;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	BSPrecisionTimer_Initialize(apThis);
	return apThis;
}
}   // namespace f4m_1413bcc90

// @f4 0x1413bccd0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e91d12d711383fc0174610f7bf22454> >::~CachedErrorMessageImpl<<lambda_7e91d12d711383fc0174610f7bf22454> >
namespace f4m_1413bcce0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1413bcce0

// @f4 0x1413bccf0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >::~CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >
namespace f4m_1413bcd00 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Entry with a name after a 16-byte base part.
struct NamedEntry
{
    uint8_t baseData[0x10];
    FixedString name;  // 0x10
};

void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(NamedEntry* entry);

// Releases the name, then tears down the base part.
void Internal_CachedErrorMessageImpl_dtor_2(NamedEntry* entry)
{
    BSFixedString_dtor(&entry->name);
    BSScript_ICachedErrorMessage_dtor(entry);
}
}   // namespace f4m_1413bcd00

// @f4 0x1413bcdb0
// GameScript::`anonymous namespace'::LatentPlayerMover::~LatentPlayerMover   bgsdebugbindings.cpp:76
namespace f4m_1413bcdc0 {
extern char DAT_142d2a2a8[];
extern char DAT_142d9be88[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_LatentPlayerMover_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d9be88;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142d2a2a8;
}
}   // namespace f4m_1413bcdc0

// @f4 0x1413bcfc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e91d12d711383fc0174610f7bf22454> >::`scalar deleting destructor'
namespace f4m_1413bcfd0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_32cb6b89 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_32cb6b89* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_32cb6b89* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_32cb6b89* CachedErrorMessageImpl_32cb6b89::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413bcfd0

// @f4 0x1413bd030
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >::`scalar deleting destructor'
namespace f4m_1413bd040 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct StringHandle
{
    const char* text;
};

struct ScriptObject
{
    const void* dispatch;
    uint32_t references;
    StringHandle name;

    ScriptObject* Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t deletionFlags);
};

void BSFixedString_dtor(StringHandle*);
void BSScript_ICachedErrorMessage_dtor(ScriptObject*);

ScriptObject* ScriptObject::Internal_CachedErrorMessageImpl_scalar_deleting_destructor(uint32_t deletionFlags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413bd040

// @f4 0x1413bd0a0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>::`scalar deleting destructor'
namespace f4m_1413bd0b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd0b0

// @f4 0x1413bd100
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSScript::Object *>::`scalar deleting destructor'
namespace f4m_1413bd110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd110

// @f4 0x1413bd160
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413bd170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd170

// @f4 0x1413bd1c0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESQuest *>::`scalar deleting destructor'
namespace f4m_1413bd1d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd1d0

// @f4 0x1413bd220
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,bool>::`scalar deleting destructor'
namespace f4m_1413bd230 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void NF_util_NativeFunctionBase_dtor(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* BSScript_NativeFunction1_scalar_deleting_destructor_4(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::BSScript_NativeFunction1_scalar_deleting_destructor_4(uint32_t deletionFlags)
{
    NF_util_NativeFunctionBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413bd230

// @f4 0x1413bd280
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413bd290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_5(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd290

// @f4 0x1413bd2e0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,unsigned int>::`scalar deleting destructor'
namespace f4m_1413bd2f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd2f0

// @f4 0x1413bd340
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BSScript::Object *>::`scalar deleting destructor'
namespace f4m_1413bd350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd350

// @f4 0x1413bd3a0
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,bool,BSFixedString const &,BSFixedString const &,unsigned int>::`scalar deleting destructor'
namespace f4m_1413bd3b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd3b0

// @f4 0x1413bd400
// BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag,float,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413bd410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413bd410

// @f4 0x1413bd460
// GameScript::`anonymous namespace'::LatentPlayerMover::`scalar deleting destructor'
namespace f4m_1413bd470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d2a2a8[];
extern unsigned char DAT_142d9be88[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_LatentPlayerMover_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d9be88;
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142d2a2a8;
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
}   // namespace f4m_1413bd470

// @f4 0x1413bd4e0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>::StubHandler<BSFixedString,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413bd4f0 {
// A value's type: a small type code, or a pointer to a complex type.
union TypeInfo_1413bd4f0
{
    TypeInfo_1413bd4f0() {}
    TypeInfo_1413bd4f0(uint32_t code)
    {
        raw = 0;
        this->code = code;
    }

    uint32_t code;
    uint64_t raw;
};

struct Variable_1413bd4f0
{
    void BSScript_Variable_FromString(void* text); // stores a string
    void BSScript_Variable_Cleanup();           // destructor

    TypeInfo_1413bd4f0 type;  // 0x00
    uint64_t           value; // 0x08
};

template <class T>
inline void Swap_1413bd4f0(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

struct Name_1413bd4f0
{
    uint64_t unk00;
};

void BSFixedString_dtor(Name_1413bd4f0* name); // destructor

typedef void* (*Getter_1413bd4f0)(Name_1413bd4f0* name, void* object, uint32_t index, uint32_t unk);

struct Owner_1413bd4f0
{
    bool NativeFunction0_StubHandler_CallStub(Getter_1413bd4f0 getter, void* object, uint32_t index, Variable_1413bd4f0* result);
};

// Calls the getter and returns its text as a string variable.
bool Owner_1413bd4f0::NativeFunction0_StubHandler_CallStub(Getter_1413bd4f0 getter, void* object, uint32_t index, Variable_1413bd4f0* result)
{
    Name_1413bd4f0 name;
    void* text = getter(&name, object, index, 0);
    Variable_1413bd4f0 variable;
    variable.type = TypeInfo_1413bd4f0(2);
    variable.value = 0;
    variable.BSScript_Variable_FromString(text);
    Swap_1413bd4f0(variable.type, result->type);
    Swap_1413bd4f0(variable.value, result->value);
    variable.BSScript_Variable_Cleanup();
    BSFixedString_dtor(&name);
    return true;
}
}   // namespace f4m_1413bd4f0

// @f4 0x1413bd570
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,unsigned int>::StubHandler<void,BSFixedString const &,unsigned int,1,BSScript::NativeFunction2<BSScript::StaticFunction   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413bd580 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413bd580)(void* vm, uint32_t stackID, void* base, void* first, uint32_t second);

// src: reasoned name (calls the static native function pointer with no base object and two arguments, then resets the result to none)
bool CallNativeFunction_1413bd580(void* stack, NativeFunction1413bd580 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first, second);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413bd580

// @f4 0x1413bd620
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BSScript::Object *>::StubHandler<void,BSFixedString const &,BSScript::Object *,1,BSScript::NativeFunction2<BSScript::St   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413bd630 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool NativeFunction2_StubHandler_CallStub(ItemSource*, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra, secondExtra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd630

// @f4 0x1413bd6d0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSScript::Object *>::StubHandler<void,BSScript::Object *,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSScript::Object *>::Du   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413bd6e0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool NativeFunction1_StubHandler_CallStub(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd6e0

// @f4 0x1413bd780
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESObjectREFR *>::StubHandler<void,TESObjectREFR *,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESObjectREFR *>::DummyStruct   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413bd790 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub_2: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool NativeFunction1_StubHandler_CallStub_2(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd790

// @f4 0x1413bd830
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESQuest *>::StubHandler<void,TESQuest *,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESQuest *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413bd840 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction1_StubHandler_CallStub_3: calls a callback that takes no item, with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void QNoneValue_2_destroy_noneVar();            // its destructor, run at exit
int atexit_f(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

bool NativeFunction1_StubHandler_CallStub_3(ItemSource*, ItemCallback callback, void* extra, void* context, uint32_t argument,
                   Variable* result)
{
    callback(context, argument, 0, extra);
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return true;
}
}   // namespace f4m_1413bd840

// @f4 0x1413bd8e0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,bool>::StubHandler<void,bool,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413bd8f0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413bd8f0)(void* vm, uint32_t stackID, void* base, bool first);

// src: reasoned name (calls the static native function pointer with no base object and one argument, then resets the result to none)
bool CallNativeFunction_1413bd8f0(void* stack, NativeFunction1413bd8f0 function, bool first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0, first);
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace f4m_1413bd8f0

// @f4 0x1413bda30
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,bool,BSFixedString const &,BSFixedString const &,unsigned int>::StubHandler<bool,BSFixedString const &,BSFixedString const &,unsigned int,1,BSScri   bsscriptnativefunctionimpl.inl:100
namespace f4m_1413bda40 {
// src: PC_PDB_2019 0x1413bda40
typedef bool (*StubFn)(void*, unsigned int, void*, BSFixedString const&, BSFixedString const&, unsigned int);
namespace BSScript { class Variable; }
bool NativeFunction3_StubHandler_CallStub(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
namespace BSScript {
class TypeInfo {
public:
    union { unsigned __int64 raw; struct { unsigned int type; unsigned int reserved; }; };
    enum RawType { RT_Int = 5 };
    RawType GetRawType() const;
};
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
private:
    void Cleanup();
    friend bool f4m_1413bda40::NativeFunction3_StubHandler_CallStub(void*, StubFn, BSFixedString const&, BSFixedString const&, unsigned int, void*, unsigned int, BSScript::Variable&);
};
}
bool NativeFunction3_StubHandler_CallStub(void* formal, StubFn apStub, BSFixedString const& p1,
    BSFixedString const& p2, unsigned int p3, void* apVM, unsigned int auiStackID,
    BSScript::Variable& arRetValue)
{
    bool b = apStub(apVM, auiStackID, 0, p1, p2, p3);
    BSScript::TypeInfo ti;
    ti.raw = 0;
    ti.type = BSScript::TypeInfo::RT_Int;
    BSScript::Variable var;
    var.VarType = ti;
    var.uiValue = 0;
    unsigned __int64 result = (var.VarType.GetRawType() == BSScript::TypeInfo::RT_Int)
                            ? (b ? 1 : 0) : var.uiValue;
    unsigned __int64 oldType = arRetValue.VarType.raw;
    arRetValue.VarType.raw = var.VarType.raw;
    unsigned __int64 oldValue = arRetValue.uiValue;
    var.VarType.raw = oldType;
    var.uiValue = oldValue;
    arRetValue.uiValue = result;
    var.Cleanup();
    return true;
}
}   // namespace f4m_1413bda40

// @f4 0x1413bdae0
// BSScript::TypeTraits<BSScript::Object *>::ExtractFromVariable   bsscripttypetraitsobject.inl:102
namespace f4m_1413bdaf0 {
struct Ret {
    void* m_value;
};

extern "C" void* BSScript_Variable_AsObjectReference();
void* BSScript_TypeTraits_ExtractFromVariable() { return *(void**)((char*)BSScript_Variable_AsObjectReference() + 0x0); }
}   // namespace f4m_1413bdaf0

// @f4 0x1413bdb00
// BSScript::TypeTraits<TESQuest *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413bdb10 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1412c7e30* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef_1412c7e30* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_ExtractFromVariable_2(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x50u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x50u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413bdb10

// @f4 0x1413bdbc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_7e91d12d711383fc0174610f7bf22454> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413bdbd0 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_op_shift_left(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_f(void (*func)(void));
extern "C" void QEmptyString_2_destroy_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d9c060[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// Internal_CachedErrorMessageImpl_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void Internal_CachedErrorMessageImpl_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        BSFixedString_ctor((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_SPrintF(&v6, DAT_142d9c060, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_op_shift_left(&self->sCachedValue, pString);
    }

    BSFixedString_op_assign(arMessage, &self->sCachedValue);
}
}   // namespace f4m_1413bdbd0

// @f4 0x1413bdc90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_eeee8a2b7599902d348807be9d50ed4b> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413bdca0 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_op_shift_left(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_f(void (*func)(void));
extern "C" void QEmptyString_2_destroy_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142d9c028[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// Internal_CachedErrorMessageImpl_GetErrorMsg_2: GetErrorMsg // src: PDB 1.10.155
void Internal_CachedErrorMessageImpl_GetErrorMsg_2(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        BSFixedString_ctor((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_SPrintF(&v6, DAT_142d9c028, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_op_shift_left(&self->sCachedValue, pString);
    }

    BSFixedString_op_assign(arMessage, &self->sCachedValue);
}
}   // namespace f4m_1413bdca0

// @f4 0x1413bdd60
// BSScript::TypeTraits<BSScript::Object *>::GetFromStackFrame   bsscripttypetraitsobject.inl:113
namespace f4m_1413bdd70 {
char* BSScript_Stack_GetStackFrameVariable(char*, char*, uint32_t, uint32_t);
char* BSScript_Variable_AsObjectReference(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_GetFromStackFrame(char* arg0, uint32_t arg1, uint32_t arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    if (arg1 < value1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = BSScript_Stack_GetStackFrameVariable(value2, arg0, arg1, arg2);
        char* result4 = BSScript_Variable_AsObjectReference(result3);
        char* value5 = *reinterpret_cast<char**>(result4);
        return value5;
    }
    return 0;
}
}   // namespace f4m_1413bdd70

// @f4 0x1413bdda0
// BSScript::TypeTraits<TESQuest *>::GetFromStackFrame   bsscripttypetraitsobject.inl:340
namespace f4m_1413bddb0 {
// Looks up element a_index (when in range) through BSScript_Stack_GetStackFrameVariable and passes the result with a_arg to
// BSScript_TypeTraits_ExtractFromVariable_2; out-of-range indices give null.

struct ElementTable;

void* BSScript_Stack_GetStackFrameVariable(void* a_owner, ElementTable* a_table, uint32_t a_index, uint32_t a_flags);
void* BSScript_TypeTraits_ExtractFromVariable_2(void* a_element, void* a_arg);

struct ElementTable
{
	void* BSScript_TypeTraits_GetFromStackFrame_2(uint32_t a_index, uint32_t a_flags, void* a_arg);

	void* owner;      // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t unk20;   // 20
	uint64_t unk28;   // 28
	uint64_t unk30;   // 30
	uint32_t count;   // 38
};

void* ElementTable::BSScript_TypeTraits_GetFromStackFrame_2(uint32_t a_index, uint32_t a_flags, void* a_arg)
{
	if (a_index < count)
		return BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(owner, this, a_index, a_flags), a_arg);
	return 0;
}
}   // namespace f4m_1413bddb0

// @f4 0x1413bdde0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bddf0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bddf0

// @f4 0x1413bddf0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSScript::Object *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde00 {
struct Object_1413bde00
{
    bool BSScript_NativeFunction1_HasStub() const;

    uint8_t unk00[0x50];
    void*   unk50; // 0x50
};

// Whether the pointer at 0x50 is set.
bool Object_1413bde00::BSScript_NativeFunction1_HasStub() const
{
    return unk50 != NULL;
}
}   // namespace f4m_1413bde00

// @f4 0x1413bde00
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde10 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde10

// @f4 0x1413bde10
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESQuest *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde20 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde20

// @f4 0x1413bde20
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde30 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde30

// @f4 0x1413bde30
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde40 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_5(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde40

// @f4 0x1413bde40
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde50 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde50

// @f4 0x1413bde50
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BSScript::Object *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde60 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde60

// @f4 0x1413bde60
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,bool,BSFixedString const &,BSFixedString const &,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413bde70 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413bde70

// @f4 0x1413bde70
// BGSLocAlias::IsLocAlias   bgslocalias.h:61
namespace f4m_1413bde80 {
// Returns its argument when the object reached through the third virtual slot
// refers to the shared target, and null otherwise.
// src: no string or fourcc is loaded here and the pack gives no class/owner;
// the body only makes one vtable-slot call and compares one global, so the
// class name is unknown and the placeholder is kept.

struct Ref
{
    uint64_t field0;
};

extern uint64_t BGSLocAlias_Type;

struct Node
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual Ref* query();
};

Node* BGSLocAlias_IsLocAlias(Node* node)
{
    Node* result = 0;
    if (node != 0)
    {
        Ref* ref = node->query();
        if (ref->field0 == BGSLocAlias_Type)
            result = node;
    }
    return result;
}
}   // namespace f4m_1413bde80

// @f4 0x1413bdeb0
// GameVM::LogMessage   bgsgamevm.h:194
namespace f4m_1413bdec0 {
struct ErrorLogger
{
    const void* dispatch;
};
struct StringReference
{
    const void* entry;
};

struct CachedMessage
{
    const void* dispatch;
    const char* text;
    StringReference cachedText;
};

struct ScriptContext
{
    uint8_t executionState[0x130];
    ErrorLogger logger;
};

extern const void* DAT_142d8dce0[];

void BSScript_ICachedErrorMessage_ctor(CachedMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedMessage* message);
void BSFixedString_ctor_2(StringReference* string);
void BSFixedString_dtor(StringReference* string);
void BSScript_ErrorLogger_PostCachedError(ErrorLogger* logger, CachedMessage* message, uint32_t severity);

void GameVM_LogMessage(ScriptContext* context, const char* text, uint32_t severity)
{
    CachedMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = text;
    message.dispatch = DAT_142d8dce0;
    BSFixedString_ctor_2(&message.cachedText);
    BSScript_ErrorLogger_PostCachedError(&context->logger, &message, severity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413bdec0

// @f4 0x1413bdf30
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,BSFixedString>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413bdf40 {
class BSFixedString;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSFixedString>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413bdf40

// @f4 0x1413bdf90
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSScript::Object *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413bdfa0 {
namespace BSScript {

class Object;
struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    return NativeFunction1_StubHandler_CallStub(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413bdfa0

// @f4 0x1413be030
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be040 {
class TESObjectREFR;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_3(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_3(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413be040

// @f4 0x1413be0d0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,TESQuest *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be0e0 {
class TESQuest;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESQuest* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::Callback callback, TESQuest* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_3(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413be0e0

// @f4 0x1413be170
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be180 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool NativeFunction1_StubHandler_CallStub_4(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return NativeFunction1_StubHandler_CallStub_4(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413be180

// @f4 0x1413be220
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,bool,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be230 {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor(BSFixedString* name, const char* text);
void atexit_f(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t NativeFunction1_StubHandler_CallStub_5(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty_2);
        }
        name = &DAT_1458d4170;
    }
    return NativeFunction1_StubHandler_CallStub_5(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413be230

// @f4 0x1413be2f0
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be300 {
struct Record_1413be300 {
    void* manager;                 
    uint8_t unk08[0x30];           
    uint32_t count;                
};

struct Item_1413be300 {
    uint64_t unk00;                
    int32_t value;                 
};

struct Context_1413be300 {
    uint8_t unk00[0x50];           
    void* unk50;                   
};

struct Object_1413be300 {
    void* data;                    
};

extern "C" uint32_t DAT_1458d4178;
extern "C" Object_1413be300 DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" uint8_t QEmptyString_2_destroy_empty_2;

uint32_t BSScript_Stack_GetPageForFrame(void* manager, Record_1413be300* record);
void* BSScript_Stack_GetStackFrameVariable(void* manager, Record_1413be300* record, int kind, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
void atexit_f(uint8_t*);
int BSScript_TypeInfo_GetRawType(void*);
uint32_t NativeFunction2_StubHandler_CallStub_2(void* target, void* field, Object_1413be300* name, int32_t value, void* arg3, uint32_t arg4, void* arg5);
void BSFixedString_ctor(Object_1413be300* str, const char* text);

uint32_t BSScript_NativeFunction2_MarshallAndDispatch(Context_1413be300* context, void* target, void* arg3, uint32_t arg4, void* arg5, Record_1413be300* record)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(record->manager, record);

    Object_1413be300* name;
    if (record->count > 0) {
        void* item = BSScript_Stack_GetStackFrameVariable(record->manager, record, 0, index);
        name = (Object_1413be300*)BSScript_Variable_AsStringReference(item);
    } else {
        name = &DAT_1458d4170;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(name, DAT_142c4bb83);
            atexit_f((uint8_t*)&QEmptyString_2_destroy_empty_2);
        }
    }

    int32_t value;
    if (record->count > 1) {
        Item_1413be300* item = (Item_1413be300*)BSScript_Stack_GetStackFrameVariable(record->manager, record, 1, index);
        if (BSScript_TypeInfo_GetRawType((void*)item) == 3) {
            int32_t raw = item->value;
            value = raw < 0 ? 0 : raw;
        } else {
            value = 0;
        }
    } else {
        value = 0;
    }

    return NativeFunction2_StubHandler_CallStub_2(target, context->unk50, name, value, arg3, arg4, arg5);
}
}   // namespace f4m_1413be300

// @f4 0x1413be410
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,void,BSFixedString const &,BSScript::Object *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be420 {
extern unsigned int BSScript_Stack_GetPageForFrame(void* context, void* arguments);
extern void* BSScript_Stack_GetStackFrameVariable(void* context, void* arguments, unsigned int index, unsigned int type);
extern void* BSScript_Variable_AsStringReference(void* argument);
extern void** BSScript_Variable_AsObjectReference(void* argument);
extern unsigned int DAT_1458d4178;
extern void* DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void BSFixedString_ctor(void* string, const char* text);
extern void QEmptyString_2_destroy_empty();
extern int atexit_f(void (*callback)());
extern bool NativeFunction2_StubHandler_CallStub(void* target, void* owner, void* name, void* object, void* context, unsigned int flags, void* result);
// src: reasoned name; unwraps optional string and object arguments for a native call.
bool InvokeNativeWithOptionalNameAndObject(void* self, void* target, void* context,
    unsigned int flags, void* result, void* arguments)
{
    char* values = static_cast<char*>(arguments);
    unsigned int type = BSScript_Stack_GetPageForFrame(*static_cast<void**>(arguments), arguments);
    void* name;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 0) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arguments), arguments, 0, type);
        name = BSScript_Variable_AsStringReference(argument);
    } else {
        name = &DAT_1458d4170;
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
    }
    void* object;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 1) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arguments), arguments, 1, type);
        object = *BSScript_Variable_AsObjectReference(argument);
    } else {
        object = 0;
    }
    return NativeFunction2_StubHandler_CallStub(target, *reinterpret_cast<void**>(static_cast<char*>(self) + 0x50),
        name, object, context, flags, result);
}
}   // namespace f4m_1413be420

// @f4 0x1413be520
// BSScript::NativeFunction3<BSScript::StaticFunctionTag,bool,BSFixedString const &,BSFixedString const &,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413be530 {
struct BSFixedString_1413be530 { const char* data; };

struct Variable_1413be530 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413be530 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413be530 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413be530& self,
        void* vm,
        uint32_t stackId,
        Variable_1413be530& outResult,
        const StackFrame_1413be530& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame_1413be530* frame);
const Variable_1413be530* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame_1413be530* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413be530 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*QEmptyString_2_destroy_empty_2)();
const BSFixedString_1413be530* BSScript_Variable_AsStringReference(const Variable_1413be530* var);
void BSFixedString_ctor(BSFixedString_1413be530* dst, const char* src);
int atexit_f(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable_1413be530* var);
bool NativeFunction3_StubHandler_CallStub(Variable_1413be530* self, void* callback, const BSFixedString_1413be530* a0, const BSFixedString_1413be530* a1, uint32_t a2, void* vm, uint32_t stackId, Variable_1413be530* outResult);
}

static inline const BSFixedString_1413be530* UnpackString_1413be530(const StackFrame_1413be530& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(reinterpret_cast<void (*)()>(&QEmptyString_2_destroy_empty_2));
    }
    return &DAT_1458d4170;
}

static inline uint32_t UnpackUInt_1413be530(const StackFrame_1413be530& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable_1413be530* v = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413be530
bool NativeFunction_1413be530::MarshallAndDispatch(
    Variable_1413be530& self,
    void* vm,
    uint32_t stackId,
    Variable_1413be530& outResult,
    const StackFrame_1413be530& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    const BSFixedString_1413be530* a0 = UnpackString_1413be530(frame, 0, baseIdx);
    const BSFixedString_1413be530* a1 = UnpackString_1413be530(frame, 1, baseIdx);
    uint32_t a2 = UnpackUInt_1413be530(frame, 2, baseIdx);
    return NativeFunction3_StubHandler_CallStub(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace f4m_1413be530

// @f4 0x1413bea00
// BSTSingletonImplicit<GameScript::`anonymous namespace'::LatentPlayerMover>::QInstance   bstsingleton.h:412
namespace f4m_1413bea10 {
extern long DAT_145ade540;
extern unsigned int DAT_145ade570;
extern const void* DAT_142d9be88;
void QInstance_10_destroy_instance();

class BSPrecisionTimer
{
public:
    static void Initialize() throw();
};

namespace GameScript
{
namespace
{
    class LatentPlayerMover : public BSPrecisionTimer
    {
    public:
        LatentPlayerMover()
            : m_vftable(&DAT_142d9be88)
            , m_pUnk08(0)
            , m_pUnk10(0)
            , m_pUnk18(0)
            , m_iUnk20(0)
            , m_bUnk24(false)
        {
            Initialize();
        }

    private:
        const void* m_vftable;  // 0x00
        void* m_pUnk08;         // 0x08
        void* m_pUnk10;         // 0x10
        void* m_pUnk18;         // 0x18
        int m_iUnk20;           // 0x20
        bool m_bUnk24;          // 0x24
    };
}
}

extern GameScript::LatentPlayerMover DAT_145ade548;

// src: PC_PDB_2019 0x1413bea10
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = DAT_145ade540;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((DAT_145ade570 & 1) == 0)
        {
            DAT_145ade570 |= 1;
            new (&DAT_145ade548) T();
            atexit(QInstance_10_destroy_instance);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return DAT_145ade548;
    }
};

template class BSTSingletonImplicit<GameScript::LatentPlayerMover>;
}   // namespace f4m_1413bea10

// @f4 0x1413beaf0
// BSScript::TypeTraits<BSScript::Object *>::QTypeInfo   bsscripttypetraitsobject.inl:80
namespace f4m_1413beb00 {
struct RefCountedEntry_1413beb00
{
	void** vtable;
	long refCount;
};

struct ObjectTypeInfo_1413beb00;

struct SmartPointer_1413beb00
{
	RefCountedEntry_1413beb00* ptr;
};

struct TypeInfo_1413beb00
{
	uint64_t data;
};

struct VirtualMachineVTable_1413beb00
{
	void (*pad00[8])();
	bool (*GetObjectTypeInfo)(void* vm, void* type, SmartPointer_1413beb00* out);
};

struct VirtualMachine_1413beb00
{
	VirtualMachineVTable_1413beb00* vtable;
};

extern uint8_t sBaseObjectNameC_f;

extern "C" TypeInfo_1413beb00* BSScript_TypeInfo_ctor(TypeInfo_1413beb00* out, SmartPointer_1413beb00* ptr, bool flag);

TypeInfo_1413beb00* BSScript_TypeTraits_QTypeInfo(TypeInfo_1413beb00* out, VirtualMachine_1413beb00* vm)
{
	SmartPointer_1413beb00 pobjType;
	pobjType.ptr = nullptr;
	TypeInfo_1413beb00 converted;
	TypeInfo_1413beb00 constant;
	TypeInfo_1413beb00* value;

	if (vm->vtable->GetObjectTypeInfo(vm, &sBaseObjectNameC_f, &pobjType))
		value = BSScript_TypeInfo_ctor(&converted, &pobjType, false);
	else
	{
		constant.data = 0;
		*reinterpret_cast<uint32_t*>(&constant) = 1;
		value = &constant;
	}

	*reinterpret_cast<uint64_t*>(out) = *reinterpret_cast<uint64_t*>(value);

	RefCountedEntry_1413beb00* held = pobjType.ptr;
	if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
		reinterpret_cast<void (*)(RefCountedEntry_1413beb00*, int)>(held->vtable[0])(held, 1);

	return out;
}
}   // namespace f4m_1413beb00

// @f4 0x1413bec70
// BSScript::TypeTraits<TESQuest *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413bec80 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413bec80_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413bec80_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413bec80(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x50, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413bec80

// @f4 0x142ad87f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad8800 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad8800

// @f4 0x142ad8810
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad8820 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad8820

// @f4 0x142ad8830
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad8840 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad8840

// @f4 0x142ad88a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad88b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad88b0

// @f4 0x142ad88c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad88d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad88d0

// @f4 0x142ad88e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ad88f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ad88f0

// @f4 0x142ad8900
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad8910 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad8910

// @f4 0x142ad8920
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad8930 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad8930

// @f4 0x142ad8940
// GameScript::`anonymous namespace'::`dynamic initializer for 'kAliasDumpLogLock''   bgsdebugbindings.cpp:225
namespace f4m_142ad8950 {
extern uint32_t DAT_145ade51c;

void GameScript_init_kAliasDumpLogLock()
{
    DAT_145ade51c = 0;
}
}   // namespace f4m_142ad8950

// @f4 0x142ad8950
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad8960 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad8960

// @f4 0x142ad8980
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad8990 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad8990

// @f4 0x142ad89b0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad89c0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad89c0

// @f4 0x142ad89e0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad89f0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad89f0

// @f4 0x142ad8a10
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad8a20 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad8a20

// @f4 0x142ad8a40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad8a50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade534;
extern float DAT_145ade538;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade534 = fBS2HkScaleSC_f;
	DAT_145ade538 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad8a50

// @f4 0x142ad8a70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad8a80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade524;
extern float DAT_145ade528;

void bhkConvert_init_vHk2BSScaleSC() {
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_145ade524 = v;
    DAT_145ade528 = v;
}
}   // namespace f4m_142ad8a80

// @f4 0x142bf9370
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9380 {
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
void DestroyNiPtrArray_142bf9380() {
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
}   // namespace f4m_142bf9380

// @f4 0x142bf9470
// `BSTSingletonImplicit<GameScript::`anonymous namespace'::LatentPlayerMover>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bf9480 {
extern "C" void* DAT_145ade560;
extern "C" void* DAT_145ade548;
extern "C" void* DAT_142d9be88;
extern "C" void* DAT_142d2a2a8;

struct RefCounted_142bf9480 {
    virtual void Destroy(int flag);
    volatile long refCount;
};

extern "C" void QInstance_10_destroy_instance()
{
    RefCounted_142bf9480* obj = static_cast<RefCounted_142bf9480*>(DAT_145ade560);
    DAT_145ade548 = &DAT_142d9be88;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            obj->Destroy(1);
        }
    }
    DAT_145ade548 = &DAT_142d2a2a8;
}
}   // namespace f4m_142bf9480

// @f4 0x142bf94c0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf94d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf94d0

// @f4 0x142bf94d0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf94e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf94e0

// @f4 0x142bf94e0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf94f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf94f0

// @f4 0x142bf94f0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9500

// @f4 0x142bf9500
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9510
