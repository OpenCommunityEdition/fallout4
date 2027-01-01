#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include <intrin.h>

// @f4 0x1413b8520
// GameScript::`anonymous namespace'::mem_Terminal_ShowOnPipboy   bgsbgsterminalbindings.cpp:28
namespace f4m_1413b8530 {
extern void* DAT_1459d9dd0;
void PipboyManager_PlayPipboyOpenTerminalAnim(void*, void*, void*);

void GameScript_mem_Terminal_ShowOnPipboy(void* apArg1, void* apArg2, void* apArg3)
{
    PipboyManager_PlayPipboyOpenTerminalAnim(DAT_1459d9dd0, apArg3, apArg3);
}
}   // namespace f4m_1413b8530

// @f4 0x1413b8540
// GameScript::BindBGSTerminalTypeToScript   bgsbgsterminalbindings.cpp:38
namespace f4m_1413b8550 {
// src: STRING "Terminal" (the script object type name it passes); reasoned name. It forwards the type id 0x37 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBGSTerminalTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x37, "Terminal");
}
}   // namespace f4m_1413b8550

// @f4 0x1413b86f0
// <lambda_69a3c76d8f1bcdd2c1fc7a9332b3b4fa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413b8700 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_69a3c76d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8700

// @f4 0x1413b8770
// <lambda_d6e678bb8bc8ffd80812ad3a3f18e4f3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413b8780 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d6e678bb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8780

// @f4 0x1413b8870
// <lambda_13efb57716e090dcbc225ae103cd1f73>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413b8880 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_13efb577_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8880

// @f4 0x1413b8990
// <lambda_dd4e0f8afcc50ae62df0d599e09891ba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413b89a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dd4e0f8a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1413b89a0

// @f4 0x1413b89b0
// <lambda_dd4e0f8afcc50ae62df0d599e09891ba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413b89c0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_dd4e0f8a(void* item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_1413b89c0

// @f4 0x1413b89e0
// <lambda_7b7ed15f24e7b077bedb19c7751598c9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413b89f0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_7b7ed15f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1413b89f0

// @f4 0x1413b8a00
// <lambda_7b7ed15f24e7b077bedb19c7751598c9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413b8a10 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force_2(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_7b7ed15f(void* item)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_1413b8a10

// @f4 0x1413b8b20
// <lambda_4afb12c024e71668f7c8a21c5e6defb1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413b8b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_4afb12c0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413b8b30

// @f4 0x1413b8b40
// <lambda_4afb12c024e71668f7c8a21c5e6defb1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413b8b50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_4afb12c0(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413b8b50

// @f4 0x1413b8b90
// BSScript::NativeFunction0<BGSTerminal,void>::NativeFunction0<BGSTerminal,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413b8ba0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9bc58[];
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
	apThis->vptr = DAT_142d9bc58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b8ba0

// @f4 0x1413b8c20
// BSScript::NativeFunction0<BGSTerminal,void>::`scalar deleting destructor'
namespace f4m_1413b8c30 {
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
}   // namespace f4m_1413b8c30

// @f4 0x1413b8c80
// BSScript::NativeFunction0<BGSTerminal,void>::StubHandler<void,0,BSScript::NativeFunction0<BGSTerminal,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413b8c90 {
// BSScript::Variable: 16-byte Papyrus VM value, raw type word at +0 and the
// payload at +8. The destructor is BSScript_Variable_Cleanup (src: modding community,
// F4SE/CommonLibF4 BSScript::Variable).
class Variable
{
public:
    union
    {
        uint64_t m_raw;      // +0: type word plus its padding, exchanged as one unit
        uint32_t m_type;     // +0
    };
    union
    {
        uint64_t m_raw;
        void* m_ptr;
        int32_t m_int;
        float m_float;
        bool m_bool;
    } m_value;               // +8
};

extern Variable DAT_145a69250;       // default value used by this dispatch path
extern unsigned int DAT_145a69260;   // one-shot construction flag for it

extern void* BSScript_TypeTraits_ExtractFromVariable(void* base, void* key);
extern void BSScript_Variable_Assign(Variable* dest, const Variable* src);
extern void BSScript_Variable_Cleanup(Variable* self);
extern void QNoneValue_2_destroy_noneVar();         // exit-time destructor of DAT_145a69250
extern int atexit_f(void (*callback)());

// src: reasoned name (static-function dispatch helper; callback lookup and
// default-result copy, no RTTI provenance)
bool NativeFunction0_StubHandler_CallStub(void* base, void (*callback)(void*, unsigned int, void*), void* key, unsigned int flags, Variable* result)
{
    bool done = true;
    void* found = BSScript_TypeTraits_ExtractFromVariable(base, key);
    if (found)
        callback(key, flags, found);
    else
        done = false;

    if ((DAT_145a69260 & 1) == 0)
    {
        unsigned int guard = DAT_145a69260;
        DAT_145a69250.m_raw = 0;
        DAT_145a69250.m_type = 0;
        DAT_145a69250.m_value.m_raw = 0;
        DAT_145a69260 = guard | 1;
        atexit_f(&QNoneValue_2_destroy_noneVar);
    }

    Variable packed;
    packed.m_raw = 0;
    packed.m_type = 0;
    packed.m_value.m_raw = 0;
    BSScript_Variable_Assign(&packed, &DAT_145a69250);

    std::swap(result->m_raw, packed.m_raw);
    std::swap(packed.m_value.m_raw, result->m_value.m_raw);
    BSScript_Variable_Cleanup(&packed);
    return done;
}
}   // namespace f4m_1413b8c90

// @f4 0x1413b8d60
// BSScript::TypeTraits<BGSTerminal *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413b8d70 {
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
void* BSScript_TypeTraits_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x37u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x37u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b8d70

// @f4 0x1413b8e20
// BSScript::NativeFunction0<BGSTerminal,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b8e30 {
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
}   // namespace f4m_1413b8e30

// @f4 0x1413b8e40
// BSScript::NativeFunction0<BGSTerminal,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b8e50 {
class BGSTerminal;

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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSTerminal, void>::Callback callback,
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

template bool NativeFunction0<BGSTerminal, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b8e50

// @f4 0x1413b8ea0
// BSScript::TypeTraits<BGSTerminal *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413b8eb0 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413b8eb0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b8eb0_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b8eb0(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x37, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b8eb0
