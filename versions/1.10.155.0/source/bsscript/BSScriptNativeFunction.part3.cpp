#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"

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
