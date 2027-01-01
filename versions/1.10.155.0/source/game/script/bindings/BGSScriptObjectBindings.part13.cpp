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
