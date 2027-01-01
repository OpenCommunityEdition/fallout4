#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <utility>
#include "Setting.h"
#include <new>
#include <functional>
#include <stdint.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1413098d0
// <lambda_c72710460c20a20e886a07d860aed384>::operator()   bgsgamescriptfragmenteventhandler.cpp:383
namespace f4m_1413098e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c96ea0[];   // "<null>"
extern const char DAT_142d8f098[];   // DAT_142d8f098

struct FormatBuffer_1413098e0
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

class Form_1413098e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

struct SceneAction_1413098e0
{
    uint32_t formID;
    uint32_t action;
};

Form_1413098e0* TESForm_GetFormByNumericID(uint32_t id);
void BSStringT_SPrintF(FormatBuffer_1413098e0* out, const char* format, ...);

void lambda_c7271046_op_call(SceneAction_1413098e0** data, BSFixedString* result)
{
    Form_1413098e0* form = TESForm_GetFormByNumericID((*data)->formID);
    FormatBuffer_1413098e0 text;
    text.pString = 0;
    text.length = 0;
    BSStringT_SPrintF(&text, DAT_142d8f098, !form ? DAT_142c96ea0 : form->GetName(), (*data)->formID, (*data)->action);
    *result = text.pString ? text.pString : DAT_142c4bb83;
}
}   // namespace f4m_1413098e0

// @f4 0x141309980
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()   bgsgamescriptfragmenteventhandler.cpp:431
namespace f4m_141309990 {
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()
// src: PC_PDB_2019 0x141309990
extern const char DAT_142c4bb83[]; // ""
extern const char DAT_142c96ea0[]; // "<null>"
extern const char DAT_142d8f0b4[]; // "begin"
extern const char DAT_142d8f0bc[]; // "end"
extern const char DAT_142d8f0c0[]; // "scene %s (%08X) %s"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const; // slot 58 (+0x1d0)
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    operator const char*() const { return pString ? pString : DAT_142c4bb83; }
    T cBuffer[N];
    T* pString;
    unsigned int uiLength;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

struct SceneInfo_141309990
{
    unsigned int uiFormID;
    int iState;
};

struct Lambda_141309990
{
    SceneInfo_141309990* pInfo;
    void operator()(BSFixedString& arOut) const;
};

void Lambda_141309990::operator()(BSFixedString& arOut) const
{
    TESForm* pForm = TESForm::GetFormByNumericID(pInfo->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(DAT_142d8f0c0, !pForm ? DAT_142c96ea0 : pForm->GetFormEditorID(), pInfo->uiFormID, pInfo->iState == 0 ? DAT_142d8f0b4 : DAT_142d8f0bc);
    arOut = buffer;
}
}   // namespace f4m_141309990

// @f4 0x141309a50
// <lambda_10a9a02b0a42abae558918086ec73866>::operator()   bgsgamescriptfragmenteventhandler.cpp:481
namespace f4m_141309a60 {
class BSFixedString
{
public:
	~BSFixedString();
	BSFixedString& operator=(const char* text);

	void* data;
};

extern const char DAT_142c4bb83[];

struct SceneForm_FUN_141309a60;

struct SceneFormVtbl_FUN_141309a60
{
	void* pad[0x3a];
	const char* (*GetEditorName)(SceneForm_FUN_141309a60* form);
};

struct SceneForm_FUN_141309a60
{
	SceneFormVtbl_FUN_141309a60* vt;
};

struct SceneState_FUN_141309a60
{
	uint32_t formId;
	uint32_t phase;
};

struct TextBuffer_FUN_141309a60
{
	TextBuffer_FUN_141309a60() : overflow(0), length(0) {}
	char data[0x400];
	char* overflow;
	int32_t length;
};

SceneForm_FUN_141309a60* TESForm_GetFormByNumericID(uint32_t formId);
void BSStringT_SPrintF(TextBuffer_FUN_141309a60* buffer, const char* format, ...);

static const char* NameOf(SceneForm_FUN_141309a60* form)
{
	if (!form)
		return "<null>";
	return form->vt->GetEditorName(form);
}

struct SceneRef_FUN_141309a60
{
	SceneState_FUN_141309a60* state;

	BSFixedString& lambda_10a9a02b_op_call(BSFixedString* out);
};

BSFixedString& SceneRef_FUN_141309a60::lambda_10a9a02b_op_call(BSFixedString* out)
{
	SceneForm_FUN_141309a60* form = TESForm_GetFormByNumericID(state->formId);
	TextBuffer_FUN_141309a60 buffer;
	const char* name = NameOf(form);
	BSStringT_SPrintF(&buffer, "scene %s (%08X) phase %u", name, state->formId, state->phase + 1);
	return *out = buffer.overflow ? buffer.overflow : DAT_142c4bb83;
}
}   // namespace f4m_141309a60

// @f4 0x141309b00
// <lambda_837b3483dbbb15d73d817d68e2c44104>::operator()   bgsgamescriptfragmenteventhandler.cpp:540
namespace f4m_141309b10 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct FUN_141309b10_Info {
    char unknown0[0x10];
    uint32_t id;
    uint32_t hasText;
};

struct FUN_141309b10_Owner {
    FUN_141309b10_Info* info;

    void lambda_837b3483_op_call(BSFixedString* result);
};

struct FUN_141309b10_Buffer {
    char inlineData[0x400];
    const char* text;
    uint32_t length;
};

void BSStringT_SPrintF(FUN_141309b10_Buffer* buffer, const char* format, uint32_t id, const char* name);

extern const char DAT_142d8f0bc[];
extern const char DAT_142c4bb83[];

// Formats a topic-info description with its id and begin marker into a buffer and stores it in the result string.
void FUN_141309b10_Owner::lambda_837b3483_op_call(BSFixedString* result)
{
    FUN_141309b10_Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_SPrintF(&buffer, "topic info %08X %s", info->id, info->hasText == 0 ? "begin" : DAT_142d8f0bc);
    *result = buffer.text ? buffer.text : DAT_142c4bb83;
}
}   // namespace f4m_141309b10

// @f4 0x14130fdf0
// std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::`sca
namespace f4m_14130fe00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_11(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14130fe00

// @f4 0x141310140
// BSScript::TypeTraits<BGSRefAlias const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_141310150 {
void BSScript_Internal_CreateVarFromValue_2(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_2(apThis);
	return apThis;
}
}   // namespace f4m_141310150

// @f4 0x141310740
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Cop   functional:239
namespace f4m_141310750 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f4d8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f4d8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_141310750

// @f4 0x141310f20
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141310f30 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eaa26a7c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaeaa26a7cFuncImpl
{
    virtual Lambdaeaa26a7cFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeaa26a7cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeaa26a7cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeaa26a7cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141310f30

// @f4 0x1413111b0
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413111c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_eaa26a7c_op_call(void*);

void std_Func_impl_Do_call_12(Object* apArg1)
{
    lambda_eaa26a7c_op_call(&apArg1->m8);
}
}   // namespace f4m_1413111c0

// @f4 0x1413112b0
// std::_Callable_base<<lambda_5b7ab3e59f7cb440b252086626e4a60d>,0>::_Get   xrefwrap:321
namespace f4m_1413112c0 {
void* std_Callable_base_Get_12(void* value)
{
    return value;
}
}   // namespace f4m_1413112c0

// @f4 0x1413112c0
// std::_Callable_base<<lambda_672a9e28d3924c6c989b92853963f20f>,0>::_Get   xrefwrap:326
namespace f4m_1413112d0 {
void* std_Callable_base_Get_13(void* value)
{
    return value;
}
}   // namespace f4m_1413112d0

// @f4 0x1413112d0
// std::_Callable_base<<lambda_672a9e28d3924c6c989b92853963f20f>,0>::_Get   xrefwrap:321
namespace f4m_1413112e0 {
void* std_Callable_base_Get_14(void* value)
{
    return value;
}
}   // namespace f4m_1413112e0

// @f4 0x1413112e0
// std::_Callable_base<<lambda_74a5677d8445429941d293114f04ff81>,0>::_Get   xrefwrap:326
namespace f4m_1413112f0 {
void* std_Callable_base_Get_15(void* value)
{
    return value;
}
}   // namespace f4m_1413112f0

// @f4 0x1413112f0
// std::_Callable_base<<lambda_74a5677d8445429941d293114f04ff81>,0>::_Get   xrefwrap:321
namespace f4m_141311300 {
void* std_Callable_base_Get_16(void* value)
{
    return value;
}
}   // namespace f4m_141311300

// @f4 0x141311300
// std::_Callable_base<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>::_Get   xrefwrap:326
namespace f4m_141311310 {
void* std_Callable_base_Get_17(void* value)
{
    return value;
}
}   // namespace f4m_141311310

// @f4 0x141311310
// std::_Callable_base<<lambda_79fdf6b8350d099fe950940aa51b4afc>,0>::_Get   xrefwrap:321
namespace f4m_141311320 {
void* std_Callable_base_Get_18(void* value)
{
    return value;
}
}   // namespace f4m_141311320

// @f4 0x141311320
// std::_Callable_base<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>::_Get   xrefwrap:326
namespace f4m_141311330 {
void* std_Callable_base_Get_19(void* value)
{
    return value;
}
}   // namespace f4m_141311330

// @f4 0x141311330
// std::_Callable_base<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>::_Get   xrefwrap:321
namespace f4m_141311340 {
void* std_Callable_base_Get_20(void* value)
{
    return value;
}
}   // namespace f4m_141311340

// @f4 0x141311340
// std::_Callable_base<<lambda_c72710460c20a20e886a07d860aed384>,0>::_Get   xrefwrap:326
namespace f4m_141311350 {
void* std_Callable_base_Get_21(void* value)
{
    return value;
}
}   // namespace f4m_141311350

// @f4 0x141311350
// std::_Callable_base<<lambda_c72710460c20a20e886a07d860aed384>,0>::_Get   xrefwrap:321
namespace f4m_141311360 {
void* std_Callable_base_Get_22(void* value)
{
    return value;
}
}   // namespace f4m_141311360

// @f4 0x141311360
// std::_Callable_base<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>::_Get   xrefwrap:326
namespace f4m_141311370 {
void* std_Callable_base_Get_23(void* value)
{
    return value;
}
}   // namespace f4m_141311370

// @f4 0x141311370
// std::_Callable_base<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>::_Get   xrefwrap:321
namespace f4m_141311380 {
void* std_Callable_base_Get_24(void* value)
{
    return value;
}
}   // namespace f4m_141311380

// @f4 0x1413114b0
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413114c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1413114c0

// @f4 0x141311990
// std::_Func_impl<std::_Callable_obj<<lambda_837b3483dbbb15d73d817d68e2c44104>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Mov   functional:239
namespace f4m_1413119a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d8f4d8;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_142d8f4d8;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1413119a0

// @f4 0x141311e30
// std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141311e40 {
// src: reasoned name

extern unsigned char DAT_14380c6f0[];

void* std_Func_impl_Target_type_12()
{
    return DAT_14380c6f0;
}
}   // namespace f4m_141311e40

// @f4 0x1413121d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c72710460c20a20e886a07d860aed384>,0>,BSTThreadScrapSTLAllocator<void>,void,BSFixedString &,std::_Nil,std::_Nil,std::_Nil,std::_Nil   bstscrapstlallocator.h:105
namespace f4m_1413121e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1413121e0

// @f4 0x141312720
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141312730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_12(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141312730
