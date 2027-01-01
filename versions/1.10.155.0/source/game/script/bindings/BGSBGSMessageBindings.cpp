#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1413aef00
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413aef10 {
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
}   // namespace f4m_1413aef10

// @f4 0x1413aef20
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413aef30 {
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
}   // namespace f4m_1413aef30

// @f4 0x1413aef60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1413aef70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413aef70

// @f4 0x1413aef70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413aef80 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413aef80

// @f4 0x1413aefc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413aefd0 {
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
}   // namespace f4m_1413aefd0

// @f4 0x1413af010
// <lambda_b36daa5ab0427a11ae14bbfa446931f6>::operator()   bgsbasealias.h:166
namespace f4m_1413af020 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_b36daa5a_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413af020

// @f4 0x1413af040
// <lambda_b36daa5ab0427a11ae14bbfa446931f6>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1413af050 {
// BGSBaseAlias vtable; UpdateFromExternalAlias sits at slot 6 (offset 0x30). // src: PDB 1.10.155
struct BGSBaseAlias
{
    virtual void dtor() = 0;
    virtual bool Load(void* file) = 0;
    virtual void InitItem(void* form) = 0;
    virtual void* QType() = 0;
    virtual void* QExternalQuest() = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() = 0; // src: PDB 1.10.155
    virtual void* GetLinkedAlias() = 0;
};

// Lambda helper: refresh a message alias from its external source, then report success.
int lambda_b36daa5a(BGSBaseAlias* apAlias) // src: PDB 1.10.155
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}
}   // namespace f4m_1413af050

// @f4 0x1413af5b0
// GameScript::`anonymous namespace'::mem_Message_ShowAsHelpMessage   bgsbgsmessagebindings.cpp:129
namespace f4m_1413af5c0 {
extern void* DAT_1459da118;

void HelpMessageManager_AddHelpMessage(void* self, void* a2, void* a3, float f4, float f5, int i6, void* p7, int i8);

void GameScript_mem_Message_ShowAsHelpMessage(void* a1, void* a2, void* a3, void* a4, float f5, float f6, int i7, void* p8, int i9)
{
    HelpMessageManager_AddHelpMessage(DAT_1459da118, a3, a4, f5, f6, i7, p8, i9);
}
}   // namespace f4m_1413af5c0

// @f4 0x1413af610
// GameScript::`anonymous namespace'::mem_Message_UnshowAsHelpMessage   bgsbgsmessagebindings.cpp:138
namespace f4m_1413af620 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_1459da118;
void HelpMessageManager_DeactivateHelpMessage(void*, void*, void*);

void GameScript_mem_Message_UnshowAsHelpMessage(void* apArg1, void* apArg2, void* apArg3)
{
    HelpMessageManager_DeactivateHelpMessage(DAT_1459da118, apArg3, apArg3);
}
}   // namespace f4m_1413af620

// @f4 0x1413af630
// GameScript::BindBGSMessageTypeToScript   bgsbgsmessagebindings.cpp:150
namespace f4m_1413af640 {
// GameScript_BindBGSMessageTypeToScript: asks the wrapped interface (slot 7) for entry 0x6C named "Message".

class NamedEntrySource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void* GetEntry(unsigned int a_id, const char* a_name);
};

struct NamedEntrySourceRef
{
    void* GameScript_BindBGSMessageTypeToScript();

    NamedEntrySource* source;
};

void* NamedEntrySourceRef::GameScript_BindBGSMessageTypeToScript()
{
    return source->GetEntry(0x6c, "Message");
}
}   // namespace f4m_1413af640

// @f4 0x1413af650
// GameScript::BindBGSMessageToScript   bgsbgsmessagebindings.cpp:157
namespace f4m_1413af660 {
class BGSMessage;
class BSFixedString;
namespace BSScript { struct StaticFunctionTag; }
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d9a378, DAT_142d9a518, DAT_142d9a5f8, DAT_142d9a6d8;
extern void NF_util_NativeFunctionBase_ctor(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool) throw();

typedef bool (*ShowCallback)(PapyrusVM*, unsigned, BGSMessage*, float, float, float, float, float, float, float, float, float);
typedef void (*HelpCallback)(PapyrusVM*, unsigned, BGSMessage*, const BSFixedString&, float, float, int, const BSFixedString&, int);
extern bool GameScript_latentMem_Message_Show(PapyrusVM*, unsigned, BGSMessage*, float, float, float, float, float, float, float, float, float);
extern void GameScript_mem_Message_ShowAsHelpMessage(PapyrusVM*, unsigned, BGSMessage*, const BSFixedString&, float, float, int, const BSFixedString&, int);
extern void GameScript_mem_Message_UnshowAsHelpMessage(PapyrusVM*, unsigned, BGSMessage*);
extern void f_2_st_Message_ClearHelpMessages_Message_ClearHelpMessages(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*);
extern void f_3_st_Message_ResetHelpMessage_Message_ResetHelpMessage(PapyrusVM*, unsigned, BSScript::StaticFunctionTag*, const BSFixedString&);
extern void BSScript_NativeFunction9_ctor(NativeFunctionBase*, const char*, const char*, ShowCallback, PapyrusVM**) throw();
extern NativeFunctionBase* BSScript_NativeFunction6_ctor(void*, const char*, const char*, HelpCallback, PapyrusVM**) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<const BSFixedString&> { enum { id = 2 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase() {}
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        NF_util_NativeFunctionBase_ctor(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, bool isStatic, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, isStatic, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*, Arg);
    Callback callback;
public:
    NativeFunction1(const char* name, const char* object, Callback cb, bool isStatic, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, isStatic, 1) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
        context.restore();
    }
};
}

struct ShowMessageFunction : NativeFunctionBase {
    ShowCallback callback;
    ShowMessageFunction(PapyrusVM** machine) throw() {
        BSScript_NativeFunction9_ctor(this, "Show", "Message", GameScript_latentMem_Message_Show, machine);
        dispatch = &DAT_142d9a378;
        result = ParameterType(3);
        isLatent = true;
    }
};

void GameScript_BindBGSMessageToScript(PapyrusVM** machine)
{
    using namespace BSScript;
    MemoryContext registration(NativeRegistration);
    const char* object = "Message";
    (*machine)->methods->bindNativeMethod(*machine, new ShowMessageFunction(machine));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(ShowMessageFunction));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction6_ctor(storage, "ShowAsHelpMessage", object, GameScript_mem_Message_ShowAsHelpMessage, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<BGSMessage, void>("UnshowAsHelpMessage", object, GameScript_mem_Message_UnshowAsHelpMessage, false, DAT_142d9a518));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<StaticFunctionTag, void>("ClearHelpMessages", object, f_2_st_Message_ClearHelpMessages_Message_ClearHelpMessages, true, DAT_142d9a5f8));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction1<StaticFunctionTag, void, const BSFixedString&>("ResetHelpMessage", object, f_3_st_Message_ResetHelpMessage_Message_ResetHelpMessage, true, DAT_142d9a6d8));
    registration.restore();
}
}   // namespace f4m_1413af660

// @f4 0x1413af9a0
// `GameScript::BindBGSMessageToScript'::`2'::st_Message_ClearHelpMessages::Message_ClearHelpMessages   bgsbgsmessagebindings.cpp:162
namespace f4m_1413af9b0 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1459da118;
void HelpMessageManager_ClearHelpMessages(void*);

void f_2_st_Message_ClearHelpMessages_Message_ClearHelpMessages()
{
    HelpMessageManager_ClearHelpMessages(DAT_1459da118);
}
}   // namespace f4m_1413af9b0

// @f4 0x1413af9c0
// `GameScript::BindBGSMessageToScript'::`3'::st_Message_ResetHelpMessage::Message_ResetHelpMessage   bgsbgsmessagebindings.cpp:163
namespace f4m_1413af9d0 {
namespace BSScript {
class IVirtualMachine;
struct StaticFunctionTag;
}

class HelpMessageManager
{
public:
    void ResetHelpMessage(const BSFixedString& arEventName);
};
extern HelpMessageManager* DAT_1459da118;   // the help message manager

namespace GameScript {

// src: STRING "ResetHelpMessage" (native function of the script class Message)
void ResetHelpMessage(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, const BSFixedString& arEventName)
{
    DAT_1459da118->ResetHelpMessage(arEventName);
}

}
}   // namespace f4m_1413af9d0

// @f4 0x1413af9f0
// <lambda_74a975195cc473ab5d9487e868911cfa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413afa00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74a97519_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413afa00

// @f4 0x1413afa70
// <lambda_1d8ab95c2b8b25bdd98d24f0848e4b72>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413afa80 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1d8ab95c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413afa80

// @f4 0x1413afb00
// <lambda_29576f704ee455a7163f7a92a8d06711>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413afb10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_29576f70_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413afb10

// @f4 0x1413afb20
// <lambda_29576f704ee455a7163f7a92a8d06711>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413afb30 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_29576f70(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413afb30

// @f4 0x1413afb70
// <lambda_a013341e29aa03318770b2013de46de5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413afb80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1413afb80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1413afb80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1413afb80* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry1413afb80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a013341e_op_call(void* context, Entry1413afb80** item)
{
    EntryManager1413afb80* manager = DAT_1438ccfd0;
    Entry1413afb80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1413afb80

// @f4 0x1413afbc0
// <lambda_a013341e29aa03318770b2013de46de5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413afbd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a013341e(ManagedObject* const& object)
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
}   // namespace f4m_1413afbd0

// @f4 0x1413afc20
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,void>::NativeFunction0<BSScript::StaticFunctionTag,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413afc30 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a5f8[];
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
	apThis->vptr = DAT_142d9a5f8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413afc30

// @f4 0x1413afca0
// BSScript::NativeFunction0<BGSMessage,void>::NativeFunction0<BGSMessage,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413afcb0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a518[];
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

NativeFunction* BSScript_NativeFunction0_ctor_2(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a518;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413afcb0

// @f4 0x1413afd20
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString const &>::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413afd30 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a6d8[];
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

NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a6d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413afd30

// @f4 0x1413afdc0
// BSScript::NativeFunction6<BGSMessage,void,BSFixedString const &,float,float,int,BSFixedString const &,int>::NativeFunction6<BGSMessage,void,BSFixedString const &,float,float,int,BSFixedString const &,   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413afdd0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9a438[];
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

NativeFunction* BSScript_NativeFunction6_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	NF_util_NativeFunctionBase_ctor(apThis, apName, apObject, false, 6);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9a438;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
		kArray[3].kType = TypeInfo(3);
		kArray[4].kType = TypeInfo(2);
		kArray[5].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413afdd0

// @f4 0x1413afee0
// BSScript::NativeFunction9<BGSMessage,bool,float,float,float,float,float,float,float,float,float>::NativeFunction9<BGSMessage,bool,float,float,float,float,float,float,float,float,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413afef0 {
class BGSMessage;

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

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9>
    class NativeFunction9 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9);

        NativeFunction9(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413afef0
    template <>
    NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::NativeFunction9(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 9)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(5);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(4);
        paramType = &params[1].type;
        *paramType = MakeType(4);
        paramType = &params[2].type;
        *paramType = MakeType(4);
        paramType = &params[3].type;
        *paramType = MakeType(4);
        paramType = &params[4].type;
        *paramType = MakeType(4);
        paramType = &params[5].type;
        *paramType = MakeType(4);
        paramType = &params[6].type;
        *paramType = MakeType(4);
        paramType = &params[7].type;
        *paramType = MakeType(4);
        paramType = &params[8].type;
        *paramType = MakeType(4);
    }
}
}   // namespace f4m_1413afef0

// @f4 0x1413b0040
// BSScript::NativeLatentFunction9<BGSMessage,int,float,float,float,float,float,float,float,float,float>::NativeLatentFunction9<BGSMessage,int,float,float,float,float,float,float,float,float,float>   bsscriptnativelatentfunctionimpl.inl:59
namespace f4m_1413b0050 {
extern const void* const DAT_142d9a378; // ??_7?$NativeLatentFunction9@VBGSMessage@@HMMMMMMMMM@BSScript@@6B@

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

// NativeLatentFunction9<BGSMessage, int, ...> (vtable ??_7?$NativeLatentFunction9@VBGSMessage@@HMMMMMMMMM@BSScript@@6B@): a latent native member function of BGSMessage.
class BGSMessageLatentNativeFunction9_1413b0050
{
public:
    typedef void* Callback;

    BGSMessageLatentNativeFunction9_1413b0050(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction9_ctor(BSScript::BGSMessageLatentNativeFunction9_1413b0050* function, const char* name, const char* className,
                   BSScript::BGSMessageLatentNativeFunction9_1413b0050::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction9<BGSMessage, int, ...> vtable); int is script type 3
BGSMessageLatentNativeFunction9_1413b0050::BGSMessageLatentNativeFunction9_1413b0050(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction9_ctor(this, name, className, callback, extra);
    vtable = &DAT_142d9a378;
    extra = TypeInfo(3); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413b0050

// @f4 0x1413b0120
// GameScript::`anonymous namespace'::ScriptMessageBoxCallback::~ScriptMessageBoxCallback
namespace f4m_1413b0130 {
extern char DAT_142c632f8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ScriptMessageBoxCallback_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c632f8;
}
}   // namespace f4m_1413b0130

// @f4 0x1413b0160
// GameScript::`anonymous namespace'::ScriptMessageBoxCallback::operator()   bgsbgsmessagebindings.cpp:37
namespace f4m_1413b0170 {
extern "C" int BSScript_TypeInfo_GetRawType(void* aType);
extern "C" void BSScript_Variable_Cleanup(void* aVar);

union TypeInfo_1413b0170
{
    unsigned __int64 data;
    unsigned int rawType;
};

struct Variable_1413b0170
{
    TypeInfo_1413b0170 type;
    unsigned __int64 value;
};

struct VmSmartPointer_1413b0170
{
    void* pPtr;
};

class ScriptMessageBoxCallback
{
public:
    virtual void operator()(char acButtonPressed);
    unsigned int refCount;
    unsigned int unk0c;
    unsigned int uiStackID;
    unsigned int unk14;
    VmSmartPointer_1413b0170 pVM;
};

// src: PC_PDB_2019 0x1413b0170
void ScriptMessageBoxCallback::operator()(char acButtonPressed)
{
    void* vm = pVM.pPtr;
    TypeInfo_1413b0170 t;
    t.data = 0;
    Variable_1413b0170 var;
    t.rawType = 3;
    var.type = t;
    var.value = 0;

    if (BSScript_TypeInfo_GetRawType(&var.type) == 3)
        var.value = (unsigned int)(int)acButtonPressed;

    void** vtable = *(void***)vm;
    void (__fastcall* callback)(void*, unsigned int, void*) = (void (__fastcall*)(void*, unsigned int, void*))vtable[49];
    callback(vm, uiStackID, &var);
    BSScript_Variable_Cleanup(&var);
}
}   // namespace f4m_1413b0170

// @f4 0x1413b01e0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,void>::`scalar deleting destructor'
namespace f4m_1413b01f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct NativeFunction;
void NF_util_NativeFunctionBase_dtor(NativeFunction* function);

NativeFunction* BSScript_NativeFunction0_scalar_deleting_destructor(NativeFunction* function, uint32_t flags)
{
    NF_util_NativeFunctionBase_dtor(function);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, function, false);
    }
    return function;
}
}   // namespace f4m_1413b01f0

// @f4 0x1413b0240
// BSScript::NativeFunction0<BGSMessage,void>::`scalar deleting destructor'
namespace f4m_1413b0250 {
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
}   // namespace f4m_1413b0250

// @f4 0x1413b02a0
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString const &>::`scalar deleting destructor'
namespace f4m_1413b02b0 {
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
}   // namespace f4m_1413b02b0

// @f4 0x1413b0300
// BSScript::NativeFunction6<BGSMessage,void,BSFixedString const &,float,float,int,BSFixedString const &,int>::`scalar deleting destructor'
namespace f4m_1413b0310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction6_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b0310

// @f4 0x1413b0360
// BSScript::NativeFunction9<BGSMessage,bool,float,float,float,float,float,float,float,float,float>::`scalar deleting destructor'
namespace f4m_1413b0370 {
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
}   // namespace f4m_1413b0370

// @f4 0x1413b03c0
// BSScript::NativeLatentFunction9<BGSMessage,int,float,float,float,float,float,float,float,float,float>::`scalar deleting destructor'
namespace f4m_1413b03d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction9_scalar_deleting_destructor(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b03d0

// @f4 0x1413b0420
// GameScript::`anonymous namespace'::ScriptMessageBoxCallback::`scalar deleting destructor'
namespace f4m_1413b0430 {
// GameScript::ScriptMessageBoxCallback::`scalar deleting destructor'  // src: PDB 1.10.155
// Releases the script VM reference, restores the IMessageBoxCallback
// vftable, and frees the object through the memory manager when asked.

// IMessageBoxCallback vftable  // src: RTTI
extern const unsigned char DAT_142c632f8[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Ref-counted base with the intrusive count at offset 8  // src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    virtual ~BSIntrusiveRefCounted() {}
    long uiRefCount;
};

namespace BSScript {
struct IVirtualMachine : BSIntrusiveRefCounted {};  // src: PDB 1.10.155
}

// BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct BSTSmartPointer_IVirtualMachine
{
    BSScript::IVirtualMachine* pPtr;
};

// GameScript::ScriptMessageBoxCallback  // src: PDB 1.10.155
struct ScriptMessageBoxCallback
{
    const unsigned char* vftable;                 // 0x00
    long uiRefCount;                              // 0x08
    unsigned int pad0C;                           // 0x0c
    unsigned int uiStackID;                       // 0x10
    BSTSmartPointer_IVirtualMachine pVM;          // 0x18
};

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release);

ScriptMessageBoxCallback* GameScript_ScriptMessageBoxCallback_scalar_deleting_destructor(ScriptMessageBoxCallback* self, int flags)
{
    BSScript::IVirtualMachine* pPtr = self->pVM.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
        delete pPtr;

    self->vftable = DAT_142c632f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1413b0430

// @f4 0x1413b04a0
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,void>::StubHandler<void,1,BSScript::NativeFunction0<BSScript::StaticFunctionTag,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413b04b0 {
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

typedef void (*NativeFunction1413b04b0)(void* vm, uint32_t stackID, void* base);

// src: reasoned name (calls the static native function pointer with no base object and no arguments, then resets the result to none)
bool CallNativeFunction_1413b04b0(void* stack, NativeFunction1413b04b0 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    function(vm, stackID, 0);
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
}   // namespace f4m_1413b04b0

// @f4 0x1413b0550
// BSScript::NativeFunction0<BGSMessage,void>::StubHandler<void,0,BSScript::NativeFunction0<BGSMessage,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413b0560 {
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
extern "C" void* BSScript_TypeTraits_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413b0560)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b0560(void* stack, NativeFunction1413b0560 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_ExtractFromVariable(stack, vm);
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
}   // namespace f4m_1413b0560

// @f4 0x1413b0630
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString const &>::StubHandler<void,BSFixedString const &,1,BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString con   bsscriptnativefunctionimpl.inl:130
namespace f4m_1413b0640 {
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
}   // namespace f4m_1413b0640

// @f4 0x1413b06e0
// BSScript::NativeFunction6<BGSMessage,void,BSFixedString const &,float,float,int,BSFixedString const &,int>::StubHandler<void,BSFixedString const &,float,float,int,BSFixedString const &,int,0,BSScript:   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413b06f0 {
struct Variable_1413b06f0 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_ExtractFromVariable(const void* var, void* vm);
    extern Variable_1413b06f0 DAT_145a69250;
    extern uint32_t DAT_145a69260;
    extern void (*QNoneValue_2_destroy_noneVar_2)();
    int atexit_f(void (*fn)());
    void BSScript_Variable_Assign(Variable_1413b06f0* dst, const Variable_1413b06f0* src);
    void BSScript_Variable_Cleanup(Variable_1413b06f0* var);
}

static __forceinline void ResetToEmpty_1413b06f0(Variable_1413b06f0& outResult) {
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.type = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250.type) = 0;
        DAT_145a69250.raw = 0;
        atexit_f(reinterpret_cast<void (*)()>(&QNoneValue_2_destroy_noneVar_2));
    }
    Variable_1413b06f0 temp;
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

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1413b06f0
bool CallStub_1413b06f0(
    Variable_1413b06f0& self,
    void (*fn)(void*, uint32_t, void*, const void*, float, float, int32_t, const void*, int32_t),
    const void* a1,
    float a2,
    float a3,
    int32_t a4,
    const void* a5,
    int32_t a6,
    void* vm,
    uint32_t stackId,
    Variable_1413b06f0& outResult)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_ExtractFromVariable(&self, vm);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6);
    } else {
        ok = false;
    }
    ResetToEmpty_1413b06f0(outResult);
    return ok;
}
}   // namespace f4m_1413b06f0

// @f4 0x1413b0960
// BSScript::TypeTraits<BGSMessage *>::ExtractFromVariable   bsscripttypetraitsobject.inl:318
namespace f4m_1413b0970 {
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
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6cu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6cu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b0970

// @f4 0x1413b0a20
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b0a30 {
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
}   // namespace f4m_1413b0a30

// @f4 0x1413b0a30
// BSScript::NativeFunction0<BGSMessage,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b0a40 {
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
}   // namespace f4m_1413b0a40

// @f4 0x1413b0a40
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString const &>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b0a50 {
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
}   // namespace f4m_1413b0a50

// @f4 0x1413b0a50
// BSScript::NativeFunction6<BGSMessage,void,BSFixedString const &,float,float,int,BSFixedString const &,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b0a60 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction6_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b0a60

// @f4 0x1413b0a60
// BSScript::NativeFunction9<BGSMessage,bool,float,float,float,float,float,float,float,float,float>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413b0a70 {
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
}   // namespace f4m_1413b0a70

// @f4 0x1413b0a70
// BSScript::SelfTraits<BGSMessage>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413b0a80 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413b0a80

// @f4 0x1413b0a80
// BSScript::NativeFunction0<BSScript::StaticFunctionTag,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b0a90 {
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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, void>::Callback callback,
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

template bool NativeFunction0<BSScript::StaticFunctionTag, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b0a90

// @f4 0x1413b0ae0
// BSScript::NativeFunction0<BGSMessage,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b0af0 {
class BGSMessage;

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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSMessage, void>::Callback callback,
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

template bool NativeFunction0<BGSMessage, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b0af0

// @f4 0x1413b0b40
// BSScript::NativeFunction1<BSScript::StaticFunctionTag,void,BSFixedString const &>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b0b50 {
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

void BSFixedString_ctor(BSFixedString* name, const char* text);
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
            BSFixedString_ctor(&DAT_1458d4170, "");
            atexit_f(QEmptyString_2_destroy_empty);
        }
        name = &DAT_1458d4170;
    }
    return NativeFunction1_StubHandler_CallStub(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413b0b50

// @f4 0x1413b0e40
// BSScript::NativeFunction9<BGSMessage,bool,float,float,float,float,float,float,float,float,float>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413b0e50 {
class BGSMessage;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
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
typedef BSScript::NativeFunction9<BGSMessage, bool, float, float, float, float,
                                  float, float, float, float, float>
    DispatchFunction;
extern bool NativeFunction9_StubHandler_CallStub(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);

static inline float readFloat(const Variable *argument) {
  float value;
  if (BSScript_TypeInfo_GetRawType(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the BGSMessage specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
  float first = unpack(frame, 0, page);
  float second = unpack(frame, 1, page);
  float third = unpack(frame, 2, page);
  float fourth = unpack(frame, 3, page);
  float fifth = unpack(frame, 4, page);
  float sixth = unpack(frame, 5, page);
  float seventh = unpack(frame, 6, page);
  float eighth = unpack(frame, 7, page);
  float ninth = unpack(frame, 8, page);
  return NativeFunction9_StubHandler_CallStub(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace f4m_1413b0e50

// @f4 0x1413b1140
// BSScript::TypeTraits<BGSMessage *>::TypeMatches   bsscripttypetraitsobject.inl:299
namespace f4m_1413b1150 {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413b1150_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b1150_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b1150(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x6c, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b1150

// @f4 0x142ad71b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ad71c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ad71c0

// @f4 0x142ad71d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ad71e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ad71e0

// @f4 0x142ad71f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad7200 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad7200

// @f4 0x142ad7200
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad7210 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad7210

// @f4 0x142ad7220
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ad7230 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ad7230

// @f4 0x142ad7240
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ad7250 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ad7250

// @f4 0x142ad7260
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ad7270 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ad7270

// @f4 0x142ad7280
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad7290 {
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
}   // namespace f4m_142ad7290

// @f4 0x142ad72b0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad72c0 {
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
}   // namespace f4m_142ad72c0

// @f4 0x142ad72e0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad72f0 {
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
}   // namespace f4m_142ad72f0

// @f4 0x142ad7310
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad7320 {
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
}   // namespace f4m_142ad7320

// @f4 0x142ad7340
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad7350 {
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
}   // namespace f4m_142ad7350

// @f4 0x142ad7370
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ad7380 {
class BSFixedString;
extern BSFixedString sUserFlagConditional_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void ScriptShared_destroy_sUserFlagConditional();
int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ad7380

// @f4 0x142ad73a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad73b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ade1c4;
extern float DAT_145ade1c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ade1c4 = fBS2HkScaleSC_f;
	DAT_145ade1c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad73b0

// @f4 0x142ad73d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad73e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ade1b4;
extern float DAT_145ade1b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ade1b4 = fHk2BSScaleSC;
	DAT_145ade1b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad73e0

// @f4 0x142bf8ad0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf8ae0 {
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
void DestroyNiPtrArray_142bf8ae0() {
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
}   // namespace f4m_142bf8ae0

// @f4 0x142bf8b60
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf8b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf8b70

// @f4 0x142bf8b70
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf8b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf8b80

// @f4 0x142bf8b80
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf8b90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf8b90

// @f4 0x142bf8b90
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf8ba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf8ba0

// @f4 0x142bf8ba0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf8bb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf8bb0

// @f4 0x142bf8bb0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bf8bc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bf8bc0
