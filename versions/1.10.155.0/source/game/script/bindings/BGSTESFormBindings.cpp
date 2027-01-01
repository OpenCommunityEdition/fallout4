#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1413edcb0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1413edcc0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1413edcc0

// @f4 0x1413edcd0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1413edce0 {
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
}   // namespace f4m_1413edce0

// @f4 0x1413edd10
// GameScript::`anonymous namespace'::HasKeywordsImpl   bgstesformbindings.cpp:29
namespace f4m_1413edd20 {
class BGSKeyword;
class TBO_InstanceData;
class TESObjectREFR;

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    // src: PC_PDB_2019 (TESForm::IsReference, vtable slot 0x190)
    virtual const TESObjectREFR* IsReference() const;
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (TESObjectREFR: IKeywordFormBase base at +0x50)
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();
    void* pad08[9];
};

// src: PC_PDB_2019 (TESObjectREFR: IKeywordFormBase base at +0x50)
class TESObjectREFR : public TESObjectREFRBases, public IKeywordFormBase
{
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> KeywordArena;

// GameScript::`anonymous namespace'::HasKeywordsImpl
// src: PC_PDB_2019 0x1413edd20
bool GameScript_HasKeywordsImpl(const TESForm& aFormToTest, const KeywordArena& aKeywords)
{
    bool bResult = false;
    const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&aFormToTest);
    if (pKeywordForm)
    {
        for (KeywordArena::Iterator iter = aKeywords.begin(), iterEnd = aKeywords.end(); iter != iterEnd; ++iter)
        {
            bResult = pKeywordForm->HasKeyword(*iter, 0);
            if (bResult)
                break;
        }
    }
    else
    {
        const TESObjectREFR* pRef = aFormToTest.IsReference();
        if (pRef)
        {
            for (KeywordArena::Iterator iter = aKeywords.begin(), iterEnd = aKeywords.end(); iter != iterEnd; ++iter)
            {
                bResult = pRef->HasKeyword(*iter, 0);
                if (bResult)
                    break;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1413edd20

// @f4 0x1413edf10
// GameScript::`anonymous namespace'::mem_Form_GetGoldValue   bgstesformbindings.cpp:68
namespace f4m_1413edf20 {
struct Inner_1413edf20 {
    uint8_t unk00[0xe0];
    void* unkE0;
    uint8_t unkE8[0x18];
    void* unk100;
};

struct Source_1413edf20 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual Inner_1413edf20* unk198();
};

void* ExtraDataList_GetInstanceData(void* value);
void TESValueForm_GetFormValue(void* target, void* value);

void GameScript_mem_Form_GetGoldValue(void* unused, void* unused2, Source_1413edf20* source)
{
    void* target = source;
    void* value = 0;
    Inner_1413edf20* inner = source->unk198();
    if (inner != 0) {
        target = inner->unkE0;
        value = ExtraDataList_GetInstanceData(inner->unk100);
    }
    TESValueForm_GetFormValue(target, value);
}
}   // namespace f4m_1413edf20

// @f4 0x1413ee200
// <lambda_29ca3d0ab4f17bf9579d719075dae5c7>::operator()   bgstesformbindings.cpp:120
namespace f4m_1413ee210 {
extern "C" void* BSTObjectArena_Reserve(void* self);

extern "C" void* lambda_29ca3d0a_op_call(void* self, void* unused, void* r8)
{
    if (r8 != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r8) + 0x1A) == 4) {
        void* vtable = *reinterpret_cast<void**>(self);
        void* ptr = BSTObjectArena_Reserve(vtable);
        if (ptr != nullptr) {
            *reinterpret_cast<void**>(ptr) = r8;
            return reinterpret_cast<void*>(1);
        }
    }
    return reinterpret_cast<void*>(1);
}
}   // namespace f4m_1413ee210

// @f4 0x1413ee240
// GameScript::`anonymous namespace'::mem_Form_StartObjectProfiling   bgstesformbindings.cpp:140
namespace f4m_1413ee250 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObjectHandle {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct FormObject {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint16_t field_18;
    uint8_t formType_1a;
};

extern ScriptVirtualMachine* DAT_1458d3308;
extern char DAT_142d8dce0;
extern char DAT_142d93650;

ScriptObjectHandle* GameVM_GetProfiler(ScriptVirtualMachine* machine);
void GameScript_Profiler_RegisterObjectForProfile(ScriptObjectHandle* handle, void* value);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

// Papyrus native: forwards the call to the handler registered for this object's form type.
void GameScript_mem_Form_StartObjectProfiling(ScriptVirtualMachine* machine, uint32_t stackId, FormObject* form)
{
    ScriptObjectHandle* handle = GameVM_GetProfiler(DAT_1458d3308);
    if (handle != 0) {
        void** machineTable = machine->vtable;
        void* target = reinterpret_cast<void* (*)(ScriptVirtualMachine*)>(machineTable[51])(machine);
        void** targetTable = *reinterpret_cast<void***>(target);
        void* value = reinterpret_cast<void* (*)(void*, uint32_t, FormObject*)>(targetTable[7])(
            target, form->formType_1a, form);
        GameScript_Profiler_RegisterObjectForProfile(handle, value);
    } else {
        FixedString name;
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142d93650;
        BSFixedString_ctor(&name);
        void** machineTable = machine->vtable;
        reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(
            machine, &message, stackId, 1);
        BSFixedString_dtor(&name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413ee250

// @f4 0x1413ee310
// GameScript::`anonymous namespace'::mem_Form_StopObjectProfiling   bgstesformbindings.cpp:158
namespace f4m_1413ee320 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObjectHandle {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct FormObject {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint16_t field_18;
    uint8_t formType_1a;
};

extern ScriptVirtualMachine* DAT_1458d3308;
extern char DAT_142d8dce0;
extern char DAT_142d93650;

ScriptObjectHandle* GameVM_GetProfiler(ScriptVirtualMachine* machine);
void GameScript_Profiler_UnregisterObjectForProfile(ScriptObjectHandle* handle, void* value);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

// Papyrus native: forwards the call to the handler registered for this object's form type.
void GameScript_mem_Form_StopObjectProfiling(ScriptVirtualMachine* machine, uint32_t stackId, FormObject* form)
{
    ScriptObjectHandle* handle = GameVM_GetProfiler(DAT_1458d3308);
    if (handle != 0) {
        void** machineTable = machine->vtable;
        void* target = reinterpret_cast<void* (*)(ScriptVirtualMachine*)>(machineTable[51])(machine);
        void** targetTable = *reinterpret_cast<void***>(target);
        void* value = reinterpret_cast<void* (*)(void*, uint32_t, FormObject*)>(targetTable[7])(
            target, form->formType_1a, form);
        GameScript_Profiler_UnregisterObjectForProfile(handle, value);
    } else {
        FixedString name;
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142d93650;
        BSFixedString_ctor(&name);
        void** machineTable = machine->vtable;
        reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(
            machine, &message, stackId, 1);
        BSFixedString_dtor(&name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413ee320

// @f4 0x1413ee3e0
// GameScript::BindTESFormTypeToScript   bgstesformbindings.cpp:176
namespace f4m_1413ee3f0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(unsigned int, void*);
};

extern char DAT_142ca8a1c[];

void GameScript_BindTESFormTypeToScript(Object* apThis)
{
	apThis->p0->V7(0, DAT_142ca8a1c);
}
}   // namespace f4m_1413ee3f0

// @f4 0x1413ee400
// GameScript::BindTESFormToScript   bgstesformbindings.cpp:183
namespace f4m_1413ee410 {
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

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142da4958[];
void f_2_mem_Form_GetFormID_Form_GetFormID();
extern const void* const DAT_142da4a28[];
void GameScript_mem_Form_GetGoldValue();
NativeFunction* BSScript_NativeFunction1_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Form_HasKeyword();
NativeFunction* BSScript_NativeFunction1_ctor_2(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void GameScript_mem_Form_HasKeywordInFormList();
extern const void* const DAT_142da4c98[];
void f_3_mem_Form_PlayerKnows_Form_PlayerKnows();
extern const void* const DAT_142da4d58[];
void GameScript_mem_Form_StartObjectProfiling();
void GameScript_mem_Form_StopObjectProfiling();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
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

void GameScript_BindTESFormToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction0("GetFormID", "Form", false, f_2_mem_Form_GetFormID_Form_GetFormID, DAT_142da4958, ScriptType::kInteger));
    machine->SetCallableFromTasklets("Form", "GetFormID", true);
    machine->BindNativeMethod(NewFunction0("GetGoldValue", "Form", false, GameScript_mem_Form_GetGoldValue, DAT_142da4a28, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor, "HasKeyword", "Form", GameScript_mem_Form_HasKeyword, machine));
    machine->SetCallableFromTasklets("Form", "HasKeyword", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_2, "HasKeywordInFormList", "Form", GameScript_mem_Form_HasKeywordInFormList, machine));
    machine->BindNativeMethod(NewFunction0("PlayerKnows", "Form", false, f_3_mem_Form_PlayerKnows_Form_PlayerKnows, DAT_142da4c98, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("StartObjectProfiling", "Form", false, GameScript_mem_Form_StartObjectProfiling, DAT_142da4d58, ScriptType::kNone));
    machine->SetCallableFromTasklets("Form", "StartObjectProfiling", true);
    machine->BindNativeMethod(NewFunction0("StopObjectProfiling", "Form", false, GameScript_mem_Form_StopObjectProfiling, DAT_142da4d58, ScriptType::kNone));
    machine->SetCallableFromTasklets("Form", "StopObjectProfiling", true);

    context.Leave();
}
}   // namespace f4m_1413ee410

// @f4 0x1413ee8b0
// `GameScript::BindTESFormToScript'::`2'::mem_Form_GetFormID::Form_GetFormID   bgstesformbindings.cpp:185
namespace f4m_1413ee8c0 {
struct Record_1413ee8c0
{
    unsigned char unknown[0x14];
    unsigned value;
};

unsigned f_2_mem_Form_GetFormID_Form_GetFormID_2(void*, void*, const Record_1413ee8c0* self)
{
    return self->value;
}
}   // namespace f4m_1413ee8c0

// @f4 0x1413ee8c0
// `GameScript::BindTESFormToScript'::`3'::mem_Form_PlayerKnows::Form_PlayerKnows   bgstesformbindings.cpp:189
namespace f4m_1413ee8d0 {
struct Object_1413ee8d0;
struct Operations_1413ee8d0
{
    void* preceding[27];
    void (*invoke)(Object_1413ee8d0*);
};
struct Object_1413ee8d0 { Operations_1413ee8d0* operations; };

void f_3_mem_Form_PlayerKnows_Form_PlayerKnows_2(void*, void*, Object_1413ee8d0* self)
{
    self->operations->invoke(self);
}
}   // namespace f4m_1413ee8d0

// @f4 0x1413ee8f0
// <lambda_248a8acfee9ab94b88a48a911d22d70d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413ee900 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_248a8acf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413ee900

// @f4 0x1413ee970
// <lambda_c8254ab0c6201d8f5422b10ed468d7a9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1413ee980 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c8254ab0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413ee980

// @f4 0x1413eea00
// <lambda_6e578224beac7653aa03801347c06bb7>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413eea10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e578224_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413eea10

// @f4 0x1413eea50
// <lambda_6e578224beac7653aa03801347c06bb7>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413eea60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e578224(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413eea60

// @f4 0x1413eead0
// <lambda_4a03e9ba187584a22a4def35365b0d1e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413eeae0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4a03e9ba_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413eeae0

// @f4 0x1413eeaf0
// <lambda_4a03e9ba187584a22a4def35365b0d1e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413eeb00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4a03e9ba(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413eeb00

// @f4 0x1413eeb20
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::Add<BGSKeyword *>   bstobjectarena.h:195
namespace f4m_1413eeb30 {
char* BSTObjectArena_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve();
    if (result1 != 0) {
        *reinterpret_cast<char**>(result1) = arg1;
    }
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value3 = value2 - 1;
    return value3;
}
}   // namespace f4m_1413eeb30

// @f4 0x1413eeb50
// BGSListForm::ForEachIDAndItemInList<<lambda_29ca3d0ab4f17bf9579d719075dae5c7> >   bgslistform.h:130
namespace f4m_1413eeb60 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls_1413eeb60 {
    uint8_t unk00[0x20];
    void** unk20;
    uint8_t unk28[8];
    uint32_t unk30;
    uint8_t unk34[4];
    void* unk38;
};

struct Sub_1413eeb60 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct List_1413eeb60 {
    uint32_t* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    uint32_t unk10;
};

extern "C" void BGSListForm_ForEachIDAndItemInList(Cls_1413eeb60* self, void** out)
{
    uint32_t i = 0;
    if (self->unk30 > 0) {
        do {
            void** arr = self->unk20;
            Sub_1413eeb60* sub = static_cast<Sub_1413eeb60*>(arr[i]);
            if (sub != nullptr && sub->unk1a == 4) {
                void* r = BSTObjectArena_Reserve(*out);
                if (r != nullptr) {
                    *static_cast<void**>(r) = sub;
                }
            }
            ++i;
        } while (i < self->unk30);
    }
    List_1413eeb60* list = static_cast<List_1413eeb60*>(self->unk38);
    if (list != nullptr && list->unk10 > 0) {
        uint32_t j = 0;
        do {
            List_1413eeb60* l = static_cast<List_1413eeb60*>(self->unk38);
            uint32_t id = l->unk00[j];
            Sub_1413eeb60* sub = static_cast<Sub_1413eeb60*>(TESForm_GetFormByNumericID(id));
            if (sub != nullptr && sub->unk1a == 4) {
                void* r = BSTObjectArena_Reserve(*out);
                if (r != nullptr) {
                    *static_cast<void**>(r) = sub;
                }
            }
            ++j;
            list = static_cast<List_1413eeb60*>(self->unk38);
        } while (j < list->unk10);
    }
}
}   // namespace f4m_1413eeb60

// @f4 0x1413eeca0
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1413eecb0 {
struct Node {
    char pad00[8];
    void* link08;
    void* link10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
};

void BSTObjectArenaScrapAllocBase_ctor(Node*);

Node* BSTObjectArena_ctor(Node* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->link08 = nullptr;
    self->link10 = &self->link08;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    return self;
}
}   // namespace f4m_1413eecb0

// @f4 0x1413eece0
// BSScript::NativeFunction0<TESForm,int>::NativeFunction0<TESForm,int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413eecf0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class TESForm;

struct ScopedMemoryContext_1413eecf0
{
    explicit ScopedMemoryContext_1413eecf0(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1413eecf0() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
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

    // src: RTTI (vtable ??_7?$NativeFunction0@VTESForm@@H@BSScript@@6B@)
    template <class Base, class R>
    class NativeFunction0 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction0(const char* name, const char* className, void* function);
        virtual ~NativeFunction0();

        void* callback;              // 0x50
    };
}

// Registers the return type (int ()) under memory context 0x12.
template <>
BSScript::NativeFunction0<TESForm, int>::NativeFunction0(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, false, 0), callback(function)
{
    ScopedMemoryContext_1413eecf0 context(0x12);
    returnType = TypeInfo(3);
}
}   // namespace f4m_1413eecf0

// @f4 0x1413eed60
// BSScript::NativeFunction0<TESForm,unsigned int>::NativeFunction0<TESForm,unsigned int>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413eed70 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4958[];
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
	apThis->vptr = DAT_142da4958;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413eed70

// @f4 0x1413eede0
// BSScript::NativeFunction0<TESForm,void>::NativeFunction0<TESForm,void>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413eedf0 {
extern __declspec(thread) unsigned int etMemContextS;
void NF_util_NativeFunctionBase_ctor(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da4d58[];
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
	apThis->vptr = DAT_142da4d58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413eedf0

// @f4 0x1413eee60
// BSScript::NativeFunction0<TESForm,bool>::NativeFunction0<TESForm,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413eee70 {
extern char DAT_142da4c98;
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
Function* BSScript_NativeFunction0_ctor_3(Function* object, void* first, void* second, void* callback) {
    NF_util_NativeFunctionBase_ctor(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da4c98;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413eee70

// @f4 0x1413ef130
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1413ef140 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1413ef140

// @f4 0x1413ef310
// BSScript::NativeFunction0<TESForm,int>::`scalar deleting destructor'
namespace f4m_1413ef320 {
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
}   // namespace f4m_1413ef320

// @f4 0x1413ef370
// BSScript::NativeFunction0<TESForm,unsigned int>::`scalar deleting destructor'
namespace f4m_1413ef380 {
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
}   // namespace f4m_1413ef380

// @f4 0x1413ef3d0
// BSScript::NativeFunction0<TESForm,void>::`scalar deleting destructor'
namespace f4m_1413ef3e0 {
struct ScriptObject;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void NF_util_NativeFunctionBase_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ScriptObject* BSScript_NativeFunction0_scalar_deleting_destructor_3(ScriptObject* object, uint32_t deletionFlags)
{
    NF_util_NativeFunctionBase_dtor(object);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1413ef3e0

// @f4 0x1413ef430
// BSScript::NativeFunction0<TESForm,bool>::`scalar deleting destructor'
namespace f4m_1413ef440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_destructor_4(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ef440

// @f4 0x1413ef490
// BSScript::NativeFunction1<TESForm,bool,BGSKeyword *>::`scalar deleting destructor'
namespace f4m_1413ef4a0 {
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
}   // namespace f4m_1413ef4a0

// @f4 0x1413ef4f0
// BSScript::NativeFunction1<TESForm,bool,BGSListForm *>::`scalar deleting destructor'
namespace f4m_1413ef500 {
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
}   // namespace f4m_1413ef500

// @f4 0x1413ef550
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:185
namespace f4m_1413ef560 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1413ef560

// @f4 0x1413ef580
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1413ef590 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1413ef590

// @f4 0x1413ef770
// BSScript::NativeFunction0<TESForm,void>::StubHandler<void,0,BSScript::NativeFunction0<TESForm,void>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:112
namespace f4m_1413ef780 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// NativeFunction0_StubHandler_CallStub: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* BSScript_TypeTraits_ExtractFromVariable(ItemSource* source, void* context);

bool NativeFunction0_StubHandler_CallStub(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413ef780

// @f4 0x1413ef850
// BSScript::NativeFunction0<TESForm,bool>::StubHandler<bool,0,BSScript::NativeFunction0<TESForm,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413ef860 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ef860
{
	TypeInfo_1413ef860() {}
	explicit TypeInfo_1413ef860(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ef860
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ef860(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413ef860(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ef860() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ef860& operator=(Variable_1413ef860&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413ef860 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool NativeFunction0_StubHandler_CallStub_2(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413ef860& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ef860 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ef860

// @f4 0x1413ef910
// BSScript::NativeFunction1<TESForm,bool,BGSKeyword *>::StubHandler<bool,BGSKeyword *,0,BSScript::NativeFunction1<TESForm,bool,BGSKeyword *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413ef920 {
// The object the native function is bound to.
struct Self_1413ef920;
// The native function's one argument; only passed on by reference here.
struct Param_1413ef920;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413ef920;
struct VirtualMachine_1413ef920;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ef920
{
	TypeInfo_1413ef920() {}
	explicit TypeInfo_1413ef920(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ef920
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ef920(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413ef920(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ef920() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ef920& operator=(Variable_1413ef920&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413ef920 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub(Variable_1413ef920& arSelf,
	bool (*apStub)(IVirtualMachine_1413ef920*, unsigned int, Self_1413ef920*, const Param_1413ef920&), const Param_1413ef920& p1,
	VirtualMachine_1413ef920* apVM, unsigned int auiStackID, Variable_1413ef920& arRetValue)
{
	Self_1413ef920* pSelf = reinterpret_cast<Self_1413ef920*>(BSScript_TypeTraits_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ef920 kResult(apStub(reinterpret_cast<IVirtualMachine_1413ef920*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ef920

// @f4 0x1413ef9e0
// BSScript::NativeFunction1<TESForm,bool,BGSListForm *>::StubHandler<bool,BGSListForm *,0,BSScript::NativeFunction1<TESForm,bool,BGSListForm *>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413ef9f0 {
// The object the native function is bound to.
struct Self_1413ef9f0;
// The native function's one argument; only passed on by reference here.
struct Param_1413ef9f0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413ef9f0;
struct VirtualMachine_1413ef9f0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ef9f0
{
	TypeInfo_1413ef9f0() {}
	explicit TypeInfo_1413ef9f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413ef9f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413ef9f0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413ef9f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413ef9f0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413ef9f0& operator=(Variable_1413ef9f0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413ef9f0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool NativeFunction1_StubHandler_CallStub_2(Variable_1413ef9f0& arSelf,
	bool (*apStub)(IVirtualMachine_1413ef9f0*, unsigned int, Self_1413ef9f0*, const Param_1413ef9f0&), const Param_1413ef9f0& p1,
	VirtualMachine_1413ef9f0* apVM, unsigned int auiStackID, Variable_1413ef9f0& arRetValue)
{
	Self_1413ef9f0* pSelf = reinterpret_cast<Self_1413ef9f0*>(BSScript_TypeTraits_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413ef9f0 kResult(apStub(reinterpret_cast<IVirtualMachine_1413ef9f0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413ef9f0

// @f4 0x1413efab0
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1413efac0 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1413efac0

// @f4 0x1413efc00
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_1413efc10 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1413efc10

// @f4 0x1413efcd0
// BSScript::NativeFunction0<TESForm,int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413efce0 {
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
}   // namespace f4m_1413efce0

// @f4 0x1413efce0
// BSScript::NativeFunction0<TESForm,unsigned int>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413efcf0 {
class TESFile {
public:
    bool BSScript_NativeFunction0_HasStub_2();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_HasStub_2()
{
    return handle != 0;
}
}   // namespace f4m_1413efcf0

// @f4 0x1413efcf0
// BSScript::NativeFunction0<TESForm,void>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413efd00 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_3(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413efd00

// @f4 0x1413efd00
// BSScript::NativeFunction0<TESForm,bool>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413efd10 {
class TESFile {
public:
    bool BSScript_NativeFunction0_HasStub_4();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction0_HasStub_4()
{
    return handle != 0;
}
}   // namespace f4m_1413efd10

// @f4 0x1413efd10
// BSScript::NativeFunction1<TESForm,bool,BGSKeyword *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413efd20 {
class TESFile {
public:
    bool BSScript_NativeFunction1_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_HasStub()
{
    return handle != 0;
}
}   // namespace f4m_1413efd20

// @f4 0x1413efd20
// BSScript::NativeFunction1<TESForm,bool,BGSListForm *>::HasStub   bsscriptnativefunctionimpl.inl:160
namespace f4m_1413efd30 {
class TESFile {
public:
    bool BSScript_NativeFunction1_HasStub_2();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction1_HasStub_2()
{
    return handle != 0;
}
}   // namespace f4m_1413efd30

// @f4 0x1413efd30
// BSScript::SelfTraits<TESForm>::IsValid   bsscripttypetraits.h:94
namespace f4m_1413efd40 {
class NiObject {
public:
    bool BSScript_SelfTraits_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_IsValid()
{
    return vtable != 0;
}
}   // namespace f4m_1413efd40

// @f4 0x1413efd40
// BSScript::NativeFunction0<TESForm,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413efd50 {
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
bool NativeFunction0_StubHandler_CallStub_3(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESForm, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_3(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESForm, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413efd50

// @f4 0x1413efda0
// BSScript::NativeFunction0<TESForm,unsigned int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413efdb0 {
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
bool NativeFunction0_StubHandler_CallStub_4(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESForm, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return NativeFunction0_StubHandler_CallStub_4(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESForm, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413efdb0

// @f4 0x1413efe00
// BSScript::NativeFunction0<TESForm,void>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413efe10 {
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
bool NativeFunction0_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESForm, void>::Callback callback,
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

template bool NativeFunction0<TESForm, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413efe10

// @f4 0x1413efe60
// BSScript::NativeFunction0<TESForm,bool>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413efe70 {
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
bool NativeFunction0_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESForm, bool>::Callback callback,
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

template bool NativeFunction0<TESForm, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413efe70

// @f4 0x1413efec0
// BSScript::NativeFunction1<TESForm,bool,BGSKeyword *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413efed0 {
class BGSKeyword;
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
BGSKeyword* BSScript_TypeTraits_ExtractFromVariable_2(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESForm, bool, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_ExtractFromVariable_2(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return NativeFunction1_StubHandler_CallStub(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESForm, bool, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413efed0

// @f4 0x1413eff60
// BSScript::NativeFunction1<TESForm,bool,BGSListForm *>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413eff70 {
class BGSListForm;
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
BGSListForm* BSScript_TypeTraits_ExtractFromVariable_3(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool NativeFunction1_StubHandler_CallStub_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESForm, bool, BGSListForm*>::Callback callback, BGSListForm* arg1,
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

template bool NativeFunction1<TESForm, bool, BGSListForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413eff70

// @f4 0x1413f0040
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1413f0050 {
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
}   // namespace f4m_1413f0050

// @f4 0x1413f00c0
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1413f00d0 {
struct PoolBlock_1413f00d0
{
    void* items[32];
    PoolBlock_1413f00d0* next;
};

struct BlockPool_1413f00d0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_1413f00d0** tailLink;
    PoolBlock_1413f00d0* current;
    PoolBlock_1413f00d0* freeList;
    void** cursor;
    PoolBlock_1413f00d0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_1413f00d0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_1413f00d0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_1413f00d0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_1413f00d0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_1413f00d0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1413f00d0

// @f4 0x1413f0160
// BSTObjectArena<BGSKeyword const *,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1413f0170 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1413f0170

// @f4 0x142ada820
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ada830 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ada830

// @f4 0x142ada830
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ada840 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ada840

// @f4 0x142ada860
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ada870 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ada870

// @f4 0x142ada890
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ada8a0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ada8a0

// @f4 0x142ada8c0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ada8d0 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ada8d0

// @f4 0x142ada8f0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ada900 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ada900

// @f4 0x142bfa030
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfa040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfa040

// @f4 0x142bfa040
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfa050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfa050

// @f4 0x142bfa050
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfa060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfa060

// @f4 0x142bfa060
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfa070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfa070

// @f4 0x142bfa070
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfa080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfa080
