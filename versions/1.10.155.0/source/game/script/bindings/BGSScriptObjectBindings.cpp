#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <stdint.h>
#include <functional>
#include <cstdlib>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413d65f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413d6600 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413d6600

// @f4 0x1413d6640
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413d6650 {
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
}   // namespace f4m_1413d6650

// @f4 0x1413d6820
// GameScript::`anonymous namespace'::latentMem_ScriptObject_CallFunction   bgsscriptobjectbindings.cpp:80
namespace f4m_1413d6830 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(unsigned char);
};

extern unsigned char DAT_142da2f68[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458d3308[];
extern "C" void GameVM_CallMemberFunctionLatent(__int64, __int64, __int64, __int64, int);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 ScrapHeap_Allocate(__int64, int, int);
void BSFixedString_ctor(__int64, __int64);
void BSFixedString_dtor(__int64);
void BSScript_Object_dtor(__int64);
void BSScript_Object_IncRef(__int64);
int BSScript_Object_DecRef(__int64);
unsigned char BSScript_Variable_Cleanup(__int64);

static inline void Help_1(__int64& v1069, __int64& v1060, __int64& v1023, __int64& v1005)
{
    v1069 = (__int64)((__int64)DAT_142da2f68);
    *(__int64*)((char*)(v1060)) = (__int64)(v1069);
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1023);
    *(__int64*)((char*)(v1060) + 16) = (__int64)(v1005);
}

unsigned char GameScript_latentMem_ScriptObject_CallFunction(__int64 a0, int a1, __int64 a2, __int64 a3, __int64 a4)
{
    __int64 v1009;
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    
    __declspec(align(16)) int v_lh0;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1039;
    __int64 v1044;
    unsigned int v1053;
    unsigned int v1054;
    __int64 v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    __int64 v1101;
    __int64 v1102;
    unsigned int v1107;
    __int64 v1116;
    __int64 v1130;
    __int64 v1131;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1147;
    __int64 v1161;
    __int64 v1162;
    __int64 v1163;
    unsigned char v1164;
    __int64 v1178;
    __int64 v1192;
    unsigned char v1197;
    unsigned char v1209;
    v1005 = (__int64)((__int64)(a0));
    v1006 = (unsigned int)((unsigned int)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(a3));
    v1009 = (__int64)((__int64)(a2));
    v_lh0 = (int)((int)0);
    BSFixedString_ctor((__int64)(v1007), (__int64)(v1008));
    v1023 = (__int64)((__int64)(a4));
    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
        v1024 = (__int64)((__int64)DAT_1438cce00);
        v1025 = (__int64)((__int64)DAT_1438cc980);
        MemoryManager_UpdateInitState((__int64)(v1025), (__int64)(v1024));
    }
    v1039 = (__int64)((__int64)DAT_1438cc980);
    v1044 = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1039));
    v1053 = (unsigned int)((int)32);
    v1054 = (unsigned int)(v1053 + (unsigned int)(-24));
    v1055 = (__int64)(v1044);
    v1060 = (__int64)ScrapHeap_Allocate((__int64)(v1055), (int)((int)(v1053)), (int)((int)(v1054)));
    if (v1060 != (__int64)0) {
        Help_1(v1069, v1060, v1023, v1005);
    }
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1060);
    a4 = (__int64)(v1009);
    if (v1009 != (__int64)0) {
        v1070 = (__int64)(v1009);
        BSScript_Object_IncRef((__int64)(v1070));
    }
    v1084 = (__int64)((__int64)(*(__int64*)DAT_1458d3308));
    v1085 = (__int64)((__int64)&lframe);
    v1086 = (__int64)((__int64)&v_lh0);
    v1087 = (__int64)((__int64)&a4);
    GameVM_CallMemberFunctionLatent((__int64)(v1084), (__int64)(v1087), (__int64)(v1086), (__int64)(v1085), (int)((int)(v1006)));
    v1101 = (__int64)((__int64)(a4));
    if (v1101 != (__int64)0) {
        v1102 = (__int64)(v1101);
        v1107 = (int)BSScript_Object_DecRef((__int64)(v1102));
        if (v1107 == (unsigned int)0) {
            v1116 = (__int64)(v1101);
            BSScript_Object_dtor((__int64)(v1116));
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1130 = (__int64)((__int64)DAT_1438cce00);
                v1131 = (__int64)((__int64)DAT_1438cc980);
                MemoryManager_UpdateInitState((__int64)(v1131), (__int64)(v1130));
            }
            v1145 = (__int64)((__int64)DAT_1438cc980);
            v1146 = (unsigned int)((unsigned int)0);
            v1147 = (__int64)(v1101);
            MemoryManager_Deallocate((__int64)(v1145), (__int64)(v1147), (int)((int)(v1146)));
        }
    }
    v1161 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1161 != (__int64)0) {
        v1162 = (__int64)(*(__int64*)((char*)(v1161)));
        v1163 = (__int64)((__int64)&lframe);
        v1164 = (unsigned char)(v1161 != v1163);
        ((vc0*)(v1161))->s4((unsigned char)(v1164));
    }
    v1178 = (__int64)((__int64)&v_lh0);
    BSFixedString_dtor((__int64)(v1178));
    v1192 = (__int64)(v1023);
    v1197 = (unsigned char)BSScript_Variable_Cleanup((__int64)(v1192));
    v1209 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1209);
}
}   // namespace f4m_1413d6830

// @f4 0x1413d69a0
// <lambda_2e181db9a4c022a1b83804463601a25a>::operator()   bgsscriptobjectbindings.cpp:89
namespace f4m_1413d69b0 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool lambda_2e181db9_op_call(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413d69b0

// @f4 0x1413d6be0
// <lambda_d1a86c75517553f2618b0478f415587b>::operator()   bgsscriptobjectbindings.cpp:105
namespace f4m_1413d6bf0 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool lambda_d1a86c75_op_call(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413d6bf0

// @f4 0x1413d6c20
// <lambda_47e702b0c5ebec40c409f83a239e76ea>::operator()   bgsscriptobjectbindings.cpp:113
namespace f4m_1413d6c30 {
struct BSFixedString {
    const char* data;
};

struct Object {
    void* first;
    void* second;
};

struct Frame {
    char message[0x400];
    const char* volatile data;
    volatile uint32_t len;
    uint32_t reserved;
    char name[0x400];
};

void BSScript_Object_CastToString(void* a, void* buf, int size, int flag);
const char* BSFixedString_QString(void* a);
void BSStringT_SPrintF(void* out, const char* fmt, const char* name, void* extra);
BSFixedString* BSFixedString_op_shift_left(BSFixedString* self, const char* str);

extern const char DAT_142d93050[];
extern const char DAT_142c4bb83[];

void lambda_47e702b0_op_call(Object* obj, BSFixedString* out)
{
    Frame f;
    BSScript_Object_CastToString(obj->first, f.name, 0x400, 0);
    f.data = 0;
    f.len = 0;
    const char* fn = BSFixedString_QString(obj->second);
    BSStringT_SPrintF(f.message, DAT_142d93050, fn, f.name);
    const char* value = f.data;
    BSFixedString_op_shift_left(out, value ? value : DAT_142c4bb83);
}
}   // namespace f4m_1413d6c30

// @f4 0x1413d6cc0
// GameScript::`anonymous namespace'::mem_ScriptObject_CancelTimer   bgsscriptobjectbindings.cpp:130
namespace f4m_1413d6cd0 {
extern void* DAT_1459da230;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSScript_Object_IncRef(void* object);
int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);
void GameScript_TimerEventHandler_CancelTimer(void* handler, unsigned int timerID, void** object);
void MemoryManager_UpdateInitState(char* manager, int* state);
void MemoryManager_Deallocate(char* manager, void* memory, bool release);

// Papyrus native body: cancels a timer through the timer handler and drops the object references it took.
void GameScript_mem_ScriptObject_CancelTimer(void* virtualMachine, unsigned int stackId, void* self, int timerID)
{
    void* object = self;
    if (object != nullptr) {
        BSScript_Object_IncRef(object);
    }
    GameScript_TimerEventHandler_CancelTimer(DAT_1459da230, timerID, &object);
    void* heldObject = object;
    if (heldObject != nullptr) {
        if (BSScript_Object_DecRef(heldObject) == 0) {
            BSScript_Object_dtor(heldObject);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, heldObject, false);
        }
    }
}
}   // namespace f4m_1413d6cd0

// @f4 0x1413d6d50
// GameScript::`anonymous namespace'::mem_ScriptObject_CancelTimerGameTime   bgsscriptobjectbindings.cpp:142
namespace f4m_1413d6d60 {
extern void* DAT_1459da230;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSScript_Object_IncRef(void* object);
int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);
void GameScript_TimerEventHandler_CancelGameTimeTimer(void* handler, unsigned int timerID, void** object);
void MemoryManager_UpdateInitState(char* manager, int* state);
void MemoryManager_Deallocate(char* manager, void* memory, bool release);

// Papyrus native body: cancels a timer through the timer handler and drops the object references it took.
void GameScript_mem_ScriptObject_CancelTimerGameTime(void* virtualMachine, unsigned int stackId, void* self, int timerID)
{
    void* object = self;
    if (object != nullptr) {
        BSScript_Object_IncRef(object);
    }
    GameScript_TimerEventHandler_CancelGameTimeTimer(DAT_1459da230, timerID, &object);
    void* heldObject = object;
    if (heldObject != nullptr) {
        if (BSScript_Object_DecRef(heldObject) == 0) {
            BSScript_Object_dtor(heldObject);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, heldObject, false);
        }
    }
}
}   // namespace f4m_1413d6d60

// @f4 0x1413d6f70
// GameScript::`anonymous namespace'::latentMem_ScriptObject_GetPropertyValue   bgsscriptobjectbindings.cpp:181
namespace f4m_1413d6f80 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* data;
};

class ScriptObject;
void BSScript_Object_IncRef(ScriptObject* object) throw();
uint32_t BSScript_Object_DecRef(ScriptObject* object) throw();
void BSScript_Object_dtor(ScriptObject* object) throw();

// A script object that is counted and freed through the engine's heap.
class ScriptObject {
public:
    ~ScriptObject() throw() { BSScript_Object_dtor(this); }

    void IncRef() throw() { BSScript_Object_IncRef(this); }
    uint32_t DecRef() throw() { return BSScript_Object_DecRef(this); }

    void operator delete(void* memory) throw() { GetMemoryManager()->Deallocate(memory, false); }
};

// Holds one reference to a script object.
struct ScriptObjectPointer {
    ScriptObjectPointer(ScriptObject* object) throw() : object(object)
    {
        if (this->object) {
            this->object->IncRef();
        }
    }
    ~ScriptObjectPointer() throw()
    {
        ScriptObject* current = object;
        if (current && current->DecRef() == 0) {
            delete current;
        }
    }

    ScriptObject* object;
};

struct ScriptHandler;
struct VirtualMachine;
void GameVM_GetPropertyValueLatent(ScriptHandler* handler, ScriptObjectPointer* object, const BSFixedString* name, uint32_t stackId) throw();

extern ScriptHandler* DAT_1458d3308;

// Hands the object and the name to the script handler for the given stack; always succeeds.
bool GameScript_latentMem_ScriptObject_GetPropertyValue(VirtualMachine* machine, uint32_t stackId, ScriptObject* object, const BSFixedString& name)
{
    BSFixedString nameCopy(name);
    ScriptObjectPointer pointer(object);
    GameVM_GetPropertyValueLatent(DAT_1458d3308, &pointer, &nameCopy, stackId);
    return true;
}
}   // namespace f4m_1413d6f80

// @f4 0x1413d7020
// GameScript::`anonymous namespace'::mem_ScriptObject_IsBoundGameObjectAvailable   bgsscriptobjectbindings.cpp:201
namespace f4m_1413d7030 {
struct Sink {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void* Accept(void* value);
};

struct Provider {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Vfunc12();
    virtual void Vfunc13();
    virtual void Vfunc14();
    virtual void Vfunc15();
    virtual void Vfunc16();
    virtual void Vfunc17();
    virtual void Vfunc18();
    virtual void Vfunc19();
    virtual void Vfunc20();
    virtual void Vfunc21();
    virtual void Vfunc22();
    virtual void Vfunc23();
    virtual void Vfunc24();
    virtual void Vfunc25();
    virtual void Vfunc26();
    virtual void Vfunc27();
    virtual void Vfunc28();
    virtual void Vfunc29();
    virtual void Vfunc30();
    virtual void Vfunc31();
    virtual void Vfunc32();
    virtual void Vfunc33();
    virtual void Vfunc34();
    virtual void Vfunc35();
    virtual void Vfunc36();
    virtual void Vfunc37();
    virtual void Vfunc38();
    virtual void Vfunc39();
    virtual void Vfunc40();
    virtual void Vfunc41();
    virtual void Vfunc42();
    virtual void Vfunc43();
    virtual void Vfunc44();
    virtual void Vfunc45();
    virtual void Vfunc46();
    virtual void Vfunc47();
    virtual void Vfunc48();
    virtual void Vfunc49();
    virtual void Vfunc50();
    virtual Sink* GetSink();
};

void* BSScript_Object_GetHandle(void* key);

void* GameScript_mem_ScriptObject_IsBoundGameObjectAvailable(Provider* self, void* unused, void* key)
{
    Sink* sink = self->GetSink();
    return sink->Accept(BSScript_Object_GetHandle(key));
}
}   // namespace f4m_1413d7030

// @f4 0x1413d8430
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForMagicEffectApplyEvent   bgsscriptobjectbindings.cpp:566
namespace f4m_1413d8440 {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da0cc8[];
extern const char DAT_142da0cf8[];
extern const char DAT_142da0d28[];
extern const char DAT_142da0d60[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_145adcbb0;
extern unsigned __int64 BSScript_Object_pHandlePolicy;

// Vtable layout of the script object handle policy: EmptyHandle is slot 6.
struct IObjectHandlePolicy
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual unsigned __int64 EmptyHandle() = 0;
};

struct CachedErrorMessage
{
    void *vftable;
    const char *text;
};

struct ErrorLocals
{
    CachedErrorMessage msg;
    __int64 fixedString;
};

struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

struct SmartObjectPtr
{
    void *pPtr;
};

struct BSScriptObject;
struct TESForm;
struct CombatEventHandler;

unsigned __int64 BSScript_Object_GetHandle(BSScriptObject *);
void BSScript_Object_IncRef(BSScriptObject *);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void GameScript_CombatEventHandler_RegisterForMagicEffectApplyEvent(CombatEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64, TESForm *, bool);
bool GameScript_CombatEventHandler_ValidMagicEffectApplyTarget(CombatEventHandler *, unsigned __int64);
bool GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(CombatEventHandler *, unsigned __int64);
bool GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(CombatEventHandler *, TESForm *);
void GameScript_LogFormError(TESForm *, const char *, IVirtualMachine *, unsigned int, int);
void GameScript_LogHandleError(unsigned __int64, const char *, IVirtualMachine *, unsigned int, int);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);
void MemoryManager_UpdateInitState(void *, void *);
void BSFixedString_ctor_2(void *);
void BSFixedString_dtor(void *);
void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);

// GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent  // src: PDB 1.10.155 GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForMagicEffectApplyEvent
void GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent(IVirtualMachine *apVM, unsigned int auiStackID, BSScriptObject *apSelf,
                   BSScriptObject *arg1, BSScriptObject *arg2, TESForm *arg3, bool arg4)
{
    BSScriptObject *pPtr;
    unsigned __int64 casterHandle;
    IObjectHandlePolicy *vmPolicy;
    ErrorLocals errorLocals;
    unsigned __int64 emptyHandle;
    SmartObjectPtr apObject;
    int stackID = auiStackID;
    CombatEventHandler *instance;
    unsigned __int64 targetHandle;

    emptyHandle = ((IObjectHandlePolicy *)BSScript_Object_pHandlePolicy)->EmptyHandle();
    if (BSScript_Object_GetHandle(apSelf) != emptyHandle)
    {
        vmPolicy = apVM->GetObjectHandlePolicy();
        unsigned __int64 baseHandle = vmPolicy->EmptyHandle();
        targetHandle = arg1 ? BSScript_Object_GetHandle(arg1) : baseHandle;
        casterHandle = baseHandle;
        if (arg2)
            casterHandle = BSScript_Object_GetHandle(arg2);

        instance = (CombatEventHandler *)DAT_145adcbb0;
        if (GameScript_CombatEventHandler_ValidMagicEffectApplyTarget(instance, targetHandle))
        {
            if (GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(instance, casterHandle))
            {
                if (GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(instance, arg3))
                {
                    apObject.pPtr = apSelf;
                    if (apSelf)
                        BSScript_Object_IncRef(apSelf);
                    GameScript_CombatEventHandler_RegisterForMagicEffectApplyEvent(instance, &apObject, targetHandle, casterHandle, arg3, arg4);
                    pPtr = (BSScriptObject *)apObject.pPtr;
                    if (pPtr && BSScript_Object_DecRef(pPtr) == 0)
                    {
                        BSScript_Object_dtor(pPtr);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, pPtr, 0);
                    }
                }
                else
                {
                    GameScript_LogFormError(arg3, DAT_142da0cc8, apVM, stackID, 2);
                }
            }
            else
            {
                GameScript_LogHandleError(casterHandle, DAT_142da0cf8, apVM, stackID, 2);
            }
        }
        else
        {
            GameScript_LogHandleError(targetHandle, DAT_142da0d28, apVM, stackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorLocals.msg);
        errorLocals.msg.vftable = (void *)&DAT_142d8dce0;
        errorLocals.msg.text = DAT_142da0d60;
        BSFixedString_ctor_2(&errorLocals.fixedString);
        apVM->PostCachedErrorToLogger(&errorLocals.msg, stackID, 2);
        BSFixedString_dtor(&errorLocals.fixedString);
        BSScript_ICachedErrorMessage_dtor(&errorLocals.msg);
    }
}
}   // namespace f4m_1413d8440

// @f4 0x1413d8ba0
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForRadiationDamageEvent   bgsscriptobjectbindings.cpp:683
namespace f4m_1413d8bb0 {
struct Object
{
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
    virtual void* vf8();
    virtual void* vf9();
    virtual void* vf10();
    virtual void* vf11();
    virtual void* vf12();
    virtual void* vf13();
    virtual void* vf14();
    virtual void* vf15();
    virtual void* vf16();
    virtual void* vf17();
    virtual void* vf18();
    virtual void* vf19();
    virtual void* vf20();
    virtual void* vf21();
    virtual void* vf22();
    virtual void* vf23();
    virtual void* vf24();
    virtual void* vf25();
    virtual void* vf26();
    virtual void* vf27();
    virtual void* vf28();
    virtual void* vf29();
    virtual void* vf30();
    virtual void* vf31();
    virtual void* vf32();
    virtual void* vf33();
    virtual void* vf34();
    virtual void* vf35();
    virtual void* vf36();
    virtual void* vf37();
    virtual void* vf38();
    virtual void* vf39();
    virtual void* vf40();
    virtual void* vf41();
    virtual void* vf42();
    virtual void* vf43();
    virtual void* vf44();
    virtual void* vf45();
    virtual void* vf46();
    virtual void* vf47();
    virtual void* vf48();
    virtual void* vf49();
    virtual void* vf50();
    virtual void* vf51();
    virtual void* vf52();
    virtual void* vf53();
    virtual void* vf54();
    virtual void* vf55();
    virtual void* vf56();
    virtual void* vf57();
    virtual void* vf58();
    virtual void* vf59();
    virtual void* vf60(void*, uint32_t, uint32_t);
    virtual void* vf61();
    virtual void* vf62();
    virtual void* vf63();
    virtual void* vf64();
    virtual void* vf65();
    virtual void* vf66();
    virtual void* vf67();
    virtual void* vf68();
    virtual void* vf69();
    virtual void* vf70();
    virtual void* vf71();
    virtual void* vf72();
    virtual void* vf73();
    virtual void* vf74();
    virtual void* vf75();
    virtual void* vf76();
    virtual void* vf77();
    virtual void* vf78();
    virtual void* vf79();
    virtual void* vf80();
    virtual void* vf81();
    virtual void* vf82();
    virtual void* vf83();
    virtual void* vf84();
    virtual void* vf85();
    virtual void* vf86();
    virtual void* vf87();
    virtual void* vf88();
    virtual void* vf89();
    virtual void* vf90();
    virtual void* vf91();
    virtual void* vf92();
    virtual void* vf93();
    virtual void* vf94();
    virtual void* vf95();
    virtual void* vf96();
    virtual void* vf97();
    virtual void* vf98();
    virtual void* vf99();
    virtual void* vf100();
    virtual void* vf101();
    virtual void* vf102();
    virtual void* vf103();
    virtual void* vf104();
    virtual void* vf105();
    virtual void* vf106();
    virtual void* vf107();
    virtual void* vf108();
    virtual void* vf109();
    virtual void* vf110();
    virtual void* vf111();
    virtual void* vf112();
    virtual void* vf113();
    virtual void* vf114();
    virtual void* vf115();
    virtual void* vf116();
    virtual void* vf117();
    virtual void* vf118();
    virtual void* vf119();
    virtual void* vf120();
};

struct CachedErrorMessage
{
    void* vtable;
    const char* message;
    void* fixedString;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_142d8dce0[];
extern void* DAT_145adcbb0;
extern void* BSScript_Object_pHandlePolicy;
void GameScript_CombatEventHandler_RegisterForRadiationDamageEvent(void*, void**, void*);
bool GameScript_CombatEventHandler_ValidRadiationDamageTarget(void*, uint64_t);
void GameScript_LogHandleError(uint64_t, const char*, Object*, uint32_t, uint32_t);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_ctor_2(void*);
void BSFixedString_dtor(void*);
void BSScript_Object_dtor(void*);
uint64_t BSScript_Object_GetHandle(Object*);
void BSScript_Object_IncRef(Object*);
uint32_t BSScript_Object_DecRef(Object*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*);

static inline void FreeObject(Object* object)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, object, 0);
}

void GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent(Object* apVM, uint32_t auiStackID, Object* apSelf, Object* arg1)
{
    Object* vm = (Object*)BSScript_Object_pHandlePolicy;
    uint64_t handle = (uint64_t)vm->vf6();
    uint64_t selfHandle = BSScript_Object_GetHandle(apSelf);
    if (selfHandle != handle)
    {
        Object* target = (Object*)apVM->vf51();
        handle = (uint64_t)target->vf6();
        if (arg1 != 0)
        {
            handle = BSScript_Object_GetHandle(arg1);
        }
        void* logger = DAT_145adcbb0;
        if (GameScript_CombatEventHandler_ValidRadiationDamageTarget(logger, handle) != false)
        {
            Object* updateTarget = apSelf;
            if (apSelf != 0)
            {
                BSScript_Object_IncRef(apSelf);
            }
            GameScript_CombatEventHandler_RegisterForRadiationDamageEvent(logger, (void**)&updateTarget, (void*)handle);
            Object* old = updateTarget;
            if (old != 0)
            {
                if (BSScript_Object_DecRef(old) == 0)
                {
                    BSScript_Object_dtor(old);
                    FreeObject(old);
                }
            }
        }
        else
        {
            GameScript_LogHandleError(handle, "is not a valid radiation damage target", apVM, auiStackID, 2);
        }
    }
    else
    {
        CachedErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = DAT_142d8dce0;
        message.message = "Cannot register unbound script to receive radiation damage events";
        BSFixedString_ctor_2(&message.fixedString);
        apVM->vf60(&message, auiStackID, 2);
        BSFixedString_dtor(&message.fixedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413d8bb0

// @f4 0x1413d9130
// <lambda_5e22222e88f89aa437ed888b8d110152>::operator()   bgsscriptobjectbindings.cpp:757
namespace f4m_1413d9140 {
// Returns the printable name of the object.  src: reasoned name
extern "C" const char* BSFixedString_QString(void* object);
// printf-style formatter for the stack string type.  src: reasoned name
extern "C" int BSStringT_SPrintF(void* string, const char* format, ...);

// Empty string used when the formatted value has no buffer.  src: reasoned name
extern "C" const char DAT_142c4bb83[];

// Fixed-capacity string with a 0x400-byte inline buffer.  src: reasoned name
struct FixedString {
    char data[0x400];       // +0
    const char* ptr;        // +0x400
    uint16_t len;           // +0x408
    uint16_t capacity;      // +0x40a
};

// Engine fixed string.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
};

// Logs an invalid stat registration and forwards the message.  src: reasoned name
BSFixedString& lambda_5e22222e_op_call(void** arg1, BSFixedString* out)
{
    void* object = *arg1;

    FixedString text;
    text.ptr = 0;
    text.len = 0;
    text.capacity = 0;

    const char* name = BSFixedString_QString(object);
    BSStringT_SPrintF(&text, "\"%s\" is not a valid stat, registration ignored", name);

    const char* message = text.ptr ? text.ptr : DAT_142c4bb83;
    return *out = message;
}
}   // namespace f4m_1413d9140

// @f4 0x1413d91a0
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForTutorialEvent   bgsscriptobjectbindings.cpp:776
namespace f4m_1413d91b0 {
// src: PC_PDB_2019 0x1413d91b0

struct Unknown_1413d91b0;
struct Manager_1413d91b0;
struct Name_1413d91b0;
struct ScriptObject_1413d91b0;
struct ResultHolder_1413d91b0;

extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);
extern "C" void BSFixedString_ctor_2(void* name);
extern "C" void BSFixedString_dtor(void* name);
extern "C" void BSFixedString_ctor_3(void* name, const char* text);
extern "C" void atexit_f(void* registry);
extern "C" void MemoryManager_UpdateInitState(void* heap, int* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* object, int mode);
extern "C" void* BSScript_Object_GetHandle(Unknown_1413d91b0* source);
extern "C" void BSScript_Object_IncRef(Unknown_1413d91b0* source);
extern "C" int BSScript_Object_DecRef(Unknown_1413d91b0* object);
extern "C" void BSScript_Object_dtor(Unknown_1413d91b0* object);
extern "C" void GameScript_MenuEventHandler_RegisterForTutorialEvent(void* manager, ResultHolder_1413d91b0* result, Name_1413d91b0* name);
extern "C" void BSScript_IVirtualMachine_PostErrorToLogger(ScriptObject_1413d91b0* object, const char* text, int index, int mode);

struct Manager_1413d91b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;
};

struct Name_1413d91b0 {
    const char* text;                
};

struct ScriptObject_1413d91b0 {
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
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0(void* message, int index, int mode) = 0;
};

struct ErrorPath_1413d91b0 {
    void* vtable;            
    const char* text;        
    const char* labelText;   
};
struct ErrorMessage_1413d91b0 {
    void* vtable;                    
    const char* text;                

    ErrorMessage_1413d91b0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~ErrorMessage_1413d91b0() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct LocalName_1413d91b0 {
    const char* text;                

    LocalName_1413d91b0() { BSFixedString_ctor_2(this); }
    ~LocalName_1413d91b0() { BSFixedString_dtor(this); }
};

struct ResultHolder_1413d91b0 {
    Unknown_1413d91b0* object;       

    ResultHolder_1413d91b0(Unknown_1413d91b0* value) : object(value) {}
};

extern Manager_1413d91b0* BSScript_Object_pHandlePolicy;
extern Name_1413d91b0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142da1020;
extern char DAT_142da1060;
extern uint8_t QEmptyString_2_destroy_empty;
extern void* DAT_145adcf00;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_142d8dce0[];

void GameScript_mem_ScriptObject_RegisterForTutorialEvent(ScriptObject_1413d91b0* object, int index, Unknown_1413d91b0* source, Name_1413d91b0* name)
{
    void* expected = BSScript_Object_pHandlePolicy->unk30();
    void* actual = BSScript_Object_GetHandle(source);

    if (actual == expected)
    {
        ErrorPath_1413d91b0 path;
        BSScript_ICachedErrorMessage_ctor(&path);
        path.vtable = DAT_142d8dce0;
        path.text = &DAT_142da1020;
        BSFixedString_ctor_2(&path.labelText);

        object->unk1e0(&path, index, 2);
        BSFixedString_dtor(&path.labelText);
        BSScript_ICachedErrorMessage_dtor(&path);
        return;
    }

    uint32_t flags = DAT_1458d4178;
    if (!(flags & 1))
    {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }

    if (name->text == DAT_1458d4170.text)
    {
        BSScript_IVirtualMachine_PostErrorToLogger(object, &DAT_142da1060, index, 2);
        return;
    }

    ResultHolder_1413d91b0 result(source);
    if (source)
        BSScript_Object_IncRef(source);

    GameScript_MenuEventHandler_RegisterForTutorialEvent(DAT_145adcf00, &result, name);

    Unknown_1413d91b0* created = result.object;
    if (created && !BSScript_Object_DecRef(created))
    {
        BSScript_Object_dtor(created);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, created, 0);
    }
}
}   // namespace f4m_1413d91b0

// @f4 0x1413d93c0
// GameScript::`anonymous namespace'::mem_ScriptObject_RemoveInventoryEventFilter   bgsscriptobjectbindings.cpp:808
namespace f4m_1413d93d0 {
// Global lookup table and diagnostic-report state.
extern void* DAT_145adcde0;
extern int   DAT_1438cce00;
extern char  DAT_1438cc980;

// Object lifetime helpers, table lookup, and diagnostic reporting.
void BSScript_Object_IncRef(void* object);
int  BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);
void GameScript_InventoryEventHandler_RemoveInventoryEventFilter(void* table, void** out, void* arg);
void MemoryManager_UpdateInitState(void* report, void* state);
void MemoryManager_Deallocate(void* report, void* object, int flags);

// Resolve an object through the global table; release it and report a
// diagnostic when the resolved object is no longer valid.
void GameScript_mem_ScriptObject_RemoveInventoryEventFilter(void* arg1, void* arg2, void* object, void* arg4)
{
    void* found = object;
    void** slot = &found;
    if (found) BSScript_Object_IncRef(found);
    GameScript_InventoryEventHandler_RemoveInventoryEventFilter(DAT_145adcde0, slot, arg4);
    void* result = *slot;
    if (result) {
        if (!BSScript_Object_DecRef(result)) {
            BSScript_Object_dtor(result);
            if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, result, 0);
        }
    }
}
}   // namespace f4m_1413d93d0

// @f4 0x1413d9580
// GameScript::`anonymous namespace'::latentMem_ScriptObject_SetPropertyValue   bgsscriptobjectbindings.cpp:835
namespace f4m_1413d9590 {
// A reference-counted handle that pins an engine object for the duration of the operation.  src: reasoned name
struct SmartHandle {
    void* object;
};

class Resource;
class HandleSource;

void BSFixedString_ctor(SmartHandle* dest, HandleSource* src);
void BSFixedString_dtor(SmartHandle* handle);
void GameVM_SetPropertyValueLatent(void* manager, Resource** resource, SmartHandle* handle, void* owner, uint32_t flags);
void BSScript_Object_IncRef(Resource* resource);
int32_t BSScript_Object_DecRef(Resource* resource);
void BSScript_Object_dtor(Resource* resource);
void BSScript_Variable_Cleanup(void* object);
void MemoryManager_Deallocate(void* heap, void* block, uint32_t flags);
void MemoryManager_UpdateInitState(void* heap, const void* level);

extern void* DAT_1458d3308;
extern uint8_t DAT_1438cc980[];
extern int32_t DAT_1438cce00;

// Returns a block to the engine heap (the debug check reports an unexpected heap state first).  src: reasoned name
inline void FreeBlock(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, block, 0);
}

// Loads a resource through the manager and tears it down when it cannot be unlocked.  src: reasoned name
bool ReleaseResource(void* self, uint32_t flags, Resource* resource, HandleSource* source, void* owner)
{
    {
        SmartHandle handle;
        BSFixedString_ctor(&handle, source);
        Resource* found = resource;
        if (found)
            BSScript_Object_IncRef(found);
        GameVM_SetPropertyValueLatent(DAT_1458d3308, &found, &handle, owner, flags);
        Resource* check = found;
        if (check && !BSScript_Object_DecRef(check)) {
            BSScript_Object_dtor(check);
            FreeBlock(check);
        }
        BSFixedString_dtor(&handle);
    }
    BSScript_Variable_Cleanup(owner);
    return true;
}
}   // namespace f4m_1413d9590

// @f4 0x1413d97f0
// <lambda_643b44eebb608544b466906c36c22d04>::operator()   bgsscriptobjectbindings.cpp:859
namespace f4m_1413d9800 {
class BSFixedString;

class BSScriptObjectBindingsLambda
{
public:
    void operator()(void* arError);
};

struct LambdaContext
{
    void* object;
    BSFixedString* objectName;
};

struct BSStringBuffer
{
    char text[1024];
    const char* result;
    int pad428;
};

extern char DAT_142d930c0[];
extern char DAT_142c4bb83[];

void BSStringT_SPrintF(void* buffer, const char* format, const char* value, const char* fallback);
const char* BSFixedString_QString(BSFixedString* setting);
void BSFixedString_op_shift_left(void* error, const char* value);
void BSScript_Object_CastToString(void* object, char* buffer, unsigned int length, bool flag);

// src: PC_PDB_2019 0x1413d9800
void BSScriptObjectBindingsLambda::operator()(void* arError)
{
    LambdaContext* context = (LambdaContext*)this;
    char objectBuffer[1024];
    BSStringBuffer buffer;

    BSScript_Object_CastToString(context->object, objectBuffer, 0x400, false);
    buffer.result = nullptr;
    buffer.pad428 = 0;
    BSStringT_SPrintF(&buffer, DAT_142d930c0, BSFixedString_QString(context->objectName), objectBuffer);
    BSFixedString_op_shift_left(arError, buffer.result != nullptr ? buffer.result : DAT_142c4bb83);
}
}   // namespace f4m_1413d9800

// @f4 0x1413d99e0
// GameScript::`anonymous namespace'::mem_ScriptObject_StartTimerGameTime   bgsscriptobjectbindings.cpp:895
namespace f4m_1413d99f0 {
// src: PDB 1.10.155 (function purpose/layout)
struct BSScript_IVirtualMachine;
struct BSScript_Object;

// src: PDB 1.10.155
struct BSScript_ICachedErrorMessage {
    void** vtable;
    const char* stringData;
};

// src: PDB 1.10.155
struct BSFixedString {
    unsigned __int64 data;
};

// src: PDB 1.10.155
struct BSTSmartPointer_BSScript_Object {
    BSScript_Object* pPtr;
};

extern const unsigned char DAT_142d8dce0[];  // vtable
extern const char DAT_142da10a8[];           // "Unbound scripts cannot start timers"
extern unsigned char DAT_1438cc980[];        // MemoryManager singleton buffer
extern unsigned DAT_1438cce00;               // MemoryManager init fence
extern unsigned __int64 DAT_1459da230;       // TimerEventHandler singleton
extern unsigned __int64 BSScript_Object_pHandlePolicy;       // BSScript::Object::pHandlePolicy

extern "C" unsigned __int64 BSScript_Object_GetHandle(BSScript_Object* apSelf); // src: PDB 1.10.155 BSScript::Object::GetHandle
extern "C" void BSScript_Object_IncRef(BSScript_Object* apSelf);             // src: PDB 1.10.155 BSScript::Object::IncRef
extern "C" int BSScript_Object_DecRef(BSScript_Object* apSelf);              // src: PDB 1.10.155 BSScript::Object::DecRef
extern "C" void BSScript_Object_dtor(BSScript_Object* apSelf);             // src: PDB 1.10.155 BSScript::Object::~Object
extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage* apThis); // src: PDB 1.10.155 BSScript::ICachedErrorMessage::ICachedErrorMessage
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage* apThis); // src: PDB 1.10.155 BSScript::ICachedErrorMessage::~ICachedErrorMessage
extern "C" void BSFixedString_ctor_2(BSFixedString* apThis);                 // src: PDB 1.10.155 BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* apThis);                 // src: PDB 1.10.155 BSFixedString::~BSFixedString
extern "C" void GameScript_TimerEventHandler_StartGameTimeTimer(void* apSingleton, float afDuration, unsigned int auiFlags, BSTSmartPointer_BSScript_Object* apObject); // src: PDB 1.10.155 GameScript::TimerEventHandler::StartGameTimeTimer
extern "C" void MemoryManager_UpdateInitState(char* apInitialized, unsigned* apInitFence); // src: PDB 1.10.155 MemoryManager::UpdateInitState
extern "C" void MemoryManager_Deallocate(void* apBuffer, void* apPtr, unsigned int abFlag); // src: PDB 1.10.155 MemoryManager::Deallocate

struct Locals_1413d99f0 {
    BSTSmartPointer_BSScript_Object apObject; // +0x20
    BSScript_ICachedErrorMessage v12;         // +0x28
    BSFixedString v14;                        // +0x38
};

// src: PDB 1.10.155 GameScript::`anonymous namespace'::mem_ScriptObject_StartTimerGameTime
extern "C" void GameScript_mem_ScriptObject_StartTimerGameTime(
    BSScript_IVirtualMachine* apVM,
    unsigned int auiStackID,
    BSScript_Object* apSelf,
    float afDuration,
    unsigned int auiFlags)
{
    Locals_1413d99f0 locals;
    unsigned __int64 emptyHandle;
    void** handlePolicyVtable;

    handlePolicyVtable = *(void***)(unsigned __int64)BSScript_Object_pHandlePolicy;
    emptyHandle = ((unsigned __int64 (*)(void*))handlePolicyVtable[6])((void*)(unsigned __int64)BSScript_Object_pHandlePolicy);

    if (BSScript_Object_GetHandle(apSelf) != emptyHandle) {
        locals.apObject.pPtr = apSelf;
        if (apSelf != 0) {
            BSScript_Object_IncRef(apSelf);
        }
        GameScript_TimerEventHandler_StartGameTimeTimer((void*)(unsigned __int64)DAT_1459da230, afDuration, auiFlags, &locals.apObject);
        if (locals.apObject.pPtr != 0) {
            BSScript_Object* pPtr = locals.apObject.pPtr;
            if (BSScript_Object_DecRef(pPtr) == 0) {
                BSScript_Object_dtor(pPtr);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState((char*)DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, pPtr, 0);
            }
        }
    } else {
        BSScript_ICachedErrorMessage_ctor(&locals.v12);
        locals.v12.vtable = (void**)DAT_142d8dce0;
        locals.v12.stringData = DAT_142da10a8;
        BSFixedString_ctor_2(&locals.v14);
        (*(void (**)(BSScript_IVirtualMachine*, BSScript_ICachedErrorMessage*, unsigned int, unsigned int))(*(void***)apVM + 0x3C))(apVM, &locals.v12, auiStackID, 2);
        BSFixedString_dtor(&locals.v14);
        BSScript_ICachedErrorMessage_dtor(&locals.v12);
    }
}
}   // namespace f4m_1413d99f0

// @f4 0x1413d9b30
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllEvents   bgsscriptobjectbindings.cpp:911
namespace f4m_1413d9b40 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458d3308;

struct BSScriptObject;

void BSScript_Object_IncRef(BSScriptObject *);
void GameVM_UnregisterForAllEvents(unsigned __int64, BSScriptObject **);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void MemoryManager_UpdateInitState(void *, void *);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);

// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllEvents  // src: PDB 1.10.155
void mem_ScriptObject_UnregisterForAllEvents(void *apVM, unsigned int auiStackID, BSScriptObject *apSelf)
{
    BSScriptObject *apSelfa = apSelf;
    if (apSelf != nullptr)
        BSScript_Object_IncRef(apSelf);
    GameVM_UnregisterForAllEvents(DAT_1458d3308, &apSelfa);
    BSScriptObject *held = apSelfa;
    if (held != nullptr && BSScript_Object_DecRef(held) == 0)
    {
        BSScript_Object_dtor(held);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, held, 0);
    }
}
}   // namespace f4m_1413d9b40

// @f4 0x1413d9c50
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllHitEvents   bgsscriptobjectbindings.cpp:934
namespace f4m_1413d9c60 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObject {
    void** vtable;
};

struct CombatEventHandler;

extern ScriptVirtualMachine* DAT_1458d3308;
extern CombatEventHandler* DAT_145adcbb0;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void* BSScript_Object_GetHandle(ScriptObject* object);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void GameScript_CombatEventHandler_UnregisterForAllHitEvents(CombatEventHandler* handler, ScriptObject** slot, void* handle);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* flags);

// Papyrus native: removes this object's hit-event registrations for the target.
void GameScript_mem_ScriptObject_UnregisterForAllHitEvents(ScriptVirtualMachine* machine, uint32_t stackId, ScriptObject* self, ScriptObject* target)
{
    void* handle;
    if (target != 0) {
        handle = BSScript_Object_GetHandle(target);
    } else {
        ScriptObject* noneTarget = reinterpret_cast<ScriptObject* (*)(ScriptVirtualMachine*)>(machine->vtable[51])(machine);
        handle = reinterpret_cast<void* (*)(ScriptObject*)>(noneTarget->vtable[6])(noneTarget);
    }
    ScriptObject* previous = self;
    if (self != 0) {
        BSScript_Object_IncRef(self);
    }
    GameScript_CombatEventHandler_UnregisterForAllHitEvents(DAT_145adcbb0, &previous, handle);
    ScriptObject* released = previous;
    if (released != 0) {
        if (BSScript_Object_DecRef(released) == 0) {
            BSScript_Object_dtor(released);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(released, false);
        }
    }
}
}   // namespace f4m_1413d9c60

// @f4 0x1413d9d10
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents   bgsscriptobjectbindings.cpp:946
namespace f4m_1413d9d20 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObject {
    void** vtable;
};

struct CombatEventHandler;

extern ScriptVirtualMachine* DAT_1458d3308;
extern CombatEventHandler* DAT_145adcbb0;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void* BSScript_Object_GetHandle(ScriptObject* object);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(CombatEventHandler* handler, ScriptObject** slot, void* handle);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* flags);

// Papyrus native: removes this object's hit-event registrations for the target.
void GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents(ScriptVirtualMachine* machine, uint32_t stackId, ScriptObject* self, ScriptObject* target)
{
    void* handle;
    if (target != 0) {
        handle = BSScript_Object_GetHandle(target);
    } else {
        ScriptObject* noneTarget = reinterpret_cast<ScriptObject* (*)(ScriptVirtualMachine*)>(machine->vtable[51])(machine);
        handle = reinterpret_cast<void* (*)(ScriptObject*)>(noneTarget->vtable[6])(noneTarget);
    }
    ScriptObject* previous = self;
    if (self != 0) {
        BSScript_Object_IncRef(self);
    }
    GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(DAT_145adcbb0, &previous, handle);
    ScriptObject* released = previous;
    if (released != 0) {
        if (BSScript_Object_DecRef(released) == 0) {
            BSScript_Object_dtor(released);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(released, false);
        }
    }
}
}   // namespace f4m_1413d9d20

// @f4 0x1413d9ef0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllRemoteEvents   bgsscriptobjectbindings.cpp:979
namespace f4m_1413d9f00 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

struct Shared_FUN_1413d9f00;
void BSScript_Object_IncRef(Shared_FUN_1413d9f00* obj) throw();
int32_t BSScript_Object_DecRef(Shared_FUN_1413d9f00* obj) throw();
void BSScript_Object_dtor(Shared_FUN_1413d9f00* obj) throw();

class Handler_FUN_1413d9f00 {
public:
    void GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents(void* unused, Shared_FUN_1413d9f00* arg);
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
    virtual void Slot42(Shared_FUN_1413d9f00** held);
};

void Handler_FUN_1413d9f00::GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents(void* unused, Shared_FUN_1413d9f00* arg)
{
    Shared_FUN_1413d9f00* held = arg;
    if (held)
        BSScript_Object_IncRef(held);
    Slot42(&held);
    Shared_FUN_1413d9f00* obj = held;
    if (obj) {
        if (BSScript_Object_DecRef(obj) == 0) {
            BSScript_Object_dtor(obj);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(obj, false);
        }
    }
}
}   // namespace f4m_1413d9f00

// @f4 0x1413da2d0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForDistanceEvents   bgsscriptobjectbindings.cpp:1030
namespace f4m_1413da2e0 {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da1148[];  // "Cannot unregister for distance events for a None target"
extern const char DAT_142da1180[];  // "Cannot unregister for distance events from a None source"
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1459da220;

struct BSScriptObject;
struct DistanceEventHandler;
struct CachedErrorMessage;

// Virtual machine interface; only the cached-error report at slot 0x1E0 is used.
struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual void b51() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

// A cached error message: its vtable, the plain-text message and a fixed string used to format it.
struct CachedErrorMessage
{
    void *vftable;
    const char *text;
    __int64 fixedString;
};

// Intrusive smart pointer to a script object.
struct SmartObjectPtr
{
    BSScriptObject *pPtr;
};

unsigned __int64 BSScript_Object_GetHandle(BSScriptObject *);
void BSScript_Object_IncRef(BSScriptObject *);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void GameScript_DistanceEventHandler_UnregisterForDistanceEvents(DistanceEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64);
void BSScript_IVirtualMachine_PostErrorToLogger_2(IVirtualMachine *, const char *, unsigned int, int);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);
void MemoryManager_UpdateInitState(void *, void *);
void BSFixedString_ctor_2(void *);
void BSFixedString_dtor(void *);
void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);

namespace GameScript
{
namespace
{
// src: PDB 1.10.155
void mem_ScriptObject_UnregisterForDistanceEvents(IVirtualMachine *apVM, unsigned int auiStackID,
                                                  BSScriptObject *apSelf, BSScriptObject *arg1,
                                                  BSScriptObject *arg2)
{
    BSScriptObject *pPtr;
    DistanceEventHandler *instance;
    CachedErrorMessage errorMessage;
    SmartObjectPtr apObject;
    int stackID = auiStackID;

    if (arg1 != nullptr)
    {
        if (arg2 != nullptr)
        {
            apObject.pPtr = apSelf;
            if (apSelf)
                BSScript_Object_IncRef(apSelf);
            instance = (DistanceEventHandler *)DAT_1459da220;
            // The distance-event handler takes the source handle before the target handle.
            GameScript_DistanceEventHandler_UnregisterForDistanceEvents(instance, &apObject, BSScript_Object_GetHandle(arg1), BSScript_Object_GetHandle(arg2));
            pPtr = apObject.pPtr;
            if (pPtr && BSScript_Object_DecRef(pPtr) == 0)
            {
                BSScript_Object_dtor(pPtr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, pPtr, 0);
            }
        }
        else
        {
            BSScript_IVirtualMachine_PostErrorToLogger_2(apVM, DAT_142da1148, stackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vftable = (void *)&DAT_142d8dce0;
        errorMessage.text = DAT_142da1180;
        BSFixedString_ctor_2(&errorMessage.fixedString);
        apVM->PostCachedErrorToLogger(&errorMessage, stackID, 2);
        BSFixedString_dtor(&errorMessage.fixedString);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}  // namespace
}  // namespace GameScript
}   // namespace f4m_1413da2e0

// @f4 0x1413da650
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForLooksMenuEvent   bgsscriptobjectbindings.cpp:1071
namespace f4m_1413da660 {
struct ListenerRegistry;

struct Listener {
    uint64_t unk00;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern ListenerRegistry* DAT_145adcf00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void BSScript_Object_IncRef(Listener* listener) throw();
int32_t BSScript_Object_DecRef(Listener* listener) throw();
void BSScript_Object_dtor(Listener* listener) throw();
void RemoveRegisteredListener(ListenerRegistry* registry, void** listener) throw();

void GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent(void* unused1, void* unused2, Listener* listener)
{
    Listener* slot = listener;
    if (slot)
        BSScript_Object_IncRef(slot);
    RemoveRegisteredListener(DAT_145adcf00, (void**)&slot);
    Listener* held = slot;
    if (held) {
        if (BSScript_Object_DecRef(held) == 0) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(held, false);
        }
    }
}
}   // namespace f4m_1413da660

// @f4 0x1413da6e0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForLOS   bgsscriptobjectbindings.cpp:1084
namespace f4m_1413da6f0 {
extern "C" {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142da11f8[];  // "Cannot unregister for a LOS event for a None target"
extern const char DAT_142da1230[];  // "Cannot unregister for a LOS event from a None actor"
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1459da228;
}

struct BSScriptObject;
struct LOSEventHandler;
struct CachedErrorMessage;

// Virtual machine interface; the object-handle policy and cached-error report are used.
struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual void *GetObjectHandlePolicy() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

// The object-handle policy builds handles from a reference's form type.
struct IObjectHandlePolicy
{
    virtual void h0() = 0;
    virtual void h1() = 0;
    virtual void h2() = 0;
    virtual void h3() = 0;
    virtual void h4() = 0;
    virtual void h5() = 0;
    virtual void h6() = 0;
    virtual unsigned __int64 GetHandleForObject(unsigned char auiFormType, BSScriptObject *apObject) = 0;
};

// A cached error message: its vtable, the plain-text message and a fixed string used to format it.
struct CachedErrorMessage
{
    void *vftable;
    const char *text;
    __int64 fixedString;
};

// Intrusive smart pointer to a script object.
struct SmartObjectPtr
{
    BSScriptObject *pPtr;
};

extern "C" {
void BSScript_Object_IncRef(BSScriptObject *);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void GameScript_LOSEventHandler_UnregisterForLOSEvents(LOSEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64);
void BSScript_IVirtualMachine_PostErrorToLogger_3(IVirtualMachine *, const char *, unsigned int, int);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);
void MemoryManager_UpdateInitState(void *, void *);
void BSFixedString_ctor_2(void *);
void BSFixedString_dtor(void *);
void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);
}

namespace GameScript
{
namespace
{
// src: PDB 1.10.155
void mem_ScriptObject_UnregisterForLOS(IVirtualMachine *apVM, unsigned int auiStackID,
                                       BSScriptObject *apSelf, TESObjectREFR *arg1,
                                       TESObjectREFR *arg2)
{
    SmartObjectPtr apObject;
    int sourceForm;
    int targetForm;
    unsigned int stackID = auiStackID;
    LOSEventHandler *instance;
    unsigned __int64 handle2;
    __int64 handle1;
    IObjectHandlePolicy *policy;
    BSScriptObject *pPtr;
    CachedErrorMessage errorMessage;

    if (arg1 != nullptr)
    {
        if (arg2 != nullptr)
        {
            policy = (IObjectHandlePolicy *)apVM->GetObjectHandlePolicy();
            sourceForm = arg1->cFormType;
            handle1 = policy->GetHandleForObject(sourceForm, (BSScriptObject *)arg1);
            targetForm = arg2->cFormType;
            handle2 = policy->GetHandleForObject(targetForm, (BSScriptObject *)arg2);
            apObject.pPtr = apSelf;
            if (apSelf)
                BSScript_Object_IncRef(apSelf);
            instance = (LOSEventHandler *)DAT_1459da228;
            GameScript_LOSEventHandler_UnregisterForLOSEvents(instance, &apObject, handle1, handle2);
            pPtr = apObject.pPtr;
            if (pPtr && BSScript_Object_DecRef(pPtr) == 0)
            {
                BSScript_Object_dtor(pPtr);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, pPtr, 0);
            }
        }
        else
        {
            BSScript_IVirtualMachine_PostErrorToLogger_3(apVM, DAT_142da11f8, stackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vftable = (void *)&DAT_142d8dce0;
        errorMessage.text = DAT_142da1230;
        BSFixedString_ctor_2(&errorMessage.fixedString);
        apVM->PostCachedErrorToLogger(&errorMessage, stackID, 2);
        BSFixedString_dtor(&errorMessage.fixedString);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}  // namespace
}  // namespace GameScript
}   // namespace f4m_1413da6f0

// @f4 0x1413daf40
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForTrackedStatsEvent   bgsscriptobjectbindings.cpp:1207
namespace f4m_1413daf50 {
struct ScriptReceiver;
struct ScriptContext;
struct ScriptObject;
struct ScriptEvent;
struct ScriptVM;
struct MemoryManager;

extern ScriptVM* DAT_145add3c8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSScript_Object_IncRef(ScriptObject* object);
uint32_t BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(ScriptVM* vm, ScriptObject* const& object, const ScriptEvent* event);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptObjectReference
{
    ScriptObject* object;

    explicit ScriptObjectReference(ScriptObject* source) : object(source)
    {
        if (source)
            BSScript_Object_IncRef(source);
    }

    void Release()
    {
        ScriptObject* current = object;
        if (current && BSScript_Object_DecRef(current) == 0)
        {
            BSScript_Object_dtor(current);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, current, false);
        }
    }
};

void GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent(ScriptReceiver*, ScriptContext*, ScriptObject* object, const ScriptEvent* event)
{
    ScriptObjectReference reference(object);
    GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(DAT_145add3c8, reference.object, event);
    reference.Release();
}
}   // namespace f4m_1413daf50

// @f4 0x1413dafd0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForTutorialEvent   bgsscriptobjectbindings.cpp:1219
namespace f4m_1413dafe0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct ScriptObject
{
    void BSScript_Object_IncRef();
    uint32_t BSScript_Object_DecRef();
    void BSScript_Object_dtor();
};

// Counted reference to a script object.
struct ScriptObjectPtr
{
    ScriptObject* object;

    ScriptObjectPtr(ScriptObject* target) : object(target)
    {
        if (object)
            object->BSScript_Object_IncRef();
    }
    void Release()
    {
        ScriptObject* current = object;
        if (current && current->BSScript_Object_DecRef() == 0) {
            current->BSScript_Object_dtor();
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, current, false);
        }
    }
};

struct ScriptEventManager
{
    void GameScript_MenuEventHandler_UnregisterForTutorialEvent(const ScriptObjectPtr& object, void* argument);
};

extern ScriptEventManager* DAT_145adcf00;

// Hands the script object and argument on to the manager.
void GameScript_mem_ScriptObject_UnregisterForTutorialEvent(void* owner, uint32_t stackId, ScriptObject* object, void* argument)
{
    ScriptObjectPtr ptr(object);
    DAT_145adcf00->GameScript_MenuEventHandler_UnregisterForTutorialEvent(ptr, argument);
    ptr.Release();
}
}   // namespace f4m_1413dafe0

// @f4 0x1413db060
// GameScript::BindScriptObjectToScript   bgsscriptobjectbindings.cpp:1231
namespace f4m_1413db070 {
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
        kBoolean = 5,
        kVariable = 6,
        kVariableArray = 16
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
    static ScriptType ForParameter(Kind kind)
    {
        if (kind == kVariableArray) {
            ScriptType element(kVariable);
            return element.AsArray();
        }
        return ScriptType(kind);
    }
    ScriptType AsArray() const
    {
        ScriptType array(*this);
        array.primitive.kind += 10;
        return array;
    }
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

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_mem_ScriptObject_AddInventoryEventFilter();
NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_latentMem_ScriptObject_CallFunction();
extern const void* const DAT_142da1428[];
extern const void* const DAT_142da14e8[];
void GameScript_mem_ScriptObject_CallFunctionNoWait();
extern const void* const DAT_142da15a8[];
void GameScript_mem_ScriptObject_CancelTimer();
extern const void* const DAT_142da1688[];
void GameScript_mem_ScriptObject_CancelTimerGameTime();
void GameScript_mem_ScriptObject_CastAs();
NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_latentMem_ScriptObject_GetPropertyValue();
extern const void* const DAT_142da1848[];
extern const void* const DAT_142da1908[];
void GameScript_mem_ScriptObject_IsBoundGameObjectAvailable();
extern const void* const DAT_142da19e8[];
void GameScript_mem_ScriptObject_RegisterForAnimationEvent();
NativeFunction* BSScript_NativeFunction2_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForCustomEvent();
NativeFunction* BSScript_NativeFunction2_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDetectionLOSGain();
NativeFunction* BSScript_NativeFunction2_ctor_3(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDetectionLOSLost();
void GameScript_mem_ScriptObject_RegisterForDirectLOSGain();
NativeFunction* BSScript_NativeFunction4_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDirectLOSLost();
void GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent();
NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent();
void GameScript_mem_ScriptObject_RegisterForHitEvent();
NativeFunction* BSScript_NativeFunction9_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForLooksMenuEvent();
extern const void* const DAT_142da2078[];
void GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent();
NativeFunction* BSScript_NativeFunction4_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent();
extern const void* const DAT_142da2248[];
void GameScript_mem_ScriptObject_RegisterForPlayerSleep();
void GameScript_mem_ScriptObject_RegisterForPlayerTeleport();
void GameScript_mem_ScriptObject_RegisterForPlayerWait();
void GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent();
NativeFunction* BSScript_NativeFunction1_ctor_3(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForRemoteEvent();
NativeFunction* BSScript_NativeFunction2_ctor_4(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent();
extern const void* const DAT_142da2538[];
void GameScript_mem_ScriptObject_RegisterForTutorialEvent();
void GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters();
void GameScript_mem_ScriptObject_RemoveInventoryEventFilter();
void GameScript_mem_ScriptObject_SendCustomEvent();
void GameScript_latentMem_ScriptObject_SetPropertyValue();
extern const void* const DAT_142da2688[];
extern const void* const DAT_142da2748[];
void GameScript_mem_ScriptObject_SetPropertyValueNoWait();
extern const void* const DAT_142da2828[];
void GameScript_mem_ScriptObject_StartTimer();
extern const void* const DAT_142da2908[];
void GameScript_mem_ScriptObject_StartTimerGameTime();
void GameScript_mem_ScriptObject_UnregisterForAllEvents();
void GameScript_mem_ScriptObject_UnregisterForAllCustomEvents();
void GameScript_mem_ScriptObject_UnregisterForAllHitEvents();
void GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents();
void GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents();
void GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents();
void GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents();
void GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents();
void GameScript_mem_ScriptObject_UnregisterForAnimationEvent();
NativeFunction* BSScript_NativeFunction2_ctor_5(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForCustomEvent();
void GameScript_mem_ScriptObject_UnregisterForDistanceEvents();
NativeFunction* BSScript_NativeFunction2_ctor_6(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForHitEvent();
void GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent();
void GameScript_mem_ScriptObject_UnregisterForLOS();
NativeFunction* BSScript_NativeFunction2_ctor_7(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent();
void GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent();
NativeFunction* BSScript_NativeFunction1_ctor_4(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForPlayerSleep();
void GameScript_mem_ScriptObject_UnregisterForPlayerTeleport();
void GameScript_mem_ScriptObject_UnregisterForPlayerWait();
void GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent();
void GameScript_mem_ScriptObject_UnregisterForRemoteEvent();
void GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent();
void GameScript_mem_ScriptObject_UnregisterForTutorialEvent();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 0);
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
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType::ForParameter(first);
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
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType::ForParameter(first);
    function->parameters[1].type = ScriptType::ForParameter(second);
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

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructLatentFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    ConstructFunction2(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first, second);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction2(function, name, scriptClass, callback, baseDispatch, dispatch, result, first, second)
        : 0;
}


void GameScript_BindScriptObjectToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor, "AddInventoryEventFilter", "ScriptObject", GameScript_mem_ScriptObject_AddInventoryEventFilter, machine));
    machine->SetCallableFromTasklets("ScriptObject", "AddInventoryEventFilter", true);
    machine->BindNativeMethod(NewLatentFunction2("CallFunction", "ScriptObject", GameScript_latentMem_ScriptObject_CallFunction, DAT_142da1428, DAT_142da14e8, ScriptType::kVariable, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "CallFunction", true);
    machine->BindNativeMethod(NewFunction2("CallFunctionNoWait", "ScriptObject", GameScript_mem_ScriptObject_CallFunctionNoWait, DAT_142da15a8, ScriptType::kNone, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "CallFunctionNoWait", true);
    machine->BindNativeMethod(NewFunction1("CancelTimer", "ScriptObject", GameScript_mem_ScriptObject_CancelTimer, DAT_142da1688, ScriptType::kNone, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "CancelTimer", true);
    machine->BindNativeMethod(NewFunction1("CancelTimerGameTime", "ScriptObject", GameScript_mem_ScriptObject_CancelTimerGameTime, DAT_142da1688, ScriptType::kNone, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "CancelTimerGameTime", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_2, "CastAs", "ScriptObject", GameScript_mem_ScriptObject_CastAs, machine));
    machine->SetCallableFromTasklets("ScriptObject", "CastAs", true);
    machine->BindNativeMethod(NewLatentFunction1("GetPropertyValue", "ScriptObject", GameScript_latentMem_ScriptObject_GetPropertyValue, DAT_142da1848, DAT_142da1908, ScriptType::kVariable, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "GetPropertyValue", true);
    machine->BindNativeMethod(NewFunction0("IsBoundGameObjectAvailable", "ScriptObject", GameScript_mem_ScriptObject_IsBoundGameObjectAvailable, DAT_142da19e8, ScriptType::kBoolean));
    machine->SetCallableFromTasklets("ScriptObject", "IsBoundGameObjectAvailable", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor, "RegisterForAnimationEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForAnimationEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForAnimationEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_2, "RegisterForCustomEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForCustomEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForCustomEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_3, "RegisterForDetectionLOSGain", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDetectionLOSGain, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSGain", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_3, "RegisterForDetectionLOSLost", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDetectionLOSLost, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSLost", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor, "RegisterForDirectLOSGain", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDirectLOSGain, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSGain", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor, "RegisterForDirectLOSLost", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDirectLOSLost, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSLost", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor, "RegisterForDistanceLessThanEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceLessThanEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor, "RegisterForDistanceGreaterThanEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceGreaterThanEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction9_ctor, "RegisterForHitEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForHitEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForHitEvent", true);
    machine->BindNativeMethod(NewFunction0("RegisterForLooksMenuEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForLooksMenuEvent, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForLooksMenuEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor_2, "RegisterForMagicEffectApplyEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForMagicEffectApplyEvent", true);
    machine->BindNativeMethod(NewFunction1("RegisterForMenuOpenCloseEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent, DAT_142da2248, ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForMenuOpenCloseEvent", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerSleep", "ScriptObject", GameScript_mem_ScriptObject_RegisterForPlayerSleep, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerSleep", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerTeleport", "ScriptObject", GameScript_mem_ScriptObject_RegisterForPlayerTeleport, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerTeleport", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerWait", "ScriptObject", GameScript_mem_ScriptObject_RegisterForPlayerWait, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerWait", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_3, "RegisterForRadiationDamageEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForRadiationDamageEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_4, "RegisterForRemoteEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForRemoteEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForRemoteEvent", true);
    machine->BindNativeMethod(NewFunction2("RegisterForTrackedStatsEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent, DAT_142da2538, ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForTrackedStatsEvent", true);
    machine->BindNativeMethod(NewFunction1("RegisterForTutorialEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForTutorialEvent, DAT_142da2248, ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForTutorialEvent", true);
    machine->BindNativeMethod(NewFunction0("RemoveAllInventoryEventFilters", "ScriptObject", GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RemoveAllInventoryEventFilters", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor, "RemoveInventoryEventFilter", "ScriptObject", GameScript_mem_ScriptObject_RemoveInventoryEventFilter, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RemoveInventoryEventFilter", true);
    machine->BindNativeMethod(NewFunction2("SendCustomEvent", "ScriptObject", GameScript_mem_ScriptObject_SendCustomEvent, DAT_142da15a8, ScriptType::kNone, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "SendCustomEvent", true);
    machine->BindNativeMethod(NewLatentFunction2("SetPropertyValue", "ScriptObject", GameScript_latentMem_ScriptObject_SetPropertyValue, DAT_142da2688, DAT_142da2748, ScriptType::kNone, ScriptType::kString, ScriptType::kVariable));
    machine->SetCallableFromTasklets("ScriptObject", "SetPropertyValue", true);
    machine->BindNativeMethod(NewFunction2("SetPropertyValueNoWait", "ScriptObject", GameScript_mem_ScriptObject_SetPropertyValueNoWait, DAT_142da2828, ScriptType::kNone, ScriptType::kString, ScriptType::kVariable));
    machine->SetCallableFromTasklets("ScriptObject", "SetPropertyValueNoWait", true);
    machine->BindNativeMethod(NewFunction2("StartTimer", "ScriptObject", GameScript_mem_ScriptObject_StartTimer, DAT_142da2908, ScriptType::kNone, ScriptType::kFloat, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "StartTimer", true);
    machine->BindNativeMethod(NewFunction2("StartTimerGameTime", "ScriptObject", GameScript_mem_ScriptObject_StartTimerGameTime, DAT_142da2908, ScriptType::kNone, ScriptType::kFloat, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "StartTimerGameTime", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllEvents, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllCustomEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllCustomEvents, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllCustomEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_3, "UnregisterForAllHitEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllHitEvents, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllHitEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_3, "UnregisterForAllMagicEffectApplyEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMagicEffectApplyEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllMenuOpenCloseEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMenuOpenCloseEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllRadiationDamageEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRadiationDamageEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllRemoteEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRemoteEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllTrackedStatsEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllTrackedStatsEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_5, "UnregisterForAnimationEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAnimationEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAnimationEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_2, "UnregisterForCustomEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForCustomEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForCustomEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_6, "UnregisterForDistanceEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForDistanceEvents, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForDistanceEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction9_ctor, "UnregisterForHitEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForHitEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForHitEvent", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForLooksMenuEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForLooksMenuEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_7, "UnregisterForLOS", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForLOS, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForLOS", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor_2, "UnregisterForMagicEffectApplyEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForMagicEffectApplyEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_4, "UnregisterForMenuOpenCloseEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForMenuOpenCloseEvent", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerSleep", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForPlayerSleep, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerSleep", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerTeleport", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForPlayerTeleport, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerTeleport", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerWait", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForPlayerWait, DAT_142da2078, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerWait", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_3, "UnregisterForRadiationDamageEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForRadiationDamageEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_2, "UnregisterForRemoteEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForRemoteEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForRemoteEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_4, "UnregisterForTrackedStatsEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForTrackedStatsEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_4, "UnregisterForTutorialEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForTutorialEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForTutorialEvent", true);
    context.Leave();
}
}   // namespace f4m_1413db070

// @f4 0x1413dd6e0
// <lambda_6d93e9513b0d38a550502e1a4033d0c6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413dd6f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6d93e951_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413dd6f0

// @f4 0x1413dd760
// <lambda_2ceb816e86f3a44726641008fd24ef2d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413dd770 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2ceb816e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413dd770

// @f4 0x1413dd7f0
// <lambda_d3372feb68fd56946d10a9f53b3487fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413dd800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d3372feb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413dd800

// @f4 0x1413dd810
// <lambda_d3372feb68fd56946d10a9f53b3487fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413dd820 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_d3372feb(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413dd820

// @f4 0x1413dd860
// <lambda_fa73e77b841c4a53757b00f1c5f06190>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413dd870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fa73e77b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413dd870

// @f4 0x1413dd8b0
// <lambda_fa73e77b841c4a53757b00f1c5f06190>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413dd8c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fa73e77b(ManagedObject* const& object)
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
}   // namespace f4m_1413dd8c0

// @f4 0x1413de070
// BSScript::IVirtualMachine::PostErrorToLogger<char const [56]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de080 {
// Forward declarations for types not in shared headers

struct BSScript_ICachedErrorMessage_vtbl;  // src: PDB 1.10.155

struct BSScript_ICachedErrorMessage  // src: PDB 1.10.155
{
    BSScript_ICachedErrorMessage_vtbl *__vftable;
};

struct CachedErrorMessageImpl_char : BSScript_ICachedErrorMessage  // src: reasoned
{
    const char *m_data;
};

// Extern declarations for callees

extern void __fastcall BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage *thisPtr);  // ICachedErrorMessage ctor
extern void __fastcall BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage *thisPtr);  // ICachedErrorMessage dtor
extern void __fastcall BSFixedString_ctor_2(BSFixedString *thisPtr);  // BSFixedString ctor
extern void __fastcall BSFixedString_dtor(BSFixedString *thisPtr);  // BSFixedString dtor

extern const void *DAT_142d8dce0;  // CachedErrorMessageImpl<const char*> vtable

enum BSScript_ErrorLogger_Severity : unsigned int {};  // src: PDB 1.10.155

struct BSScript_IVirtualMachine;  // src: PDB 1.10.155

struct BSScript_IVirtualMachine_vtbl  // src: PDB 1.10.155
{
    char _pad[0x1e0];
    void (__fastcall *PostCachedErrorToLogger)(BSScript_IVirtualMachine *thisPtr, const BSScript_ICachedErrorMessage *msg, unsigned int stackID, BSScript_ErrorLogger_Severity severity);
};

struct BSScript_IVirtualMachine  // src: PDB 1.10.155
{
    BSScript_IVirtualMachine_vtbl *__vftable;
    void BSScript_IVirtualMachine_PostErrorToLogger_2(const void *aFunctorOrString, unsigned int aStackID, BSScript_ErrorLogger_Severity aSeverity);
};

struct PostErrorLocals  // src: reasoned
{
    CachedErrorMessageImpl_char cachedMsg;
    BSFixedString fixedStr;
};

// PostErrorToLogger<char const [56]>  // src: PDB 1.10.155
void BSScript_IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_2(
    const void *aFunctorOrString,
    unsigned int aStackID,
    BSScript_ErrorLogger_Severity aSeverity)
{
    PostErrorLocals locals;

    BSScript_ICachedErrorMessage_ctor(&locals.cachedMsg);
    locals.cachedMsg.__vftable = (BSScript_ICachedErrorMessage_vtbl *)&DAT_142d8dce0;
    locals.cachedMsg.m_data = (const char *)aFunctorOrString;
    BSFixedString_ctor_2(&locals.fixedStr);
    this->__vftable->PostCachedErrorToLogger(this, &locals.cachedMsg, aStackID, aSeverity);
    BSFixedString_dtor(&locals.fixedStr);
    BSScript_ICachedErrorMessage_dtor(&locals.cachedMsg);
}
}   // namespace f4m_1413de080

// @f4 0x1413de340
// BSScript::IVirtualMachine::PostErrorToLogger<char const [69]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de350 {
namespace BSScript
{
    class ICachedErrorMessage;
}

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

struct ErrorText
{
    void* buffer;
    void* unknown08;
};
void BSFixedString_ctor_2(ErrorText* text);
void BSFixedString_dtor(ErrorText* text);

namespace BSScript
{
    // Base of the cached error messages; the external routines set up and tear down its state.
    class __declspec(novtable) ICachedErrorMessage
    {
    public:
        __forceinline ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        __forceinline void Release() { BSScript_ICachedErrorMessage_dtor(this); }
        virtual void GetMessageText() = 0;
    };

    namespace Internal
    {
        template <class Source>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            __forceinline CachedErrorMessageImpl(Source newSource) : source(newSource) { BSFixedString_ctor_2(&text); }
            __forceinline void Release()
            {
                BSFixedString_dtor(&text);
                ICachedErrorMessage::Release();
            }
            virtual void GetMessageText() {}

            Source source;
            ErrorText text;
        };
    }
}

struct ScriptMachine;
typedef void (*ReportErrorFunction)(ScriptMachine* machine, void* message, uint32_t stackId, uint32_t severity);

struct ScriptMachine
{
    ReportErrorFunction* vtable;
};

// Wraps the text in a cached error message and reports it through the machine's error slot.
void BSScript_IVirtualMachine_PostErrorToLogger(ScriptMachine* machine, const char* text, uint32_t stackId, uint32_t severity)
{
    BSScript::Internal::CachedErrorMessageImpl<const char*> error(text);
    machine->vtable[60](machine, &error, stackId, severity);
    error.Release();
}
}   // namespace f4m_1413de350

// @f4 0x1413de4f0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_5e22222e88f89aa437ed888b8d110152> >   bsscriptivirtualmachine.h:537
namespace f4m_1413de470 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142da2f30;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_2(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142da2f30;
    message.text = text;
    BSFixedString_ctor_2(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_1413de470

// @f4 0x1413de600
// std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>::_ApplyX<bool,BSScrapArray<BSScript::Variable> &>   xrefwrap:431
namespace f4m_1413de610 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool std_Callable_obj_ApplyX(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413de610

// @f4 0x1413de620
// std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>::_ApplyX<bool,BSScrapArray<BSScript::Variable> &>   xrefwrap:431
namespace f4m_1413de630 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool std_Callable_obj_ApplyX_2(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413de630

// @f4 0x1413de780
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_2e181db9a4c022a1b83804463601a25a> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_1413de790 {
// The stored callback target for a std::function<void(BSScript::Variable&)>
// keeps its lambda and allocator in a heap block taken from the engine's per-thread
// scrap memory.  src: RTTI (the target's vtable is std::_Func_impl of a lambda with
// BSTThreadScrapSTLAllocator and a BSScript::Variable& argument).

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" char DAT_142da2f68;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The two words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&DAT_142da2f68), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Reset_alloc(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace f4m_1413de790

// @f4 0x1413de960
// BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper<BSScript::Variable>   bsscriptarraywrapper.h:31
namespace f4m_1413de970 {
void BSScript_Variable_Cleanup(void* variable) throw();

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kArrayStart = 10
    };

    void SetArray() { eRawType += kArrayStart; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        void* oldValue = value.p;
        value.p = 0;
        kOld.value.p = oldValue;
        BSScript_Variable_Cleanup(&kOld);
    }

    TypeInfo varType;
    union
    {
        int i;
        void* volatile p;
    } value;
};

struct InitializedVariable : Variable
{
    InitializedVariable()
    {
        varType.uiData = 0;
        varType.eRawType = 0;
    }
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM);

    InitializedVariable kWrappedVar;
};

// src: PC_PDB_2019 0x1413de970
template <> ArrayWrapper<Variable>::ArrayWrapper(IVirtualMachine&)
{
    TypeInfo kElementType;
    kElementType.uiData = 0;
    kWrappedVar.value.p = 0;
    kElementType.eRawType = TypeInfo::kVar;
    TypeInfo kType = kElementType;
    kType.SetArray();
    kWrappedVar.ChangeType(kType);
}
}
}   // namespace f4m_1413de970

// @f4 0x1413de9c0
// BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper<BSScript::Variable>   bsscriptarraywrapper.h:57
namespace f4m_1413de9d0 {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace f4m_1413de9d0

// @f4 0x1413de9f0
// BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper<BSScript::Variable>   bsscriptarraywrapper.h:48
namespace f4m_1413dea00 {
namespace BSScript {

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    TypeInfo() { uData.raw = 0; }
    TypeInfo(RawType t) { uData.raw = 0; uData.type = t; }

    bool IsArray() const { return uData.type - 11 <= 6; }
    bool IsObject() const { return uData.type >= 0x12; }

    TypeInfo GetArray() const
    {
        TypeInfo r = *this;
        if (!r.IsArray())
        {
            if (!r.IsObject())
            {
                if (!r.IsArray())
                    r.uData.type += 10;
            }
            else if (!(r.uData.raw & 1))
                r.uData.raw |= 1;
        }
        return r;
    }

    bool operator==(const TypeInfo& r) const { return uData.raw == r.uData.raw; }

    union
    {
        uint64_t raw;
        uint32_t type;
    } uData;
};

class IVirtualMachine;

class Variable
{
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}
    explicit Variable(const TypeInfo& t) : VarType(t), uiValue(0) {}
    ~Variable() throw() { Cleanup(); }

    Variable& operator=(const Variable& r) { Assign(r); return *this; }

    const TypeInfo& GetType() const { return VarType; }

    void Swap(Variable& r)
    {
        std::swap(VarType, r.VarType);
        std::swap(uiValue, r.uiValue);
    }

    TypeInfo VarType;       // 0x00
    uint64_t uiValue;       // 0x08

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

template <class T>
class ArrayWrapper
{
public:
    ArrayWrapper(const Variable& akVarToWrap, IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM) { return TypeInfo(TypeInfo::kVar).GetArray(); }

    Variable kWrappedVar;
};

// src: PC_PDB_2019 0x1413dea00
template <>
ArrayWrapper<Variable>::ArrayWrapper(const Variable& akVarToWrap, IVirtualMachine& arVM)
{
    if (QTypeInfo(arVM) == akVarToWrap.GetType())
    {
        kWrappedVar = akVarToWrap;
    }
    else
    {
        Variable tmp(QTypeInfo(arVM));
        tmp.Swap(kWrappedVar);
    }
}

}
}   // namespace f4m_1413dea00

// @f4 0x1413dea90
// BSAutoLock<BSScript::Array,BSAutoLockDefaultPolicy>::BSAutoLock<BSScript::Array,BSAutoLockDefaultPolicy>   bsautolock.h:99
namespace f4m_1413deaa0 {
void BSSpinLock_Lock(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAutoLock_ctor(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = p1;
    BSSpinLock_Lock((p1 + 0x10), 0);
    return p0;
}
}   // namespace f4m_1413deaa0

// @f4 0x1413deb40
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47e702b0c5ebec40c409f83a239e76ea> >::CachedErrorMessageImpl<<lambda_47e702b0c5ebec40c409f83a239e76ea> >   bsscripterrorlogger.h:159
namespace f4m_1413deb50 {
extern char DAT_142da2f30;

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
    object->vtable = &DAT_142da2f30;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413deb50

// @f4 0x1413deb80
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5e22222e88f89aa437ed888b8d110152> >::CachedErrorMessageImpl<<lambda_5e22222e88f89aa437ed888b8d110152> >   bsscripterrorlogger.h:159
namespace f4m_1413deb90 {
extern char DAT_142da2f18;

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
    object->vtable = &DAT_142da2f18;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413deb90

// @f4 0x1413debc0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_643b44eebb608544b466906c36c22d04> >::CachedErrorMessageImpl<<lambda_643b44eebb608544b466906c36c22d04> >   bsscripterrorlogger.h:159
namespace f4m_1413debd0 {
extern char DAT_142da2f48;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_2(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor_3(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142da2f48;
    BSFixedString_ctor_2(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413debd0

// @f4 0x1413dec00
// BSScript::NativeFunction0<BSScript::Object,void>::NativeFunction0<BSScript::Object,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dec10 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da2078[];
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
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da2078;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413dec10

// @f4 0x1413dec80
// BSScript::NativeFunction0<BSScript::Object,bool>::NativeFunction0<BSScript::Object,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dec90 {
extern char DAT_142da19e8;
extern __declspec(thread) int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_ctor_2(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da19e8;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413dec90

// @f4 0x1413dee10
// BSScript::NativeFunction1<BSScript::Object,void,BSFixedString const &>::NativeFunction1<BSScript::Object,void,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dee20 {
// The engine's thread-local guard word used while script values are built.
extern "C" __declspec(thread) uint32_t etMemContextS;

// An eight-byte Papyrus value; the low word carries the type tag.  src: reasoned name
union TypeValue {
    uint64_t raw;    // +0x00
    uint32_t type;   // +0x00
};

// Storage block behind a parameter list: a count followed by type entries.
// src: reasoned name
struct TypeBlock {
    uint32_t  count;      // +0x00
    uint32_t  pad;        // +0x04
    TypeValue entries[1]; // +0x08
};

// Inline array of parameter type entries.  src: reasoned name
struct TypeArray {
    TypeBlock* block;      // +0x00
    uint16_t   count;      // +0x08
    uint16_t   capacity;   // +0x0a
};

// A native script function object.  src: reasoned name (BSScript::NativeFunction1)
struct NativeFunction {
    void*     vtbl;        // +0x00
    char      pad08[0x20];
    TypeValue returnType;  // +0x28
    TypeArray params;      // +0x30
    char      pad40[0x10];
    void*     fn;          // +0x50
};

// Saves the thread-local word and restores it when it goes out of scope.
// src: reasoned name
struct TlsGuard {
    uint32_t saved;

    explicit TlsGuard(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~TlsGuard() { etMemContextS = saved; }
};

void NF_util_NativeFunctionBase_ctor(NativeFunction*, const char*, const char*, bool, uint32_t);

// The vtable of BSScript::NativeFunction1<Object, void, const BSFixedString&>.
extern "C" char DAT_142da2248[];

// Builds a native script function taking one string parameter.  src: reasoned name
NativeFunction* BSScript_NativeFunction1_ctor_4(NativeFunction* self, const char* name, const char* desc,
                              void* fn)
{
    NF_util_NativeFunctionBase_ctor(self, name, desc, false, 1);
    self->fn = fn;
    self->vtbl = DAT_142da2248;

    TlsGuard guard(0x12);

    // The function returns nothing.
    TypeValue ret;
    ret.raw = 0;
    ret.type = 0;
    TypeValue& retType = self->returnType;
    retType = ret;

    // Its single parameter is a string.
    TypeValue param;
    param.raw = 0;
    param.type = 2;
    self->params.block->entries[0] = param;

    return self;
}
}   // namespace f4m_1413dee20

// @f4 0x1413deeb0
// BSScript::NativeFunction1<BSScript::Object,void,unsigned int>::NativeFunction1<BSScript::Object,void,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413deec0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da1688[];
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
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da1688;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413deec0

// @f4 0x1413df150
// BSScript::NativeFunction1<BSScript::Object,bool,BSFixedString const &>::NativeFunction1<BSScript::Object,bool,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df160 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da1848[];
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

NativeFunction* BSScript_NativeFunction1_ctor_6(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da1848;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413df160

// @f4 0x1413df1f0
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df200 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da2538[];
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

NativeFunction* BSScript_NativeFunction2_ctor_8(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da2538;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413df200

// @f4 0x1413df2a0
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::ArrayWrapper<B   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df2b0 {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;
    class Object;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2);

        NativeFunction2(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413df2b0
    template <>
    NativeFunction2<Object, void, const BSFixedString&, ArrayWrapper<Variable>>::NativeFunction2(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 2)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(2);
        paramType = &params[1].type;
        *paramType = MakeArrayType(MakeType(6));
    }
}
}   // namespace f4m_1413df2b0

// @f4 0x1413df360
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df370 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da2828[];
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

NativeFunction* BSScript_NativeFunction2_ctor_9(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da2828;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(6);
	}
	return apThis;
}
}   // namespace f4m_1413df370

// @f4 0x1413df410
// BSScript::NativeFunction2<BSScript::Object,void,float,unsigned int>::NativeFunction2<BSScript::Object,void,float,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df420 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext_1413df420
{
    explicit ScopedMemoryContext_1413df420(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1413df420() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (0 = none, 3 = int, 4 = float, 5 = bool).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is NF_util_NativeFunctionBase_ctor.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    class Object;

    // src: RTTI (vtable ??_7?$NativeFunction2@VObject@BSScript@@XMI@BSScript@@6B@)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction2(const char* name, const char* className, void* function);
        virtual ~NativeFunction2();

        void* callback;              // 0x50
    };
}

// Registers the parameter and return types (void (float, unsigned int)) under memory context 0x12.
template <>
BSScript::NativeFunction2<BSScript::Object, void, float, uint32_t>::NativeFunction2(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, false, 2), callback(function)
{
    ScopedMemoryContext_1413df420 context(0x12);
    returnType = TypeInfo(0);
    const uint32_t types[2] = { 4, 3 };   // float, unsigned int
    for (uint32_t i = 0; i < 2; ++i)
        parameters[i].type = TypeInfo(types[i]);
}
}   // namespace f4m_1413df420

// @f4 0x1413dfbc0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::ArrayWrapper<B   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dfbd0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext_1413dfbd0
{
    explicit ScopedMemoryContext_1413dfbd0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1413dfbd0() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* pPtr; };

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (0 = none, 3 = int, 4 = float, 5 = bool).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
        TypeInfo MakeArray() const { TypeInfo t(*this); t.type = 0x10; return t; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is NF_util_NativeFunctionBase_ctor.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    class Object;
    class Variable;
    class IVirtualMachine;
    template <class T> class ArrayWrapper {};

    // src: RTTI (vtable ??_7?$NativeFunction2@VObject@BSScript@@_NAEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        typedef R (*StubFunction)(IVirtualMachine*, uint32_t, Base*, A1, A2);

        NativeFunction2(const char* asName, const char* asObjName, StubFunction apStub, const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);
        virtual ~NativeFunction2();

        StubFunction pStub;          // 0x50
    };
}

// src: PC_PDB_2019 0x1413dfbd0
// Registers the parameter and return types (bool (const BSFixedString&, ArrayWrapper<Variable>)) under memory context 0x12.
template <>
BSScript::NativeFunction2<BSScript::Object, bool, const BSFixedString&, BSScript::ArrayWrapper<BSScript::Variable> >::NativeFunction2(const char* asName, const char* asObjName, StubFunction apStub, const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
    : NativeFunctionBase_FUN_14270da50(asName, asObjName, false, 2), pStub(apStub)
{
    ScopedMemoryContext_1413dfbd0 context(0x12);
    returnType = TypeInfo(5);
    const uint32_t types[2] = { 2, 6 };
    const bool isArray[2] = { false, true };
    for (uint32_t i = 0; i < 2; ++i)
    {
        TypeInfo t(types[i]);
        if (isArray[i])
            t = t.MakeArray();
        parameters[i].type = t;
    }
}
}   // namespace f4m_1413dfbd0

// @f4 0x1413dfc90
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::Variable>::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::Variable>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dfca0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da2688[];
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

NativeFunction* BSScript_NativeFunction2_ctor_10(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da2688;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(6);
	}
	return apThis;
}
}   // namespace f4m_1413dfca0

// @f4 0x1413e04b0
// BSScript::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,TESForm *,int,int,int,int,bool>::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Obje   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413e04c0 {
namespace BSScript {
class Object;
}
class TESForm;
struct BSFixedString;
extern const BSFixedString sBaseObjectNameC_f;
struct VirtualMachine;
struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  volatile long references;
};
struct TypeInfo {
  union Data {
    uintptr_t value;
    unsigned raw;
    ObjectTypeInfo *object;
  } data;
  TypeInfo() {}
  TypeInfo(unsigned type) {
    data.value = 0;
    data.raw = type;
  }
  TypeInfo &operator=(const TypeInfo &type) {
    data = type.data;
    return *this;
  }
};
struct ObjectTypePtr {
  ObjectTypeInfo *ptr;
  ObjectTypePtr() : ptr(0) {}
  void release() {
    ObjectTypeInfo *object = ptr;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};
extern TypeInfo BSScript_TypeInfo_ctor(const ObjectTypePtr &, bool) throw();
struct VMMethods {
  void (*precedingMethods[8])();
  bool (*getNamedType)(VirtualMachine *, const BSFixedString &,
                       ObjectTypePtr &);
  bool (*getType)(VirtualMachine *, unsigned, ObjectTypePtr &);
};
struct VirtualMachine {
  VMMethods *methods;
};
enum FormType { GenericForm = 0 };
enum ScriptType { None = 0, Object = 1, Integer = 3, Boolean = 5 };

template <FormType Form> inline TypeInfo formType(VirtualMachine *vm) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data =
      (vm->methods->getType(vm, Form, handle) ? BSScript_TypeInfo_ctor(handle, false)
                                              : TypeInfo(Object))
          .data;
  handle.release();
  return resolved;
}
inline TypeInfo scriptObjectType(VirtualMachine *vm) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data = (vm->methods->getNamedType(vm, sBaseObjectNameC_f, handle)
                       ? BSScript_TypeInfo_ctor(handle, false)
                       : TypeInfo(Object))
                      .data;
  handle.release();
  return resolved;
}
struct Parameter {
  const char *name;
  TypeInfo type;
};
struct NativeFunction {
  const struct NativeDispatch *dispatch;
  unsigned references;
  const char *name;
  const char *objectName;
  const char *stateName;
  TypeInfo result;
  struct ParameterTable {
    Parameter *entries;
    unsigned short count, total;
  } parameters;
  bool isStatic;
  unsigned char flags[2];
  unsigned userFlags;
  const char *documentation;
  typedef void (*Callback)(VirtualMachine *, unsigned, BSScript::Object *,
                           BSScript::Object *, BSScript::Object *, TESForm *,
                           TESForm *, int, int, int, int, bool);
  Callback callback;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch DAT_142da1f98;
extern void NF_util_NativeFunctionBase_ctor(NativeFunction *, const char *, const char *, bool,
                          unsigned) throw();

NativeFunction *BSScript_NativeFunction9_ctor(NativeFunction *function, const char *name,
                              const char *object,
                              NativeFunction::Callback callback,
                              VirtualMachine **vm) {
  NF_util_NativeFunctionBase_ctor(function, name, object, false, 9);
  function->dispatch = &DAT_142da1f98;
  function->callback = callback;
  MemoryContext context(18);
  function->result = TypeInfo(None);
  function->parameters.entries[0].type = scriptObjectType(*vm);
  function->parameters.entries[1].type = scriptObjectType(*vm);
  function->parameters.entries[2].type = formType<GenericForm>(*vm);
  function->parameters.entries[3].type = formType<GenericForm>(*vm);
  function->parameters.entries[4].type = TypeInfo(Integer);
  function->parameters.entries[5].type = TypeInfo(Integer);
  function->parameters.entries[6].type = TypeInfo(Integer);
  function->parameters.entries[7].type = TypeInfo(Integer);
  function->parameters.entries[8].type = TypeInfo(Boolean);
  context.restore();
  return function;
}
}   // namespace f4m_1413e04c0

// @f4 0x1413e0740
// BSScript::NativeLatentFunction1<BSScript::Object,BSScript::Variable,BSFixedString const &>::NativeLatentFunction1<BSScript::Object,BSScript::Variable,BSFixedString const &>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413e0750 {
extern const void* const DAT_142da1908; // ??_7?$NativeLatentFunction1@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@@BSScript@@6B@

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

// NativeLatentFunction1<BSScript::Object, Variable, ...> (vtable ??_7?$NativeLatentFunction1@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction1_1413e0750
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction1_1413e0750(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_ctor_6(BSScript::ObjectLatentNativeFunction1_1413e0750* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction1_1413e0750::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::Object, Variable, ...> vtable); Variable is script type 6
ObjectLatentNativeFunction1_1413e0750::ObjectLatentNativeFunction1_1413e0750(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction1_ctor_6(this, name, className, callback, extra);
    vtable = &DAT_142da1908;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e0750

// @f4 0x1413e0790
// BSScript::NativeLatentFunction2<BSScript::Object,BSScript::Variable,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::NativeLatentFunction2<BSScript::Object,BSScript::Variable,BSFixe   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413e07a0 {
extern const void* const DAT_142da14e8; // ??_7?$NativeLatentFunction2@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@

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

// NativeLatentFunction2<BSScript::Object, Variable, ...> (vtable ??_7?$NativeLatentFunction2@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction2_1413e07a0
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction2_1413e07a0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_11(BSScript::ObjectLatentNativeFunction2_1413e07a0* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction2_1413e07a0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<BSScript::Object, Variable, ...> vtable); Variable is script type 6
ObjectLatentNativeFunction2_1413e07a0::ObjectLatentNativeFunction2_1413e07a0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor_11(this, name, className, callback, extra);
    vtable = &DAT_142da14e8;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e07a0

// @f4 0x1413e07e0
// BSScript::NativeLatentFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::NativeLatentFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413e07f0 {
extern const void* const DAT_142da2748; // ??_7?$NativeLatentFunction2@VObject@BSScript@@XAEBVBSFixedString@@VVariable@2@@BSScript@@6B@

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

// NativeLatentFunction2<BSScript::Object, void, ...> (vtable ??_7?$NativeLatentFunction2@VObject@BSScript@@XAEBVBSFixedString@@VVariable@2@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction2_1413e07f0
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction2_1413e07f0(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_10(BSScript::ObjectLatentNativeFunction2_1413e07f0* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction2_1413e07f0::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<BSScript::Object, void, ...> vtable); void is script type 0
ObjectLatentNativeFunction2_1413e07f0::ObjectLatentNativeFunction2_1413e07f0(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor_10(this, name, className, callback, extra);
    vtable = &DAT_142da2748;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e07f0

// @f4 0x1413e08b0
// GameScript::AnimCallbackMgr::AnimEvent::AnimEvent   bgsgamescriptanimcallbackmgr.h:215
namespace f4m_1413e08c0 {
void BSFixedString_ctor(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* AnimCallbackMgr_AnimEvent_ctor(char* p0, uint32_t p1, void* p2)
{
    *reinterpret_cast<uint32_t*>(p0) = p1;
    BSFixedString_ctor((p0 + 0x8), p2);
    return p0;
}
}   // namespace f4m_1413e08c0

// @f4 0x1413e0930
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47e702b0c5ebec40c409f83a239e76ea> >::~CachedErrorMessageImpl<<lambda_47e702b0c5ebec40c409f83a239e76ea> >
namespace f4m_1413e0940 {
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
}   // namespace f4m_1413e0940

// @f4 0x1413e0950
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5e22222e88f89aa437ed888b8d110152> >::~CachedErrorMessageImpl<<lambda_5e22222e88f89aa437ed888b8d110152> >
namespace f4m_1413e0960 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_2();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_2()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1413e0960

// @f4 0x1413e0970
// BSScript::Internal::CachedErrorMessageImpl<<lambda_643b44eebb608544b466906c36c22d04> >::~CachedErrorMessageImpl<<lambda_643b44eebb608544b466906c36c22d04> >
namespace f4m_1413e0980 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor_3();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor_3()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1413e0980

// @f4 0x1413e0b90
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47e702b0c5ebec40c409f83a239e76ea> >::`scalar deleting destructor'
namespace f4m_1413e0ba0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87513c01 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87513c01* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_87513c01* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87513c01* CachedErrorMessageImpl_87513c01::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413e0ba0

// @f4 0x1413e0c00
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5e22222e88f89aa437ed888b8d110152> >::`scalar deleting destructor'
namespace f4m_1413e0c10 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9581e4b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9581e4b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9581e4b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9581e4b0* CachedErrorMessageImpl_9581e4b0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413e0c10

// @f4 0x1413e0c70
// BSScript::Internal::CachedErrorMessageImpl<<lambda_643b44eebb608544b466906c36c22d04> >::`scalar deleting destructor'
namespace f4m_1413e0c80 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ef55d7a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ef55d7a0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ef55d7a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ef55d7a0* CachedErrorMessageImpl_ef55d7a0::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413e0c80

// @f4 0x1413e0ce0
// BSScript::NativeFunction0<BSScript::Object,void>::`scalar deleting destructor'
namespace f4m_1413e0cf0 {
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
}   // namespace f4m_1413e0cf0

// @f4 0x1413e0d40
// BSScript::NativeFunction0<BSScript::Object,bool>::`scalar deleting destructor'
namespace f4m_1413e0d50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e0d50

// @f4 0x1413e0da0
// BSScript::NativeFunction1<BSScript::Object,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e0db0 {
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
}   // namespace f4m_1413e0db0

// @f4 0x1413e0e00
// BSScript::NativeFunction1<BSScript::Object,void,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e0e10 {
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
}   // namespace f4m_1413e0e10

// @f4 0x1413e0e60
// BSScript::NativeFunction1<BSScript::Object,void,unsigned int>::`scalar deleting destructor'
namespace f4m_1413e0e70 {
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
}   // namespace f4m_1413e0e70

// @f4 0x1413e0ec0
// BSScript::NativeFunction1<BSScript::Object,void,BSScript::Object *>::`scalar deleting destructor'
namespace f4m_1413e0ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e0ed0

// @f4 0x1413e0f20
// BSScript::NativeFunction1<BSScript::Object,void,TESForm *>::`scalar deleting destructor'
namespace f4m_1413e0f30 {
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
}   // namespace f4m_1413e0f30

// @f4 0x1413e0f80
// BSScript::NativeFunction1<BSScript::Object,bool,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e0f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_destructor_6(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e0f90

// @f4 0x1413e0fe0
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>::`scalar deleting destructor'
namespace f4m_1413e0ff0 {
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
}   // namespace f4m_1413e0ff0

// @f4 0x1413e1040
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::`scalar deleting destructor'
namespace f4m_1413e1050 {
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
}   // namespace f4m_1413e1050

// @f4 0x1413e10a0
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::`scalar deleting destructor'
namespace f4m_1413e10b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_3(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e10b0

// @f4 0x1413e1100
// BSScript::NativeFunction2<BSScript::Object,void,float,unsigned int>::`scalar deleting destructor'
namespace f4m_1413e1110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1110

// @f4 0x1413e1160
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e1170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_5(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1170

// @f4 0x1413e11c0
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSScript::Object *>::`scalar deleting destructor'
namespace f4m_1413e11d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_6(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e11d0

// @f4 0x1413e1220
// BSScript::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e1230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_7(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1230

// @f4 0x1413e1280
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e1290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_8(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1290

// @f4 0x1413e12e0
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *>::`scalar deleting destructor'
namespace f4m_1413e12f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_9(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e12f0

// @f4 0x1413e1340
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::`scalar deleting destructor'
namespace f4m_1413e1350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_10(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1350

// @f4 0x1413e13a0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::Variable>::`scalar deleting destructor'
namespace f4m_1413e13b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_11(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e13b0

// @f4 0x1413e1400
// BSScript::NativeFunction2<BSScript::Object,bool,BSScript::Object *,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e1410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_12(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1410

// @f4 0x1413e1460
// BSScript::NativeFunction2<BSScript::Object,bool,TESObjectREFR *,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e1470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_destructor_13(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1470

// @f4 0x1413e14c0
// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::`scalar deleting destructor'
namespace f4m_1413e14d0 {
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
}   // namespace f4m_1413e14d0

// @f4 0x1413e1520
// BSScript::NativeFunction4<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,bool>::`scalar deleting destructor'
namespace f4m_1413e1530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1530

// @f4 0x1413e1580
// BSScript::NativeFunction4<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *,BSFixedString const &,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e1590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1590

// @f4 0x1413e15e0
// BSScript::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,TESForm *,int,int,int,int,bool>::`scalar deleting destructor'
namespace f4m_1413e15f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction9_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e15f0

// @f4 0x1413e1640
// BSScript::NativeLatentFunction1<BSScript::Object,BSScript::Variable,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413e1650 {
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
}   // namespace f4m_1413e1650

// @f4 0x1413e16a0
// BSScript::NativeLatentFunction2<BSScript::Object,BSScript::Variable,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::`scalar deleting destructor'
namespace f4m_1413e16b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e16b0

// @f4 0x1413e1700
// BSScript::NativeLatentFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::`scalar deleting destructor'
namespace f4m_1413e1710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_destructor_2(void* apArg1, int apArg2)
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
}   // namespace f4m_1413e1710

// @f4 0x1413e1760
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1413e1770 {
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

namespace BSScript
{
class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ArgumentsCallback* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ArgumentsCallback* ArgumentsCallback::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1413e1770

// @f4 0x1413e17b0
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1413e17c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413e17c0

// @f4 0x1413e1980
// BSScript::NativeFunction0<BSScript::Object,void>::StubHandler<void,0,BSScript::NativeFunction0<BSScript::Object,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1990 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e1990)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413e1990(void* stack, NativeFunction1413e1990 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e1990

// @f4 0x1413e1a60
// BSScript::NativeFunction1<BSScript::Object,void,BSFixedString const &>::StubHandler<void,BSFixedString const &,0,BSScript::NativeFunction1<BSScript::Object,void,BSFixedString const &>::DummyStruct>::C   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1a70 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e1a70)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e1a70(void* stack, NativeFunction1413e1a70 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e1a70

// @f4 0x1413e1b40
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>::StubHandler<void,BSFixedString const &,int,0,BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>::Dum   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1b50 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e1b50)(void* vm, uint32_t stackID, void* object, void* first, uint32_t second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction_1413e1b50(void* stack, NativeFunction1413e1b50 function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e1b50

// @f4 0x1413e1c30
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::StubHandler<void,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable>,0,   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1c40 {
struct PapyrusVariable;
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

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
    PapyrusVariable(const PapyrusVariable& other)
    {
        rawType = 0;
        type = 0;
        value = 0;
        BSScript_Variable_Assign(this, &other);
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);

typedef void (*NativeFunction1413e1c40)(void* vm, uint32_t stackID, void* object, void* first, PapyrusVariable second);

// src: reasoned name (unpacks the object, calls the native function pointer with an argument and a variable, then resets the result to none)
bool CallNativeFunction_1413e1c40(void* stack, NativeFunction1413e1c40 function, void* first, PapyrusVariable second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    {
        PapyrusVariable none;
        BSScript_Variable_Assign(&none, &DAT_145a69250);
        uint64_t swapped = result->rawType;
        result->rawType = none.rawType;
        none.rawType = swapped;
        swapped = none.value;
        none.value = result->value;
        result->value = swapped;
        BSScript_Variable_Cleanup(&none);
    }
    BSScript_Variable_Cleanup(&second);
    return succeeded;
}
}   // namespace f4m_1413e1c40

// @f4 0x1413e1d60
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::StubHandler<void,BSFixedString const &,BSScript::Variable,0,BSScript::NativeFunction2<BSScript::Object,void,B   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1d70 {
struct PapyrusVariable;
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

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
    PapyrusVariable(const PapyrusVariable& other)
    {
        rawType = 0;
        type = 0;
        value = 0;
        BSScript_Variable_Assign(this, &other);
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void QNoneValue_2_destroy_noneVar();
extern "C" int atexit_f(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);

typedef void (*NativeFunction1413e1d70)(void* vm, uint32_t stackID, void* object, void* first, PapyrusVariable second);

// src: reasoned name (unpacks the object, calls the native function pointer with an argument and a variable, then resets the result to none)
bool CallNativeFunction_1413e1d70(void* stack, NativeFunction1413e1d70 function, void* first, PapyrusVariable second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }
    {
        PapyrusVariable none;
        BSScript_Variable_Assign(&none, &DAT_145a69250);
        uint64_t swapped = result->rawType;
        result->rawType = none.rawType;
        none.rawType = swapped;
        swapped = none.value;
        none.value = result->value;
        result->value = swapped;
        BSScript_Variable_Cleanup(&none);
    }
    BSScript_Variable_Cleanup(&second);
    return succeeded;
}
}   // namespace f4m_1413e1d70

// @f4 0x1413e1e90
// BSScript::NativeFunction1<BSScript::Object,void,unsigned int>::StubHandler<void,unsigned int,0,BSScript::NativeFunction1<BSScript::Object,void,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1ea0 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e1ea0)(void* vm, uint32_t stackID, void* object, uint32_t first);

// src: reasoned name (unpacks the object, calls the native function pointer with 1 more argument, then resets the result to none)
bool CallNativeFunction_1413e1ea0(void* stack, NativeFunction1413e1ea0 function, uint32_t first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e1ea0

// @f4 0x1413e1f70
// BSScript::NativeFunction2<BSScript::Object,void,float,unsigned int>::StubHandler<void,float,unsigned int,0,BSScript::NativeFunction2<BSScript::Object,void,float,unsigned int>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e1f80 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e1f80)(void* vm, uint32_t stackID, void* object, float first, uint32_t second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction_1413e1f80(void* stack, NativeFunction1413e1f80 function, float first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e1f80

// @f4 0x1413e2060
// BSScript::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>::StubHandler<void,Actor *,TESObjectREFR *,0,BSScript::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>::DummyStru   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2070 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool NativeFunction2_StubHandler_CallStub(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2070

// @f4 0x1413e2150
// BSScript::NativeFunction1<BSScript::Object,void,BSScript::Object *>::StubHandler<void,BSScript::Object *,0,BSScript::NativeFunction1<BSScript::Object,void,BSScript::Object *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2160 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2160)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e2160(void* stack, NativeFunction1413e2160 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e2160

// @f4 0x1413e2230
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSFixedString const &>::StubHandler<void,BSScript::Object *,BSFixedString const &,0,BSScript::NativeFunction2<BSScript::Object,void,B   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2240 {
struct VirtualMachine;
struct VMObject;
struct VMValue;

// The type of a script variable; the low 32 bits hold the raw type code.
struct VMTypeInfo
{
    union
    {
        uint64_t rawType;
        uint32_t typeCode;
    };

    VMTypeInfo() : rawType(0) { typeCode = 0; }
};

struct VMVariable;

void BSScript_Variable_Assign(VMVariable* variable, const VMVariable* source) throw();
void BSScript_Variable_Cleanup(VMVariable* variable) throw();

// A script variable: its type and value.
struct VMVariable
{
    VMTypeInfo type;
    uint64_t value;

    VMVariable() : value(0) {}
    ~VMVariable() { BSScript_Variable_Cleanup(this); }
    VMVariable& operator=(const VMVariable& source)
    {
        BSScript_Variable_Assign(this, &source);
        return *this;
    }

    void Swap(VMVariable& other)
    {
        VMTypeInfo otherType = other.type;
        other.type = type;
        type = otherType;
        uint64_t otherValue = other.value;
        other.value = value;
        value = otherValue;
    }
};

extern uint32_t DAT_145a69260;
extern VMVariable DAT_145a69250;
int atexit_f(void (*function)());
void QNoneValue_2_destroy_noneVar_2();

VMObject** BSScript_Variable_AsObjectReference(VMValue* value);

typedef void (*NativeCallback)(void* baseValue, uint32_t argument, VMObject* object, VirtualMachine* vm, uint64_t stackID);

// Calls a native callback that returns nothing on the bound object; the script result is set to none.
bool NativeFunction2_StubHandler_CallStub_2(VMValue* self, NativeCallback callback, VirtualMachine* vm, uint64_t stackID, void* baseValue,
                   uint32_t argument, VMVariable* result)
{
    bool called = true;
    VMObject* object = *BSScript_Variable_AsObjectReference(self);
    if (object)
        callback(baseValue, argument, object, vm, stackID);
    else
        called = false;

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) VMVariable();
        atexit_f(QNoneValue_2_destroy_noneVar_2);
    }
    VMVariable none;
    none = DAT_145a69250;
    result->Swap(none);
    return called;
}
}   // namespace f4m_1413e2240

// @f4 0x1413e2320
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSScript::Object *>::StubHandler<void,BSScript::Object *,BSScript::Object *,0,BSScript::NativeFunction2<BSScript::Object,void,BSScrip   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2330 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub_3: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool NativeFunction2_StubHandler_CallStub_3(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2330

// @f4 0x1413e2410
// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::StubHandler<void,BSScript::Object *,BSScript::Object *,float,0,BSScript::NativeFunction3<BSScript::Object,   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2420 {
// src: PDB 1.10.155
namespace BSScript {
    class IVirtualMachine;
    class Object;
    namespace Internal { class VirtualMachine; }
    union TypeData {
        void *pComplexTypeInfo;
        unsigned int eRawType;
    };
    struct TypeInfo {
        TypeData uData;
    };
    struct Variable {
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
    struct ObjectRefHolder {
        Object *pPtr;
    };
}

extern "C" {
    extern unsigned __int64 DAT_145a69250; // QNoneValue.VarType.uData.pComplexTypeInfo
    extern unsigned __int64 DAT_145a69258; // QNoneValue.uiValue
    extern unsigned int DAT_145a69260;     // QNoneValue init guard

    // BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
    BSScript::ObjectRefHolder * __fastcall BSScript_Variable_AsObjectReference(BSScript::Variable *arSelf);
    // BSScript::Variable::Cleanup  // src: PDB 1.10.155
    void __fastcall BSScript_Variable_Cleanup(BSScript::Variable *a_this);
    // BSScript::Variable::Assign  // src: PDB 1.10.155
    void __fastcall BSScript_Variable_Assign(BSScript::Variable *a_this, BSScript::Variable *a_rhs);
    // atexit destructor thunk  // src: PDB 1.10.155
    void __cdecl QNoneValue_2_destroy_noneVar(void);
    // atexit  // src: PDB 1.10.155
    int __cdecl atexit_f(void (__cdecl *)(void));
}

// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::StubHandler<void,BSScript::Object *,BSScript::Object *,float,0,BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::DummyStruct>::CallStub  // src: PDB 1.10.155
bool __fastcall NativeFunction3_StubHandler_CallStub(
    BSScript::Variable *arSelf,
    void (__fastcall *apStub)(BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float),
    BSScript::Object *p1,
    BSScript::Object *p2,
    float p3,
    BSScript::Internal::VirtualMachine *apVM,
    unsigned int auiStackID,
    BSScript::Variable *arRetValue)
{
    bool result = true;
    BSScript::Object *pPtr = BSScript_Variable_AsObjectReference(arSelf)->pPtr;
    if (pPtr) {
        apStub(apVM, auiStackID, pPtr, p1, p2, p3);
    } else {
        result = false;
    }

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250 = 0;
        *(unsigned int *)&DAT_145a69250 = 0;
        DAT_145a69258 = 0;
        atexit_f(QNoneValue_2_destroy_noneVar);
    }

    BSScript::Variable tempVar;
    tempVar.VarType.uData.pComplexTypeInfo = 0;
    tempVar.VarType.uData.eRawType = 0;
    tempVar.uiValue = 0;
    BSScript_Variable_Assign(&tempVar, (BSScript::Variable *)&DAT_145a69250);

    std::swap(tempVar.VarType.uData, arRetValue->VarType.uData);
    std::swap(tempVar.uiValue, arRetValue->uiValue);

    BSScript_Variable_Cleanup(&tempVar);
    return result;
}
}   // namespace f4m_1413e2420

// @f4 0x1413e2510
// BSScript::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,TESForm *,int,int,int,int,bool>::StubHandler<void,BSScript::Object *,BSScript::Object *,TESForm *,TESFor   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2520 {
struct Variable_1413e2520 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void** BSScript_Variable_AsObjectReference(const Variable_1413e2520* var);
    extern Variable_1413e2520 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*QNoneValue_2_destroy_noneVar_2)();
    int atexit_f(void (*fn)());
    void BSScript_Variable_Assign(Variable_1413e2520* dst, const Variable_1413e2520* src);
    void BSScript_Variable_Cleanup(Variable_1413e2520* var);
}

static __forceinline void ResetToEmpty_1413e2520(Variable_1413e2520& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        atexit_f(reinterpret_cast<void (*)()>(&QNoneValue_2_destroy_noneVar_2));
    }
    Variable_1413e2520 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &DAT_145a69250);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the 9-arg native member function, and resets outResult to empty.
// src: PC_PDB_2019 0x1413e2520
bool CallStub_1413e2520(
    Variable_1413e2520& self,
    void (*fn)(void*, uint32_t, void*, void*, void*, void*, void*, int32_t, int32_t, int32_t, int32_t, bool),
    void* a1,
    void* a2,
    void* a3,
    void* a4,
    int32_t a5,
    int32_t a6,
    int32_t a7,
    int32_t a8,
    bool a9,
    void* vm,
    uint32_t stackId,
    Variable_1413e2520& outResult)
{
    bool ok = true;
    void* obj = *BSScript_Variable_AsObjectReference(&self);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8, a9);
    } else {
        ok = false;
    }
    ResetToEmpty_1413e2520(outResult);
    return ok;
}
}   // namespace f4m_1413e2520

// @f4 0x1413e2650
// BSScript::NativeFunction4<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,bool>::StubHandler<void,BSScript::Object *,BSScript::Object *,TESForm *,bool,0,BSScript::NativeFunction4   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2660 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2660)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, bool fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1413e2660(void* stack, NativeFunction1413e2660 function, void* first, void* second, void* third, bool fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second, third, fourth);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e2660

// @f4 0x1413e2760
// BSScript::NativeFunction1<BSScript::Object,void,TESForm *>::StubHandler<void,TESForm *,0,BSScript::NativeFunction1<BSScript::Object,void,TESForm *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2770 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2770)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413e2770(void* stack, NativeFunction1413e2770 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e2770

// @f4 0x1413e2840
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,BSFixedString const &>::StubHandler<void,TESObjectREFR *,BSFixedString const &,0,BSScript::NativeFunction2<BSScript::Object,void,TESObje   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2850 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub_4: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool NativeFunction2_StubHandler_CallStub_4(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2850

// @f4 0x1413e2930
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *>::StubHandler<void,TESObjectREFR *,TESObjectREFR *,0,BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TES   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2940 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction2_StubHandler_CallStub_5: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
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

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool NativeFunction2_StubHandler_CallStub_5(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413e2940

// @f4 0x1413e2a20
// BSScript::NativeFunction4<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *,BSFixedString const &,BSFixedString const &>::StubHandler<void,TESObjectREFR *,TESObjectREFR *,BSFixedString const &,BSF   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413e2a30 {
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
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413e2a30)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1413e2a30(void* stack, NativeFunction1413e2a30 function, void* first, void* second, void* third, void* fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second, third, fourth);
    else
        succeeded = false;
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
    return succeeded;
}
}   // namespace f4m_1413e2a30

// @f4 0x1413e30b0
// BSScript::TypeTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::CreateVarFromValue   bsscripttypetraitsobject.inl:204
namespace f4m_1413e30c0 {
extern uint8_t sBaseObjectNameC_f;

// Reference-counted description of a script object type.
struct ObjectType
{
    virtual ~ObjectType();
    long references;
};

inline void ReleaseObjectType(ObjectType* type)
{
    if (type && _InterlockedDecrement(&type->references) == 0)
        delete type;
}

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kObject = 1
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

    ScriptType() : encoding(0) {}
    ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other) { encoding = other.encoding; return *this; }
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
    virtual bool FindObjectType(const void* name, ObjectType*& type);
};

struct TypeInfo
{
    ScriptType type;
    uint64_t extra;
};

ScriptType BSScript_TypeInfo_ctor(ObjectType*& type, bool constant);
void BSScript_Variable_FromObject(TypeInfo* info, const void* source);

TypeInfo* BSScript_TypeTraits_CreateVarFromValue(TypeInfo* out, const void* source, VirtualMachine* machine)
{
    ObjectType* type = 0;
    ScriptType result = machine->FindObjectType(&sBaseObjectNameC_f, type) ? BSScript_TypeInfo_ctor(type, false) : ScriptType(ScriptType::kObject);
    ReleaseObjectType(type);
    out->type = result;
    out->extra = 0;
    BSScript_Variable_FromObject(out, source);
    return out;
}
}   // namespace f4m_1413e30c0

// @f4 0x1413e3150
// BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable> >::ExtractFromVariable   bsscripttypetraitsarray.inl:36
namespace f4m_1413e3160 {
void BSScript_ArrayWrapper_ctor_2(void* apThis);

void* BSScript_TypeTraits_ExtractFromVariable(void* apThis)
{
	BSScript_ArrayWrapper_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1413e3160

// @f4 0x1413e3170
// BSScript::TypeTraits<BSScript::Variable>::ExtractFromVariable   bsscripttypetraits.h:162
namespace f4m_1413e3180 {
void BSScript_Variable_AsVar(void*, void*);

void* BSScript_TypeTraits_ExtractFromVariable_2(void* apArg1, void* apArg2)
{
    BSScript_Variable_AsVar(apArg2, apArg1);
    return apArg1;
}
}   // namespace f4m_1413e3180

// @f4 0x1413e3190
// BSScript::Object::GetBoundToCObject   bsscriptobject.h:395
namespace f4m_1413e31a0 {
char* BSScript_Object_GetHandle(char*);
extern char* BSScript_Object_pHandlePolicy;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BSScript_Object_GetBoundToCObject(char* arg0)
{
    char* value1 = BSScript_Object_pHandlePolicy;
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[6](value1);
    char* result4 = BSScript_Object_GetHandle(arg0);
    bool value5 = result4 != result3;
    return value5;
}
}   // namespace f4m_1413e31a0

// @f4 0x1413e31d0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_47e702b0c5ebec40c409f83a239e76ea> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413e32b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_47e702b0_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_47e702b0_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1413e32b0

// @f4 0x1413e3250
// BSScript::Internal::CachedErrorMessageImpl<<lambda_5e22222e88f89aa437ed888b8d110152> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413e31e0 {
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
extern "C" void BSFixedString_ctor_3(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_op_shift_left(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_op_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_f(void (*func)(void));
extern "C" void QEmptyString_2_destroy_empty_2(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// Internal_CachedErrorMessageImpl_GetErrorMsg_2: GetErrorMsg // src: PDB 1.10.155
void Internal_CachedErrorMessageImpl_GetErrorMsg_2(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        BSFixedString_ctor_3((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_SPrintF(&v6, "\"%s\" is not a valid stat, registration ignored", v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_op_shift_left(&self->sCachedValue, pString);
    }

    BSFixedString_op_assign(arMessage, &self->sCachedValue);
}
}   // namespace f4m_1413e31e0

// @f4 0x1413e3320
// BSScript::Internal::CachedErrorMessageImpl<<lambda_643b44eebb608544b466906c36c22d04> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1413e3330 {
struct FixedString
{
    const void* entry;
};

struct ErrorSource;
struct CachedErrorMessage
{
    const void* dispatch;
    ErrorSource* source;
    FixedString message;
};

extern uint32_t DAT_1458d4178;
extern FixedString DAT_1458d4170;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(FixedString* destination, const char* text);
int atexit_f(void (*cleanup)());
void lambda_643b44ee_op_call(ErrorSource* source, FixedString* message);
FixedString* BSFixedString_op_assign(FixedString* destination, const FixedString* source);

FixedString* Internal_CachedErrorMessageImpl_GetErrorMsg_3(CachedErrorMessage* error, FixedString* result)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty);
    }

    if (error->message.entry == DAT_1458d4170.entry)
        lambda_643b44ee_op_call(error->source, &error->message);
    return BSFixedString_op_assign(result, &error->message);
}
}   // namespace f4m_1413e3330

// @f4 0x1413e3590
// BSScript::NativeFunction0<BSScript::Object,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e35a0 {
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
}   // namespace f4m_1413e35a0

// @f4 0x1413e35a0
// BSScript::NativeFunction0<BSScript::Object,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e35b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35b0

// @f4 0x1413e35b0
// BSScript::NativeFunction1<BSScript::Object,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e35c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e35c0

// @f4 0x1413e35c0
// BSScript::NativeFunction1<BSScript::Object,void,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e35d0 {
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
}   // namespace f4m_1413e35d0

// @f4 0x1413e35d0
// BSScript::NativeFunction1<BSScript::Object,void,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e35e0 {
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
}   // namespace f4m_1413e35e0

// @f4 0x1413e35e0
// BSScript::NativeFunction1<BSScript::Object,void,BSScript::Object *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e35f0 {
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
}   // namespace f4m_1413e35f0

// @f4 0x1413e35f0
// BSScript::NativeFunction1<BSScript::Object,void,TESForm *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3600 {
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
}   // namespace f4m_1413e3600

// @f4 0x1413e3600
// BSScript::NativeFunction1<BSScript::Object,bool,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3610 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_6(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3610

// @f4 0x1413e3610
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3620 {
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
}   // namespace f4m_1413e3620

// @f4 0x1413e3620
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3630 {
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
}   // namespace f4m_1413e3630

// @f4 0x1413e3630
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3640 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3640

// @f4 0x1413e3640
// BSScript::NativeFunction2<BSScript::Object,void,float,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3650 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_4(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3650

// @f4 0x1413e3650
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3660 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_5(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3660

// @f4 0x1413e3660
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSScript::Object *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3670 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_6(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3670

// @f4 0x1413e3670
// BSScript::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3680 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_7(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3680

// @f4 0x1413e3680
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3690 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_8(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3690

// @f4 0x1413e3690
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e36a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_9(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e36a0

// @f4 0x1413e36a0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e36b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_10(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e36b0

// @f4 0x1413e36b0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::Variable>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e36c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_11(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e36c0

// @f4 0x1413e36c0
// BSScript::NativeFunction2<BSScript::Object,bool,BSScript::Object *,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e36d0 {
bool BSScript_NativeFunction2_HasStub_12(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x50) != nullptr;
}
}   // namespace f4m_1413e36d0

// @f4 0x1413e36d0
// BSScript::NativeFunction2<BSScript::Object,bool,TESObjectREFR *,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e36e0 {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_13();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_13()
{
    return handle != 0;
}
}   // namespace f4m_1413e36e0

// @f4 0x1413e36e0
// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e36f0 {
class TESFile {
public:
    bool BSScript_NativeFunction3_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction3_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413e36f0

// @f4 0x1413e36f0
// BSScript::NativeFunction4<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3700 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3700

// @f4 0x1413e3700
// BSScript::NativeFunction4<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *,BSFixedString const &,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3710 {
class TESFile {
public:
    bool BSScript_NativeFunction4_HasStub_2();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction4_HasStub_2()
{
    return handle != 0;
}
}   // namespace f4m_1413e3710

// @f4 0x1413e3710
// BSScript::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,TESForm *,int,int,int,int,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413e3720 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction9_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413e3720

// @f4 0x1413e3720
// BSScript::Variable::IsNone   bsscriptvariable.h:80
namespace f4m_1413e3730 {
namespace BSScript
{
class IComplexType;
class Object;
class Struct;
class Array;

class TypeInfo
{
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    RawType GetRawType() const;
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

private:
    union {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class Variable
{
public:
    bool IsNone() const;

private:
    TypeInfo type;
    union {
        void* pointer;
        Object* object;
        Struct* structure;
        Variable* variable;
        Array* array;
    } value;
};

// src: PC_PDB_2019 0x1413e3730
bool Variable::IsNone() const
{
    const TypeInfo::RawType rawType = type.GetRawType();
    return rawType == TypeInfo::kNone ||
           ((type.IsArray() || rawType == TypeInfo::kObject ||
             rawType == TypeInfo::kVar || rawType == TypeInfo::kStruct) && !value.pointer);
}
}
}   // namespace f4m_1413e3730

// @f4 0x1413e37a0
// BSScript::NativeFunction0<BSScript::Object,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e37b0 {
namespace BSScript {
class Object;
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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::Object, void>::Callback callback,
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

template bool NativeFunction0<BSScript::Object, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e37b0

// @f4 0x1413e3800
// BSScript::NativeFunction0<BSScript::Object,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3810 {
namespace BSScript {
class Object;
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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::Object, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_2(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::Object, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e3810

// @f4 0x1413e3860
// BSScript::NativeFunction1<BSScript::Object,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3870 {
struct BSFixedString {
    uint64_t field_00;
};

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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(BSFixedString* name, const char* text);
void atexit_f(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t NativeFunction1_StubHandler_CallStub(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_3(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty);
        }
        name = &DAT_1458d4170;
    }
    return NativeFunction1_StubHandler_CallStub(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413e3870

// @f4 0x1413e3930
// BSScript::NativeFunction1<BSScript::Object,void,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3940 {
struct BSFixedString {
    uint64_t field_00;
};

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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(BSFixedString* name, const char* text);
void atexit_f(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t NativeFunction1_StubHandler_CallStub_2(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_2(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_3(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty);
        }
        name = &DAT_1458d4170;
    }
    return NativeFunction1_StubHandler_CallStub_2(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413e3940

// @f4 0x1413e3a00
// BSScript::NativeFunction1<BSScript::Object,void,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3a10 {
namespace BSScript {

class Object;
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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool NativeFunction1_StubHandler_CallStub_3(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
bool BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    return NativeFunction1_StubHandler_CallStub_3(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413e3a10

// @f4 0x1413e3ab0
// BSScript::NativeFunction1<BSScript::Object,void,BSScript::Object *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3ac0 {
namespace BSScript {

class Object;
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
bool NativeFunction1_StubHandler_CallStub_4(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    return NativeFunction1_StubHandler_CallStub_4(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413e3ac0

// @f4 0x1413e3b50
// BSScript::NativeFunction1<BSScript::Object,void,TESForm *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3b60 {
namespace BSScript {
class Object;
}
class TESForm;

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
TESForm* BSScript_TypeTraits_ExtractFromVariable_3(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_5(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::Object, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_3(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub_5(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::Object, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413e3b60

// @f4 0x1413e3bf0
// BSScript::NativeFunction1<BSScript::Object,bool,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3c00 {
struct BSFixedString {
    uint64_t field_00;
};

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
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(BSFixedString* name, const char* text);
void atexit_f(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t NativeFunction1_StubHandler_CallStub_6(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_3(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_3(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty);
        }
        name = &DAT_1458d4170;
    }
    return NativeFunction1_StubHandler_CallStub_6(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413e3c00

// @f4 0x1413e3cc0
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3cd0 {
struct Context_1413e4970;
struct TextValue_1413e4970;

struct Object_1413e3cd0 {
    uint64_t unk00;                      
};

struct Result_1413e3cd0 {
    uint64_t unk00;                      
    uint32_t value;                      
};

struct Context_1413e3cd0 {
    void* target;                        
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint32_t count;                      
};

struct Source_1413e3cd0 {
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
    void* value;                         
};

struct Global_1413e3cd0 {
    uint64_t unk00;                      
};

extern TextValue_1413e4970 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern uint8_t QEmptyString_2_destroy_empty;
extern "C" uint32_t BSScript_Stack_GetPageForFrame(void*, Context_1413e4970*);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void*, Context_1413e4970*, uint32_t, uint32_t);
extern "C" void* BSScript_Variable_AsStringReference(void*);
uint32_t BSScript_TypeInfo_GetRawType(Result_1413e3cd0* result);
extern "C" void atexit_f(void*);
extern "C" void BSFixedString_ctor_3(TextValue_1413e4970*, const char*);
uint64_t NativeFunction2_StubHandler_CallStub_6(void* arg2, void* value, Object_1413e3cd0* name, uint32_t extra, uint64_t arg3, uint32_t arg4, uint64_t arg5);

uint64_t BSScript_NativeFunction2_MarshallAndDispatch(Source_1413e3cd0* source, void* arg2, uint64_t arg3, uint32_t arg4, uint64_t arg5, Context_1413e3cd0* context)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(context->target, reinterpret_cast<Context_1413e4970*>(context));
    Object_1413e3cd0* name;

    if (context->count > 0) {
        Result_1413e3cd0* result = reinterpret_cast<Result_1413e3cd0*>(BSScript_Stack_GetStackFrameVariable(context->target, reinterpret_cast<Context_1413e4970*>(context), 0, index));
        name = reinterpret_cast<Object_1413e3cd0*>(BSScript_Variable_AsStringReference(result));
    } else {
        name = reinterpret_cast<Object_1413e3cd0*>(&DAT_1458d4170);
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_3(reinterpret_cast<TextValue_1413e4970*>(name), reinterpret_cast<const char*>(&DAT_142c4bb83));
            atexit_f(reinterpret_cast<Global_1413e3cd0*>(&QEmptyString_2_destroy_empty));
        }
    }

    uint32_t extra;
    if (context->count > 1) {
        Result_1413e3cd0* result = reinterpret_cast<Result_1413e3cd0*>(BSScript_Stack_GetStackFrameVariable(context->target, reinterpret_cast<Context_1413e4970*>(context), 1, index));
        if (BSScript_TypeInfo_GetRawType(result) == 3) {
            extra = result->value;
        } else {
            extra = 0;
        }
    } else {
        extra = 0;
    }

    return NativeFunction2_StubHandler_CallStub_6(arg2, source->value, name, extra, arg3, arg4, arg5);
}
}   // namespace f4m_1413e3cd0

// @f4 0x1413e3dd0
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3de0 {
// src: PC_PDB_2019 0x1413e3de0

class BSFixedString
{
public:
    BSFixedString(char const* text);
    ~BSFixedString();

private:
    char const* pData;
};

// Real fixed image locations from the disassembly (pack data_names: DAT_1458d4170 = "BSFixedString empty").
extern "C" BSFixedString DAT_1458d4170;   // the function-local static BSFixedString empty("")
extern "C" unsigned int DAT_1458d4178;    // its lazy-init guard
extern "C" char DAT_142c4bb83[];          // the "" literal
extern "C" void QEmptyString_2_destroy_empty();          // its atexit teardown

namespace BSScript
{

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    union
    {
        void* m_complexType;
        unsigned int m_rawType;
    };

    TypeInfo()
    {
        m_complexType = 0;
        m_rawType = kNone;
    }

    RawType GetRawType() const;
};

class Variable
{
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(Variable const& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    BSFixedString const& AsStringReference() const;

private:
    void Assign(Variable const& arOther);
    void Cleanup();

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class StackFrame;

class Stack
{
public:
    unsigned int GetPageForFrame(StackFrame const* apFrame) const;
    Variable& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class Object;

template <class T>
class ArrayWrapper : public Variable
{
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<ArrayWrapper<Variable> >
{
    static ArrayWrapper<Variable> GetFromStackFrame(StackFrame const& arFrame, unsigned int auiIndex,
                                                    unsigned int auiPage, IVirtualMachine& arVM);
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
}

} // namespace BSScript

typedef void (*ScriptStub)(BSScript::IVirtualMachine*, unsigned int, BSScript::Object*,
                           BSFixedString const&, BSScript::ArrayWrapper<BSScript::Variable>);

namespace BSScript
{

template <class T1, class T2, class T3, class T4>
class NativeFunction2
{
public:
    struct DummyStruct
    {
    };

    template <class Ret, class A1, class A2, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, ScriptStub apStub, A1 a1, A2 a2, Internal::VirtualMachine* apVM,
                             unsigned int auiStackID, Variable& arRetVal);
    };

    unsigned char aucBase[0x50];
    ScriptStub pStub;
};

typedef NativeFunction2<Object, void, BSFixedString const&, ArrayWrapper<Variable> > Function;

} // namespace BSScript

// src: PC_PDB_2019 0x1413e3de0
extern "C" bool BSScript_NativeFunction2_MarshallAndDispatch_2(BSScript::Function const* pThis, BSScript::Variable& arSelf,
                              BSScript::Internal::VirtualMachine& arVM, unsigned int auiStackID,
                              BSScript::Variable& arRetVal, BSScript::StackFrame const& arStackFrame)
{
    using namespace BSScript;

    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    BSFixedString const* p1;
    if (arStackFrame.uiSize > 0)
        p1 = &arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage).AsStringReference();
    else
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
            atexit(&QEmptyString_2_destroy_empty);
        }
        p1 = &DAT_1458d4170;
    }

    ArrayWrapper<Variable> p2 = TypeTraits<ArrayWrapper<Variable> >::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);

    return Function::StubHandler<void, BSFixedString const&, ArrayWrapper<Variable>, 0, Function::DummyStruct>::CallStub(
        arSelf, pThis->pStub, *p1, p2, &arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413e3de0

// @f4 0x1413e40b0
// BSScript::NativeFunction2<BSScript::Object,void,float,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e40c0 {
// src: PC_PDB_2019 0x1413e40c0

namespace BSScript
{
    class StackFrame;
    class Variable;

    class Object
    {
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kString = 1,
            kObject = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;
    };

    class Variable
    {
    public:
        TypeInfo VarType;   // 0x00
        union
        {
            unsigned __int64 uiValue;
            float fValue;
            int iValue;
        };                  // 0x08
    };

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* pFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* pFrame, unsigned int uiIndex, unsigned int uiPage);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;              // 0x00
        StackFrame* pPreviousFrame;   // 0x08
        void* pOwningFunction;        // 0x10
        void* pOwningObjectType;      // 0x18
        unsigned int uiIP;            // 0x20
        Variable kSelf;               // 0x28
        unsigned int uiSize;          // 0x38
        bool bInstructionsValid;      // 0x3c
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    namespace NF_util
    {
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        private:
            unsigned __int64 m_impl[9];
        };
    }

    template <class T, class R, class A1, class I>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    protected:
        void* pStub;    // 0x50

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
                                         Variable& arRetVal, const StackFrame& arStackFrame) const;
    };
}

bool NativeFunction2_StubHandler_CallStub_7(BSScript::Variable* pSelf, void* pStub, float fArg, unsigned int uiArg,
                   BSScript::Internal::VirtualMachine* pVM, unsigned int uiStackID, BSScript::Variable* pRetVal);

template <>
bool BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf, BSScript::Internal::VirtualMachine& arVM, unsigned int auiStackID,
    BSScript::Variable& arRetVal, const BSScript::StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    float fArg;
    if (arStackFrame.uiSize > 0)
    {
        BSScript::Variable& rkVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage);
        const bool bIsFloat = rkVar.VarType.GetRawType() == BSScript::TypeInfo::kFloat;
        const float fValue = bIsFloat ? rkVar.fValue : 0.0f;
        fArg = fValue;
    }
    else
    {
        fArg = 0.0f;
    }

    unsigned int uiArg;
    if (arStackFrame.uiSize > 1)
    {
        BSScript::Variable& rkVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage);
        if (rkVar.VarType.GetRawType() == BSScript::TypeInfo::kInt)
        {
            int iValue = rkVar.iValue;
            if (iValue < 0)
                iValue = 0;
            uiArg = (unsigned int)iValue;
        }
        else
        {
            uiArg = 0;
        }
    }
    else
    {
        uiArg = 0;
    }

    return NativeFunction2_StubHandler_CallStub_7(&arSelf, this->pStub, fArg, uiArg, &arVM, auiStackID, &arRetVal);
}
}   // namespace f4m_1413e40c0

// @f4 0x1413e41c0
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e41d0 {
struct Context_1413e41d0
{
    void* unk00; 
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
};

struct Data_1413e41d0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    uint32_t unk38; 
};

struct Wrapper_1413e41d0
{
    void* unk00; 
};

struct BSFixedString_1413e41d0
{
    void* unk00; 
};

extern "C" {
extern BSFixedString_1413e41d0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83[];
extern char QEmptyString_2_destroy_empty;

uint32_t BSScript_Stack_GetPageForFrame(void* owner, Data_1413e41d0* data);
void* BSScript_Stack_GetStackFrameVariable(void* owner, Data_1413e41d0* data, int slot, uint32_t index);
Wrapper_1413e41d0* BSScript_Variable_AsObjectReference(void* value);
BSFixedString_1413e41d0* BSScript_Variable_AsStringReference(void* value);
void BSFixedString_ctor_3(BSFixedString_1413e41d0* str, const char* text);
void atexit_f(char* target);
int NativeFunction2_StubHandler_CallStub_2(void* a1, void* a2, void* a3, BSFixedString_1413e41d0* a4, void* a5, uint32_t a6, void* a7);
}

int BSScript_NativeFunction2_MarshallAndDispatch_3(Context_1413e41d0* ctx, void* arg2, void* arg3, uint32_t arg4, void* arg5, Data_1413e41d0* data)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(data->unk00, data);

    void* first;
    if (data->unk38 > 0)
        first = BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(data->unk00, data, 0, index))->unk00;
    else
        first = 0;

    BSFixedString_1413e41d0* second;
    if (data->unk38 > 1)
    {
        second = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(data->unk00, data, 1, index));
    }
    else
    {
        second = &DAT_1458d4170;
        uint32_t flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            BSFixedString_ctor_3(second, DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
    }

    return NativeFunction2_StubHandler_CallStub_2(arg2, ctx->unk50, first, second, arg3, arg4, arg5);
}
}   // namespace f4m_1413e41d0

// @f4 0x1413e42d0
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSScript::Object *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e42e0 {
namespace BSScript {

class Object;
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
bool NativeFunction2_StubHandler_CallStub_3(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object*, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : nullptr;
    return NativeFunction2_StubHandler_CallStub_3(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e42e0

// @f4 0x1413e43b0
// BSScript::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e43c0 {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Object;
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
Actor* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, Actor* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, Actor*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    Actor* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_4(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return NativeFunction2_StubHandler_CallStub(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e43c0

// @f4 0x1413e4490
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e44a0 {
struct Container_1413e44a0
{
    uint8_t unk00[0x50]; 
    void* unk50;         
};

struct ProviderState_1413e44a0
{
    void* unk00;         
    uint8_t unk08[0x30]; 
    uint32_t unk38;      
};

struct BSFixedString_1413e44a0
{
    void* unk00; 
};

extern "C" uint32_t DAT_1458d4178;
extern "C" BSFixedString_1413e44a0 DAT_1458d4170;
extern "C" BSFixedString_1413e44a0 QEmptyString_2_destroy_empty;
extern "C" const char DAT_142c4bb83[];

extern "C" uint32_t BSScript_Stack_GetPageForFrame(void* provider, ProviderState_1413e44a0* state);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void* provider, ProviderState_1413e44a0* state, uint32_t mode, uint32_t index);
extern "C" void* BSScript_TypeTraits_ExtractFromVariable_5(void* object, void* value);
extern "C" void* BSScript_Variable_AsStringReference(void* object);
extern "C" void BSFixedString_ctor_3(BSFixedString_1413e44a0* self, const char* text);
extern "C" void atexit_f(BSFixedString_1413e44a0* name);
extern "C" void NativeFunction2_StubHandler_CallStub_4(void* self, void* parent, void* first, void* second, void* value, uint32_t number, uint64_t size);

extern "C" void BSScript_NativeFunction2_MarshallAndDispatch_4(Container_1413e44a0* container, void* self, void* value, uint32_t number, uint64_t size, ProviderState_1413e44a0* state)
{
    const uint32_t count = BSScript_Stack_GetPageForFrame(state->unk00, state);

    void* first;
    if (state->unk38 > 0)
        first = BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(state->unk00, state, 0, count), value);
    else
        first = 0;

    void* second;
    if (state->unk38 > 1)
    {
        second = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(state->unk00, state, 1, count));
    }
    else
    {
        const uint32_t flags = DAT_1458d4178;
        BSFixedString_1413e44a0* defaultName = &DAT_1458d4170;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            BSFixedString_ctor_3(defaultName, DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
        second = defaultName;
    }

    NativeFunction2_StubHandler_CallStub_4(self, container->unk50, first, second, value, number, size);
}
}   // namespace f4m_1413e44a0

// @f4 0x1413e45a0
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e45b0 {
class TESObjectREFR;

namespace BSScript {

class Object;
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
TESObjectREFR* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool NativeFunction2_StubHandler_CallStub_5(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return NativeFunction2_StubHandler_CallStub_5(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e45b0

// @f4 0x1413e4680
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4690 {
struct BSFixedString_1413e4690 {
    const char* text;                 
    uint32_t flags;                   
};

struct Builder_1413e4690 {
    uint64_t unk00;                   
    uint64_t unk08;                   
};

struct Result_1413e4690 {
    union {
        uint64_t all;                 
        struct {
            uint32_t lo;              
            uint32_t hi;              
        } halves;                     
    } unk00;                          
    uint64_t unk08;                   
};

struct Owner_1413e4690 {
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
    void* unk50;                      
};

struct ParseState_1413e4690 {
    void* context;                    
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint32_t count;                   
};

extern "C" {
extern BSFixedString_1413e4690 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty;

void BSFixedString_ctor_3(BSFixedString_1413e4690* str, const char* text);
void atexit_f(void* global);
uint32_t BSScript_Stack_GetPageForFrame(void* context, ParseState_1413e4690* state);
void* BSScript_Stack_GetStackFrameVariable(void* context, ParseState_1413e4690* state, int zero, uint32_t length);
BSFixedString_1413e4690* BSScript_Variable_AsStringReference(void* ptr);
void BSScript_TypeTraits_GetFromStackFrame(Builder_1413e4690* builder, ParseState_1413e4690* state, int flag, uint32_t length, void* context);
void BSScript_Variable_Assign(Result_1413e4690* result, Builder_1413e4690* builder);
bool NativeFunction2_StubHandler_CallStub_8(void* target, void* source, BSFixedString_1413e4690* name, Result_1413e4690* result, void* context, int flags, void* extra);
void BSScript_Variable_Cleanup(Builder_1413e4690* builder);
}

bool BSScript_NativeFunction2_MarshallAndDispatch_5(Owner_1413e4690* owner, void* target, void* context, int flags, void* extra, ParseState_1413e4690* state)
{
    uint32_t length = BSScript_Stack_GetPageForFrame(state->context, state);
    BSFixedString_1413e4690* name;

    if (state->count > 0)
    {
        void* raw = BSScript_Stack_GetStackFrameVariable(state->context, state, 0, length);
        name = BSScript_Variable_AsStringReference(raw);
    }
    else
    {
        name = &DAT_1458d4170;
        uint32_t value = DAT_1458d4178;
        if ((value & 1) == 0)
        {
            DAT_1458d4178 = value | 1;
            BSFixedString_ctor_3(name, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
    }

    Builder_1413e4690 builder;
    BSScript_TypeTraits_GetFromStackFrame(&builder, state, 1, length, context);

    Result_1413e4690 result;
    result.unk00.all = 0;
    result.unk08 = 0;
    result.unk00.halves.lo = 0;
    BSScript_Variable_Assign(&result, &builder);

    bool succeeded = NativeFunction2_StubHandler_CallStub_8(target, owner->unk50, name, &result, context, flags, extra);
    BSScript_Variable_Cleanup(&builder);
    return succeeded;
}
}   // namespace f4m_1413e4690

// @f4 0x1413e4960
// BSScript::NativeFunction2<BSScript::Object,bool,BSScript::Object *,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4970 {
struct Context_1413e4970
{
    void* unk00;                
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint32_t unk38;             
};

struct Owner_1413e4970
{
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
    void* unk50;                
};

struct TextValue_1413e4970
{
    uint64_t unk00;             
};

extern uint32_t DAT_1458d4178;
extern TextValue_1413e4970 DAT_1458d4170;
extern char DAT_142c4bb83;
extern uint8_t QEmptyString_2_destroy_empty;

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* object, Context_1413e4970* context);
void* BSScript_Stack_GetStackFrameVariable(void* object, Context_1413e4970* context, uint32_t index, uint32_t count);
void** BSScript_Variable_AsObjectReference(void* item);
void* BSScript_Variable_AsStringReference(void* item);
void atexit_f(void* registry);
void BSFixedString_ctor_3(TextValue_1413e4970* text, const char* value);
void NativeFunction2_StubHandler_CallStub_9(void* receiver, void* field, void* first, void* second, void* payload, uint32_t flags, void* reserved);
}

void BSScript_NativeFunction2_MarshallAndDispatch_6(Owner_1413e4970* owner, void* receiver, void* payload, uint32_t flags, void* reserved, Context_1413e4970* context)
{
    uint32_t count = BSScript_Stack_GetPageForFrame(context->unk00, context);

    void* first;
    if (context->unk38 > 0)
    {
        void* item = BSScript_Stack_GetStackFrameVariable(context->unk00, context, 0, count);
        first = *BSScript_Variable_AsObjectReference(item);
    }
    else
    {
        first = 0;
    }

    void* second;
    if (context->unk38 > 1)
    {
        void* item = BSScript_Stack_GetStackFrameVariable(context->unk00, context, 1, count);
        second = BSScript_Variable_AsStringReference(item);
    }
    else
    {
        second = &DAT_1458d4170;
        uint32_t state = DAT_1458d4178;
        if ((state & 1) == 0)
        {
            DAT_1458d4178 = state | 1;
            BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
    }

    NativeFunction2_StubHandler_CallStub_9(receiver, owner->unk50, first, second, payload, flags, reserved);
}
}   // namespace f4m_1413e4970

// @f4 0x1413e4a70
// BSScript::NativeFunction2<BSScript::Object,bool,TESObjectREFR *,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4a80 {
struct BSFixedString_1413e4a80 { const char* data; };

struct Variable_1413e4a80 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413e4a80 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413e4a80 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413e4a80& self,
        void* vm,
        uint32_t stackId,
        Variable_1413e4a80& outResult,
        const StackFrame_1413e4a80& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame_1413e4a80* frame);
const Variable_1413e4a80* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame_1413e4a80* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413e4a80 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*QEmptyString_2_destroy_empty)();
const BSFixedString_1413e4a80* BSScript_Variable_AsStringReference(const Variable_1413e4a80* var);
void BSFixedString_ctor_3(BSFixedString_1413e4a80* dst, const char* src);
int atexit_f(void (*fn)());
void* BSScript_TypeTraits_ExtractFromVariable_5(const Variable_1413e4a80* var, void* vm);
bool NativeFunction2_StubHandler_CallStub_10(Variable_1413e4a80* self, void* callback, void* a0, const BSFixedString_1413e4a80* a1, void* vm, uint32_t stackId, Variable_1413e4a80* outResult);
}

static inline const BSFixedString_1413e4a80* UnpackString_1413e4a80(const StackFrame_1413e4a80& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(reinterpret_cast<void (*)()>(&QEmptyString_2_destroy_empty));
    }
    return &DAT_1458d4170;
}

static inline void* UnpackObj_FUN_14139fdd0_1413e4a80(const StackFrame_1413e4a80& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413e4a80
bool NativeFunction_1413e4a80::MarshallAndDispatch(
    Variable_1413e4a80& self,
    void* vm,
    uint32_t stackId,
    Variable_1413e4a80& outResult,
    const StackFrame_1413e4a80& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    void* a0 = UnpackObj_FUN_14139fdd0_1413e4a80(frame, 0, baseIdx, vm);
    const BSFixedString_1413e4a80* a1 = UnpackString_1413e4a80(frame, 1, baseIdx);
    return NativeFunction2_StubHandler_CallStub_10(&self, this->callback, a0, a1, vm, stackId, &outResult);
}
}   // namespace f4m_1413e4a80

// @f4 0x1413e4b80
// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4b90 {
namespace BSScript {

class Object;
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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool NativeFunction3_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, float arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object*, BSScript::Object*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : nullptr;
    float arg3 = 2 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : 0.0f;
    return NativeFunction3_StubHandler_CallStub(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413e4b90

// @f4 0x1413e4c90
// BSScript::NativeFunction4<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4ca0 {
class TESForm;

namespace BSScript {

class Object;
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
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool NativeFunction4_StubHandler_CallStub(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, TESForm* arg3, bool arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 {
public:
    virtual ~NativeFunction4() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object*, BSScript::Object*, TESForm*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : nullptr;
    TESForm* arg3 = 2 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_3(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page), vm) : nullptr;
    bool arg4 = 3 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 3, page)) : false;
    return NativeFunction4_StubHandler_CallStub(baseValue, callback, arg1, arg2, arg3, arg4, vm, stackID, result);
}
}   // namespace f4m_1413e4ca0

// @f4 0x1413e4de0
// BSScript::NativeFunction4<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *,BSFixedString const &,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4df0 {
struct BSFixedString_1413e4df0 { const char* data; };

struct Variable_1413e4df0 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413e4df0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413e4df0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413e4df0& self,
        void* vm,
        uint32_t stackId,
        Variable_1413e4df0& outResult,
        const StackFrame_1413e4df0& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame_1413e4df0* frame);
const Variable_1413e4df0* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame_1413e4df0* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413e4df0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*QEmptyString_2_destroy_empty)();
const BSFixedString_1413e4df0* BSScript_Variable_AsStringReference(const Variable_1413e4df0* var);
void BSFixedString_ctor_3(BSFixedString_1413e4df0* dst, const char* src);
int atexit_f(void (*fn)());
void* BSScript_TypeTraits_ExtractFromVariable_5(const Variable_1413e4df0* var, void* vm);
bool NativeFunction4_StubHandler_CallStub_2(Variable_1413e4df0* self, void* callback, void* a0, void* a1, const BSFixedString_1413e4df0* a2, const BSFixedString_1413e4df0* a3, void* vm, uint32_t stackId, Variable_1413e4df0* outResult);
}

static inline const BSFixedString_1413e4df0* UnpackString_1413e4df0(const StackFrame_1413e4df0& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(reinterpret_cast<void (*)()>(&QEmptyString_2_destroy_empty));
    }
    return &DAT_1458d4170;
}

static inline void* UnpackObj_FUN_14139fdd0_1413e4df0(const StackFrame_1413e4df0& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_ExtractFromVariable_5(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413e4df0
bool NativeFunction_1413e4df0::MarshallAndDispatch(
    Variable_1413e4df0& self,
    void* vm,
    uint32_t stackId,
    Variable_1413e4df0& outResult,
    const StackFrame_1413e4df0& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    void* a0 = UnpackObj_FUN_14139fdd0_1413e4df0(frame, 0, baseIdx, vm);
    void* a1 = UnpackObj_FUN_14139fdd0_1413e4df0(frame, 1, baseIdx, vm);
    const BSFixedString_1413e4df0* a2 = UnpackString_1413e4df0(frame, 2, baseIdx);
    const BSFixedString_1413e4df0* a3 = UnpackString_1413e4df0(frame, 3, baseIdx);
    return NativeFunction4_StubHandler_CallStub_2(&self, this->callback, a0, a1, a2, a3, vm, stackId, &outResult);
}
}   // namespace f4m_1413e4df0

// @f4 0x1413e4f80
// BSScript::NativeFunction9<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,TESForm *,int,int,int,int,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e4f90 {
class TESForm;
namespace BSScript {
class Object;
}
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    int integer;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
using BSScript::Object;
typedef BSScript::NativeFunction9<Object, void, Object *, Object *, TESForm *,
                                  TESForm *, int, int, int, int, bool>
    DispatchFunction;
extern Object *const &BSScript_Variable_AsObjectReference(const Variable *);
extern TESForm *BSScript_TypeTraits_ExtractFromVariable_3(const Variable *, IVirtualMachine &);
extern bool NativeFunction9_StubHandler_CallStub(Variable &, DispatchFunction::Callback, Object *,
                          Object *, TESForm *, TESForm *, int, int, int, int,
                          bool, IVirtualMachine &, unsigned, Variable &);

static inline Object *extractObject(Variable *arg) {
  return BSScript_Variable_AsObjectReference(arg);
}
static inline Object *readObject(const StackFrame &frame, unsigned index,
                                 unsigned page) {
  if (index < frame.size)
    return extractObject(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return 0;
}
static inline TESForm *extractForm(Variable *arg, IVirtualMachine &vm) {
  return BSScript_TypeTraits_ExtractFromVariable_3(arg, vm);
}
static inline TESForm *readForm(const StackFrame &frame, unsigned index,
                                unsigned page, IVirtualMachine &vm) {
  if (index < frame.size)
    return extractForm(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page), vm);
  return 0;
}
static inline int extractInteger(Variable *arg) {
  if (BSScript_TypeInfo_GetRawType(arg) == 3)
    return arg->value.integer;
  return 0;
}
static inline int readInteger(const StackFrame &frame, unsigned index,
                              unsigned page) {
  if (index < frame.size)
    return extractInteger(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return 0;
}
static inline bool extractBoolean(Variable *arg) {
  if (BSScript_TypeInfo_GetRawType(arg) == 5)
    return arg->value.raw != 0;
  return false;
}
static inline bool readBoolean(const StackFrame &frame, unsigned index,
                               unsigned page) {
  if (index < frame.size)
    return extractBoolean(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return false;
}
// src: RTTI, native dispatch slot 22 of the Object specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
  Object *first = readObject(frame, 0, page);
  Object *second = readObject(frame, 1, page);
  TESForm *third = readForm(frame, 2, page, vm);
  TESForm *fourth = readForm(frame, 3, page, vm);
  int fifth = readInteger(frame, 4, page);
  int sixth = readInteger(frame, 5, page);
  int seventh = readInteger(frame, 6, page);
  int eighth = readInteger(frame, 7, page);
  bool ninth = readBoolean(frame, 8, page);
  return NativeFunction9_StubHandler_CallStub(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace f4m_1413e4f90

// @f4 0x1413e5350
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e5360 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2f68;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0b964dbed50845a5b080c9e8b152e95b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0b964dbe_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2f68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e5360

// @f4 0x1413e53d0
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e53e0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2fa8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6b0764d404d008b173edce8b25a702d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_6b0764d4_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2fa8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e53e0

// @f4 0x1413e5450
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e5460 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0b964dbe...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda0b964dbeFuncImpl
{
    virtual Lambda0b964dbeFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0b964dbeFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0b964dbeFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0b964dbeFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413e5460

// @f4 0x1413e54b0
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e54c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6b0764d4...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda6b0764d4FuncImpl
{
    virtual Lambda6b0764d4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6b0764d4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6b0764d4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6b0764d4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413e54c0

// @f4 0x1413e5510
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e5520 {
void BSScript_ArrayWrapper_GetArrayCopy(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t std_Func_impl_Do_call(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>((p0 + 0x8));
    BSScript_ArrayWrapper_GetArrayCopy(v2, p1, v1);
    return 1;
}
}   // namespace f4m_1413e5520

// @f4 0x1413e5530
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e5540 {
void BSScript_ArrayWrapper_GetArrayCopy(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t std_Func_impl_Do_call_2(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>((p0 + 0x8));
    BSScript_ArrayWrapper_GetArrayCopy(v2, p1, v1);
    return 1;
}
}   // namespace f4m_1413e5540

// @f4 0x1413e5590
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e55a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413e55a0

// @f4 0x1413e55a0
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e55b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413e55b0

// @f4 0x1413e55b0
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e55c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2f68;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0b964dbed50845a5b080c9e8b152e95b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0b964dbe_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2f68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e55c0

// @f4 0x1413e5630
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e5640 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142da2fa8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6b0764d404d008b173edce8b25a702d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_6b0764d4_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142da2fa8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413e5640

// @f4 0x1413e56b0
// std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e56c0 {
// src: reasoned name

extern unsigned char DAT_14381ab90[];

void* std_Func_impl_Target_type()
{
    return DAT_14381ab90;
}
}   // namespace f4m_1413e56c0

// @f4 0x1413e56c0
// std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413e56d0 {
// src: reasoned name

extern unsigned char DAT_14381abd0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_14381abd0;
}
}   // namespace f4m_1413e56d0

// @f4 0x1413e56d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413e56e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413e56e0

// @f4 0x1413e5720
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413e5730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413e5730

// @f4 0x1413e5770
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2e181db9a4c022a1b83804463601a25a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413e5780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413e5780

// @f4 0x1413e57c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_d1a86c75517553f2618b0478f415587b>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_1413e57d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_1413e57d0

// @f4 0x142ad9670
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad9680 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad9680

// @f4 0x142ad9690
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad96a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad96a0

// @f4 0x142ad96b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad96c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad96c0

// @f4 0x142ad96c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad96d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Initializes the reciprocal of the global scale at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad96d0

// @f4 0x142ad96e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad96f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad96f0

// @f4 0x142ad9700
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad9710 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad9710

// @f4 0x142ad9720
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad9730 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad9730

// @f4 0x142ad9740
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad9750 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad9750

// @f4 0x142ad9770
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad9780 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad9780

// @f4 0x142ad97a0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad97b0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_3(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad97b0

// @f4 0x142ad97d0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad97e0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad97e0

// @f4 0x142ad9800
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad9810 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad9810

// @f4 0x142ad9830
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad9840 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor_3(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor_3(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad9840

// @f4 0x142ad9860
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad9870 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_145ade7c4;
extern "C" float DAT_145ade7c8;

// src: reasoned name - copies the source float into the three component globals.
void CopyFloatToComponents()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_145ade7c4 = v;
    DAT_145ade7c8 = v;
}
}   // namespace f4m_142ad9870

// @f4 0x142ad9890
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad98a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade7b4;
extern float DAT_145ade7b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade7b4 = fHk2BSScaleSC;
	DAT_145ade7b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad98a0

// @f4 0x142bf9940
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf9950 {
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
void DestroyNiPtrArray_142bf9950() {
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
}   // namespace f4m_142bf9950

// @f4 0x142bf99d0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf99e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf99e0

// @f4 0x142bf99e0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf99f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf99f0

// @f4 0x142bf99f0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf9a00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf9a00

// @f4 0x142bf9a00
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf9a10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf9a10

// @f4 0x142bf9a10
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf9a20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf9a20

// @f4 0x142bf9a20
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf9a30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf9a30
