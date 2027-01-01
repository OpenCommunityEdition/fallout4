#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14270d320
// BSScript::NF_util::NativeFunctionBase::GetName   bsscriptnativefunction.cpp:45
namespace f4m_14270d330 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* NF_util_NativeFunctionBase_GetName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14270d330

// @f4 0x14270d330
// BSScript::NF_util::NativeFunctionBase::GetObjectTypeName   bsscriptnativefunction.cpp:49
namespace f4m_14270d340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* NF_util_NativeFunctionBase_GetObjectTypeName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14270d340

// @f4 0x14270d340
// BSScript::NF_util::NativeFunctionBase::GetStateName   bsscriptnativefunction.cpp:53
namespace f4m_14270d350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* NF_util_NativeFunctionBase_GetStateName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14270d350

// @f4 0x14270d350
// BSScript::NF_util::NativeFunctionBase::GetReturnType   bsscriptnativefunction.cpp:57
namespace f4m_14270d360 {
struct Object_14270d360 {
    char pad00[0x28];
    void* value;  // 28
};

// Copies the pointer at +0x28 out to result.
void** NF_util_NativeFunctionBase_GetReturnType(Object_14270d360* object, void** result)
{
    *result = object->value;
    return result;
}
}   // namespace f4m_14270d360

// @f4 0x14270d370
// BSScript::NF_util::NativeFunctionBase::GetParamCount   bsscriptnativefunction.cpp:61
namespace f4m_14270d380 {
// A record whose word-sized counter sits at offset 0x3a.
struct WordCountedRecordA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t count;
};

// Returns the record's word-sized counter.
uint16_t NF_util_NativeFunctionBase_GetParamCount(WordCountedRecordA* self)
{
    return self->count;
}
}   // namespace f4m_14270d380

// @f4 0x14270d380
// BSScript::NF_util::NativeFunctionBase::GetParam   bsscriptnativefunction.cpp:69
namespace f4m_14270d390 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void Internal_VDescTable_GetParam(void*);

void NF_util_NativeFunctionBase_GetParam(Object* apArg1)
{
    Internal_VDescTable_GetParam(&apArg1->m30);
}
}   // namespace f4m_14270d390

// @f4 0x14270d390
// BSScript::NF_util::NativeFunctionBase::GetStackFrameSize   bsscriptnativefunction.cpp:75
namespace f4m_14270d3a0 {
// A record whose word-sized counter sits at offset 0x3a.
struct WordCountedRecordB {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t count;
};

// Returns the record's word-sized counter.
uint16_t NF_util_NativeFunctionBase_GetStackFrameSize(WordCountedRecordB* self)
{
    return self->count;
}
}   // namespace f4m_14270d3a0

// @f4 0x14270d3a0
// BSScript::NF_util::NativeFunctionBase::GetIsNative   bsscriptnativefunction.cpp:79
namespace f4m_14270d3b0 {
namespace BSScript {
namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const NativeFunctionBase*)
{
    return true;
}
}
}
}   // namespace f4m_14270d3b0

// @f4 0x14270d3b0
// BSScript::NF_util::NativeFunctionBase::GetIsStatic   bsscriptnativefunction.cpp:83
namespace f4m_14270d3c0 {
// A record whose byte-sized flag sits at offset 0x40.
struct FlaggedRecord {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flag;
};

// Returns the record's byte-sized flag.
uint8_t NF_util_NativeFunctionBase_GetIsStatic(FlaggedRecord* self)
{
    return self->flag;
}
}   // namespace f4m_14270d3c0

// @f4 0x14270d3c0
// BSScript::NF_util::NativeFunctionBase::GetIsEmpty   bsscriptnativefunction.cpp:87
namespace f4m_14270d3d0 {
namespace BSScript {
namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const NativeFunctionBase*)
{
    return false;
}
}
}
}   // namespace f4m_14270d3d0

// @f4 0x14270d3d0
// BSScript::NF_util::NativeFunctionBase::GetFunctionType   bsscriptnativefunction.cpp:91
namespace f4m_14270d3e0 {
namespace BSScript {
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the modding community Papyrus function interface
IFunction::FunctionType GetFunctionType(const NativeFunctionBase*)
{
    return IFunction::FunctionType::kNormal;
}
}
}
}   // namespace f4m_14270d3e0

// @f4 0x14270d3e0
// BSScript::NF_util::NativeFunctionBase::GetUserFlags   bsscriptnativefunction.cpp:95
namespace f4m_14270d3f0 {
// Reads the 32-bit field at offset 0x44.
// src: reasoned name (field getter)

uint32_t NF_util_NativeFunctionBase_GetUserFlags(void* self)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x44);
}
}   // namespace f4m_14270d3f0

// @f4 0x14270d3f0
// BSScript::NF_util::NativeFunctionBase::GetDocString   bsscriptnativefunction.cpp:99
namespace f4m_14270d400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* NF_util_NativeFunctionBase_GetDocString(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_14270d400

// @f4 0x14270d400
// BSScript::NF_util::NativeFunctionBase::InsertLocals   bsscriptnativefunction.cpp:103
namespace f4m_14270d410 {
namespace BSScript {
class StackFrame;

namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the modding community Papyrus function interface
void InsertLocals(const NativeFunctionBase*, StackFrame&)
{
}
}
}
}   // namespace f4m_14270d410

// @f4 0x14270d410
// BSScript::NF_util::NativeFunctionBase::GetSourceFilename   bsscriptnativefunction.cpp:108
namespace f4m_14270d420 {
class BSFixedString;

extern BSFixedString sNativeFilenameC_f;

// A native Papyrus function.  src: modding community (F4SE NativeFunctionBase)
class NativeFunctionBase {
public:
    BSFixedString* GetSourceFile();
};

// The script file a native function belongs to: one shared name for all of them.  src: modding community (F4SE 0.6.23)
BSFixedString* NativeFunctionBase::GetSourceFile()
{
    return &sNativeFilenameC_f;
}
}   // namespace f4m_14270d420

// @f4 0x14270d420
// BSScript::NF_util::NativeFunctionBase::TranslateIPToLineNumber   bsscriptnativefunction.cpp:117
namespace f4m_14270d430 {
// Clears the output count and answers false.
bool NF_util_NativeFunctionBase_TranslateIPToLineNumber(void* object, void* argument, uint32_t* count)
{
    *count = 0;
    return false;
}
}   // namespace f4m_14270d430

// @f4 0x14270d520
// BSScript::NF_util::NativeFunctionBase::CanBeCalledFromTasklets   bsscriptnativefunction.cpp:138
namespace f4m_14270d530 {
// Owner of a one-byte flag at 0x41; the class is not identified yet.
class Unknown14270d530 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    unsigned char unk40;
    bool unk41;

    bool NF_util_NativeFunctionBase_CanBeCalledFromTasklets();
};

// Returns the flag stored at 0x41.
bool Unknown14270d530::NF_util_NativeFunctionBase_CanBeCalledFromTasklets()
{
    return unk41;
}
}   // namespace f4m_14270d530

// @f4 0x14270d530
// BSScript::NF_util::NativeFunctionBase::SetCallableFromTasklets   bsscriptnativefunction.cpp:145
namespace f4m_14270d540 {
// Writes the byte field at offset 0x41.
// src: reasoned name (field setter)

void NF_util_NativeFunctionBase_SetCallableFromTasklets(void* self, char value)
{
    *reinterpret_cast<char*>(static_cast<char*>(self) + 0x41) = value;
}
}   // namespace f4m_14270d540

// @f4 0x14270d960
// BSScript::NF_util::NativeFunctionBase::NativeFunctionBase   bsscriptnativefunction.cpp:165
namespace f4m_14270d970 {
class Object_14270d970 {
public:
    void* data;
};

void BSFixedString_ctor(Object_14270d970* self, const char* text);
void BSFixedString_ctor_2(Object_14270d970* self, const Object_14270d970* source);

extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty;
extern Object_14270d970 DAT_1458d4170;
extern const void* DAT_14307b878[];

struct Unknown30_14270d970 {
    uint64_t unk00;                     
    uint64_t unk08;                     
};

struct NativeFunctionState_14270d970 {
    const void* vtable;                 
    uint32_t flags;                     
    uint32_t unk0c;                     
    Object_14270d970 name;                 
    Object_14270d970 displayName;          
    Object_14270d970 description;          
    union {
        void* pointer28;                
        uint32_t dword28;               
    };
    Unknown30_14270d970 unk30;          
    uint8_t flag40;                     
    uint8_t unk41;                      
    uint8_t unk42;                      
    uint8_t unk43;                      
    uint32_t dword44;                   
    Object_14270d970 globalName;           
};

void Internal_VDescTable_ctor(Unknown30_14270d970* object, uint32_t value, int zero);
void atexit_f(void*);
void NF_util_NativeFunctionBase_InitParamNames(NativeFunctionState_14270d970* object, uint32_t value);

NativeFunctionState_14270d970* NF_util_NativeFunctionBase_ctor(NativeFunctionState_14270d970* function,
                                              const char* nameText,
                                              const char* displayText,
                                              const char* descriptionText,
                                              uint8_t flagValue,
                                              uint32_t value)
{
    function->flags = 0;
    (&function->vtable)[0] = DAT_14307b878;
    BSFixedString_ctor(&function->name, nameText);
    BSFixedString_ctor(&function->displayName, displayText);
    BSFixedString_ctor(&function->description, descriptionText);
    uint32_t storedValue = value;
    function->pointer28 = 0;
    function->dword28 = 0;
    Internal_VDescTable_ctor(&function->unk30, storedValue, 0);
    function->flag40 = flagValue;
    *(uint16_t*)&function->unk41 = 0;
    function->dword44 = 0;
    if ((DAT_1458d4178 & 1u) == 0) {
        DAT_1458d4178 |= 1u;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f((void*)&QEmptyString_2_destroy_empty);
    }
    BSFixedString_ctor_2(&function->globalName, &DAT_1458d4170);
    NF_util_NativeFunctionBase_InitParamNames(function, storedValue);
    return function;
}
}   // namespace f4m_14270d970

// @f4 0x14270da40
// BSScript::NF_util::NativeFunctionBase::NativeFunctionBase   bsscriptnativefunction.cpp:184
namespace f4m_14270da50 {
struct String_14270da50 {
    void* unk00;                                   
};

struct AuxObject_14270da50 {
    uint64_t unk00;                                
    uint64_t unk08;                                
};

struct NativeFunction_14270da50 {
    const void* vtable;                            
    uint32_t index;                                
    uint32_t unk0c;                                
    String_14270da50 name;                         
    String_14270da50 typeName;                     
    String_14270da50 defaultName;                  
    union {
        uint64_t unk28;                            
        uint32_t unk28Low;                         
    };
    AuxObject_14270da50 aux;                       
    uint8_t flag;                                  
    uint8_t unk41[2];                              
    uint8_t unk43;                                 
    uint32_t unk44;                                
    String_14270da50 displayName;                  
};

extern "C" {
extern const void* const DAT_14307b878[];
extern String_14270da50 sEmptyStateNameC_f;
extern uint32_t DAT_1458d4178;
extern String_14270da50 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern char QEmptyString_2_destroy_empty[];

void BSFixedString_ctor(String_14270da50* s, const char* text);
void BSFixedString_ctor_2(String_14270da50* s, const String_14270da50& other);
void Internal_VDescTable_ctor(void* obj, uint32_t arg, void* unused);
void NF_util_NativeFunctionBase_InitParamNames(NativeFunction_14270da50* state, uint32_t arg);
}

// src: PC_PDB_2019 0x14270da50 - BSScript::NF_util::NativeFunctionBase::NativeFunctionBase
NativeFunction_14270da50* NF_util_NativeFunctionBase_ctor_2(
    NativeFunction_14270da50* state,
    const char* name,
    const char* typeName,
    uint8_t flag,
    uint32_t arg9)
{
    state->index = 0;
    (&state->vtable)[0] = DAT_14307b878;
    BSFixedString_ctor(&state->name, name);
    BSFixedString_ctor(&state->typeName, typeName);
    BSFixedString_ctor_2(&state->defaultName, sEmptyStateNameC_f);
    state->unk28 = 0;
    state->unk28Low = 0;
    Internal_VDescTable_ctor(&state->aux, arg9, 0);
    state->flag = flag;
    state->unk41[0] = 0;
    state->unk41[1] = 0;
    state->unk44 = 0;
    uint32_t bits = DAT_1458d4178;
    if ((bits & 1) == 0) {
        DAT_1458d4178 = bits | 1;
        BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
        void (*cleanup)() = (void (*)())&QEmptyString_2_destroy_empty; atexit(cleanup);
    }
    BSFixedString_ctor_2(&state->displayName, DAT_1458d4170);
    NF_util_NativeFunctionBase_InitParamNames(state, arg9);
    return state;
}
}   // namespace f4m_14270da50

// @f4 0x14270db20
// BSScript::NF_util::NativeFunctionBase::InitParamNames   bsscriptnativefunction.cpp:189
namespace f4m_14270db30 {
// src: PC_PDB_2019 0x14270db30 (declaration types; members are read and written at byte offsets)

extern uint8_t sNativeParam1NameC_f[];
extern uint8_t sNativeParam2NameC_f[];
extern uint8_t sNativeParam3NameC_f[];
extern uint8_t sNativeParam4NameC_f[];
extern uint8_t sNativeParam5NameC_f[];
extern uint8_t sNativeParam6NameC_f[];
extern uint8_t sNativeParam7NameC_f[];
extern uint8_t sNativeParam8NameC_f[];
extern uint8_t sNativeParam9NameC_f[];
extern uint8_t sNativeParam10NameC_f[];
extern uint8_t sNativeParam11NameC_f[];
uint8_t* BSFixedString_op_assign(uint8_t*, uint8_t*);

void NF_util_NativeFunctionBase_InitParamNames(uint8_t* self, uint32_t a1)
{
    if ((a1 >= 1)) {
        BSFixedString_op_assign((uint8_t*)*(uint64_t*)(self + 0x30), sNativeParam1NameC_f);
    }
    if ((a1 >= 2)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x10), sNativeParam2NameC_f);
    }
    if ((a1 >= 3)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x20), sNativeParam3NameC_f);
    }
    if ((a1 >= 4)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x30), sNativeParam4NameC_f);
    }
    if ((a1 >= 5)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x40), sNativeParam5NameC_f);
    }
    if ((a1 >= 6)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x50), sNativeParam6NameC_f);
    }
    if ((a1 >= 7)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x60), sNativeParam7NameC_f);
    }
    if ((a1 >= 8)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x70), sNativeParam8NameC_f);
    }
    if ((a1 >= 9)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) - 0xffffffffffffff80ull), sNativeParam9NameC_f);
    }
    if ((a1 >= 0xa)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x90), sNativeParam10NameC_f);
    }
    if ((a1 >= 0xb)) {
        BSFixedString_op_assign((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0xa0), sNativeParam11NameC_f);
        return;
    } else {
        return;
    }
}
}   // namespace f4m_14270db30

// @f4 0x14270dc60
// BSScript::NF_util::NativeFunctionBase::~NativeFunctionBase   bsscriptnativefunction.cpp:205
namespace f4m_14270dc70 {
void BSFixedString_dtor(void* string) throw();
void Internal_VDescTable_dtor(void* params) throw();

// A pooled string (one pointer), released when it goes away.  src: Fallout 3 twin (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString() { BSFixedString_dtor(this); }

    void* data;
};

namespace BSScript {

// The parameter list of a script function.  src: modding community (F4SE ParameterInfo)
class ParameterInfo {
public:
    ~ParameterInfo() { Internal_VDescTable_dtor(this); }

    void* data;
    uint64_t unk08;
};

// A callable script function (reference counted).  src: RTTI (BSScript::IFunction)
class IFunction {
public:
    virtual ~IFunction() {}
    virtual void Unk01() = 0;

    volatile long refCount;
};

namespace NF_util {

// The base of the engine's native script functions: names, return type, parameters, flags and a doc string.  src: RTTI (BSScript::NF_util::NativeFunctionBase), modding community (F4SE NativeFunctionBase)
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
    virtual void Unk01();

    BSFixedString name;
    BSFixedString objectName;
    BSFixedString stateName;
    uint64_t returnType;
    ParameterInfo params;
    bool isStatic;
    uint8_t unk41;
    bool isLatent;
    uint8_t pad43;
    uint32_t unk44;
    BSFixedString docString;
};

// Releases the function's strings and parameter list.  src: modding community (F4SE 0.6.23, NativeFunction::Impl_dtor)
NativeFunctionBase::~NativeFunctionBase()
{
}

}
}
}   // namespace f4m_14270dc70

// @f4 0x14270dcf0
// BSScript::IFunction::`scalar deleting destructor'
namespace f4m_14270dd00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b7c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_IFunction_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307b7c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14270dd00

// @f4 0x14270dd40
// BSScript::NF_util::NativeFunctionBase::`scalar deleting destructor'
namespace f4m_14270dd50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_14307b7c8[];
extern unsigned char DAT_14307b878[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* Internal_VDescTable_dtor(void*);

void* NF_util_NativeFunctionBase_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14307b878;
    BSFixedString_dtor(&apArg1->m48);
    Internal_VDescTable_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m20);
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    apArg1->m0 = DAT_14307b7c8;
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
}   // namespace f4m_14270dd50

// @f4 0x14270ddf0
// BSScript::Internal::VDescTable::GetParam   bsscriptinternalvdesctable.h:77
namespace f4m_14270de00 {
struct Element_14270de00
{
    uint64_t unk00;     
    uint64_t value;     
};

struct Container_14270de00
{
    Element_14270de00* elements;   
    uint16_t count;                
};

union InitData_14270de00
{
    uint64_t qword;    
    uint32_t dword;    
};

extern Element_14270de00 DAT_14671e6e8;
extern uint32_t DAT_14671e6f8;
extern InitData_14270de00 DAT_14671e6f0;
extern uint8_t QEmpty_2_destroy_instance;

void BSFixedString_ctor_3(Element_14270de00* element);
void BSFixedString_op_assign(void* context, Element_14270de00* element);
void atexit_f(void* data);

uint64_t Internal_VDescTable_GetParam(Container_14270de00* container, uint32_t index, void* context, uint64_t* out)
{
    Element_14270de00* element;
    if (index < container->count)
    {
        element = &container->elements[index];
    }
    else
    {
        element = &DAT_14671e6e8;
        if ((DAT_14671e6f8 & 1) == 0)
        {
            DAT_14671e6f8 |= 1;
            BSFixedString_ctor_3(element);
            DAT_14671e6f0.qword = 0;
            DAT_14671e6f0.dword = 0;
            atexit_f(&QEmpty_2_destroy_instance);
        }
    }
    BSFixedString_op_assign(context, element);
    uint64_t result = element->value;
    *out = result;
    return result;
}
}   // namespace f4m_14270de00

// @f4 0x142b47f20
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b47f30 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b47f30

// @f4 0x142b47f50
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b47f60 {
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
}   // namespace f4m_142b47f60

// @f4 0x142b47f80
// `anonymous namespace'::`dynamic initializer for 'sNativeFilenameC''   bsscriptnativefunction.cpp:30
namespace f4m_142b47f90 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString sNativeFilenameC_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void destroy_sNativeFilenameC();

// Dynamic initializer: interns "<native>" and registers its release at exit.
void init_sNativeFilenameC()
{
    BSFixedString_ctor(&sNativeFilenameC_f, "<native>");
    atexit_f(destroy_sNativeFilenameC);
}
}   // namespace f4m_142b47f90

// @f4 0x142b47fb0
// `anonymous namespace'::`dynamic initializer for 'sNativeParam10NameC''   bsscriptnativefunction.cpp:27
namespace f4m_142b47fc0 {
class BSFixedString;

extern BSFixedString sNativeParam10NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam10NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam10FixedString()
{
    BSFixedString_ctor(&sNativeParam10NameC_f, "param10");
    atexit_f(destroy_sNativeParam10NameC);
}
}   // namespace f4m_142b47fc0

// @f4 0x142b47fe0
// `anonymous namespace'::`dynamic initializer for 'sNativeParam11NameC''   bsscriptnativefunction.cpp:28
namespace f4m_142b47ff0 {
class BSFixedString;

extern BSFixedString sNativeParam11NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam11NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam11FixedString()
{
    BSFixedString_ctor(&sNativeParam11NameC_f, "param11");
    atexit_f(destroy_sNativeParam11NameC);
}
}   // namespace f4m_142b47ff0

// @f4 0x142b48010
// `anonymous namespace'::`dynamic initializer for 'sNativeParam1NameC''   bsscriptnativefunction.cpp:18
namespace f4m_142b48020 {
class BSFixedString;

extern BSFixedString sNativeParam1NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam1NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam1FixedString()
{
    BSFixedString_ctor(&sNativeParam1NameC_f, "param1");
    atexit_f(destroy_sNativeParam1NameC);
}
}   // namespace f4m_142b48020

// @f4 0x142b48040
// `anonymous namespace'::`dynamic initializer for 'sNativeParam2NameC''   bsscriptnativefunction.cpp:19
namespace f4m_142b48050 {
class BSFixedString;

extern BSFixedString sNativeParam2NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam2NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam2FixedString()
{
    BSFixedString_ctor(&sNativeParam2NameC_f, "param2");
    atexit_f(destroy_sNativeParam2NameC);
}
}   // namespace f4m_142b48050

// @f4 0x142b48070
// `anonymous namespace'::`dynamic initializer for 'sNativeParam3NameC''   bsscriptnativefunction.cpp:20
namespace f4m_142b48080 {
class BSFixedString;

extern BSFixedString sNativeParam3NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam3NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam3FixedString()
{
    BSFixedString_ctor(&sNativeParam3NameC_f, "param3");
    atexit_f(destroy_sNativeParam3NameC);
}
}   // namespace f4m_142b48080

// @f4 0x142b480a0
// `anonymous namespace'::`dynamic initializer for 'sNativeParam4NameC''   bsscriptnativefunction.cpp:21
namespace f4m_142b480b0 {
class BSFixedString;

extern BSFixedString sNativeParam4NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam4NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam4FixedString()
{
    BSFixedString_ctor(&sNativeParam4NameC_f, "param4");
    atexit_f(destroy_sNativeParam4NameC);
}
}   // namespace f4m_142b480b0

// @f4 0x142b480d0
// `anonymous namespace'::`dynamic initializer for 'sNativeParam5NameC''   bsscriptnativefunction.cpp:22
namespace f4m_142b480e0 {
class BSFixedString;

extern BSFixedString sNativeParam5NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam5NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam5FixedString()
{
    BSFixedString_ctor(&sNativeParam5NameC_f, "param5");
    atexit_f(destroy_sNativeParam5NameC);
}
}   // namespace f4m_142b480e0

// @f4 0x142b48100
// `anonymous namespace'::`dynamic initializer for 'sNativeParam6NameC''   bsscriptnativefunction.cpp:23
namespace f4m_142b48110 {
class BSFixedString;

extern BSFixedString sNativeParam6NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam6NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam6FixedString()
{
    BSFixedString_ctor(&sNativeParam6NameC_f, "param6");
    atexit_f(destroy_sNativeParam6NameC);
}
}   // namespace f4m_142b48110

// @f4 0x142b48130
// `anonymous namespace'::`dynamic initializer for 'sNativeParam7NameC''   bsscriptnativefunction.cpp:24
namespace f4m_142b48140 {
class BSFixedString;

extern BSFixedString sNativeParam7NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam7NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam7FixedString()
{
    BSFixedString_ctor(&sNativeParam7NameC_f, "param7");
    atexit_f(destroy_sNativeParam7NameC);
}
}   // namespace f4m_142b48140

// @f4 0x142b48160
// `anonymous namespace'::`dynamic initializer for 'sNativeParam8NameC''   bsscriptnativefunction.cpp:25
namespace f4m_142b48170 {
class BSFixedString;

extern BSFixedString sNativeParam8NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam8NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam8FixedString()
{
    BSFixedString_ctor(&sNativeParam8NameC_f, "param8");
    atexit_f(destroy_sNativeParam8NameC);
}
}   // namespace f4m_142b48170

// @f4 0x142b48190
// `anonymous namespace'::`dynamic initializer for 'sNativeParam9NameC''   bsscriptnativefunction.cpp:26
namespace f4m_142b481a0 {
class BSFixedString;

extern BSFixedString sNativeParam9NameC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sNativeParam9NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam9FixedString()
{
    BSFixedString_ctor(&sNativeParam9NameC_f, "param9");
    atexit_f(destroy_sNativeParam9NameC);
}
}   // namespace f4m_142b481a0

// @f4 0x142b481c0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b481d0 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b481d0

// @f4 0x142b481f0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b48200 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b48200

// @f4 0x142b48220
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b48230 {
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
}   // namespace f4m_142b48230

// @f4 0x142c07600
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07610

// @f4 0x142c07610
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07620

// @f4 0x142c07620
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeFilenameC''
namespace f4m_142c07630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeFilenameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeFilenameC_2() { BSFixedString_dtor(&sNativeFilenameC_f); }
}   // namespace f4m_142c07630

// @f4 0x142c07630
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam10NameC''
namespace f4m_142c07640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam10NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam10NameC() { BSFixedString_dtor(&sNativeParam10NameC_f); }
}   // namespace f4m_142c07640

// @f4 0x142c07640
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam11NameC''
namespace f4m_142c07650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam11NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam11NameC() { BSFixedString_dtor(&sNativeParam11NameC_f); }
}   // namespace f4m_142c07650

// @f4 0x142c07650
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam1NameC''
namespace f4m_142c07660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam1NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam1NameC() { BSFixedString_dtor(&sNativeParam1NameC_f); }
}   // namespace f4m_142c07660

// @f4 0x142c07660
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam2NameC''
namespace f4m_142c07670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam2NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam2NameC() { BSFixedString_dtor(&sNativeParam2NameC_f); }
}   // namespace f4m_142c07670

// @f4 0x142c07670
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam3NameC''
namespace f4m_142c07680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam3NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam3NameC() { BSFixedString_dtor(&sNativeParam3NameC_f); }
}   // namespace f4m_142c07680

// @f4 0x142c07680
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam4NameC''
namespace f4m_142c07690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam4NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam4NameC() { BSFixedString_dtor(&sNativeParam4NameC_f); }
}   // namespace f4m_142c07690

// @f4 0x142c07690
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam5NameC''
namespace f4m_142c076a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam5NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam5NameC() { BSFixedString_dtor(&sNativeParam5NameC_f); }
}   // namespace f4m_142c076a0

// @f4 0x142c076a0
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam6NameC''
namespace f4m_142c076b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam6NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam6NameC() { BSFixedString_dtor(&sNativeParam6NameC_f); }
}   // namespace f4m_142c076b0

// @f4 0x142c076b0
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam7NameC''
namespace f4m_142c076c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam7NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam7NameC() { BSFixedString_dtor(&sNativeParam7NameC_f); }
}   // namespace f4m_142c076c0

// @f4 0x142c076c0
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam8NameC''
namespace f4m_142c076d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam8NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam8NameC() { BSFixedString_dtor(&sNativeParam8NameC_f); }
}   // namespace f4m_142c076d0

// @f4 0x142c076d0
// `anonymous namespace'::`dynamic atexit destructor for 'sNativeParam9NameC''
namespace f4m_142c076e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam9NameC_f;
void BSFixedString_dtor(void *object);

void destroy_sNativeParam9NameC() { BSFixedString_dtor(&sNativeParam9NameC_f); }
}   // namespace f4m_142c076e0

// @f4 0x142c076e0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c076f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c076f0

// @f4 0x142c076f0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07700

// @f4 0x142c07700
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07710
