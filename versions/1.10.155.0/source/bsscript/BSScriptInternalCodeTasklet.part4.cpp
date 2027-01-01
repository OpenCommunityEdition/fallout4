#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <utility>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"

// @f4 0x14277b740
// <lambda_14bc8f35ebd88d5bb2deba19bd34df54>::operator()   bsscriptinternalcodetasklet.cpp:2163
namespace f4m_14277b750 {
// Compares two script variables captured by a BSScriptInternalCodeTasklet lambda.

struct BSScriptStruct;

struct BSScriptVariable {
    struct ComplexTypeInfo {
        unsigned int variableIndex; // src: reasoned
    };
    union {
        ComplexTypeInfo* pComplexTypeInfo;
        unsigned int eRawType;
    } VarType;
    unsigned __int64 uiValue;
};

struct StructSmartPointer {
    BSScriptStruct* pPtr;
};

struct BSScriptStruct {
    volatile long uiRefCount;
    BSSpinLock StructLock;
    void* pType;
    unsigned char bConstructed;
    unsigned char bValid;
};

extern "C" {
StructSmartPointer* BSScript_Variable_AsStructReference(BSScriptVariable* var);
int BSScript_TypeInfo_GetRawType(BSScriptVariable* var);
int Internal_CodeTasklet_CompareVariables(void* tasklet, BSScriptVariable* var, const BSScriptVariable* other);
void BSScript_Struct_dtor(BSScriptStruct* self);
void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);
void MemoryManager_Deallocate(void* manager, void* memory, bool zero);
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
}

// src: PC_PDB_2019 0x14277b750 (real symbol <lambda_14bc8f35ebd88d5bb2deba19bd34df54>::operator(), BSScriptInternalCodeTasklet.obj;
// un-nameable static-lambda operator, so a reasoned name is used)
bool CompareBSScriptVariables(const BSScriptVariable* arVar, BSScriptVariable* a2)
{
    StructSmartPointer* ref = BSScript_Variable_AsStructReference(a2);
    BSScriptStruct* pPtr = nullptr;
    if (ref->pPtr != nullptr) {
        pPtr = ref->pPtr;
        _InterlockedIncrement(&pPtr->uiRefCount);
    }
    if (pPtr == nullptr)
        goto notFound;

    pPtr->StructLock.Lock();

    BSScriptVariable* compared = (BSScriptVariable*)pPtr
        + (unsigned __int64)arVar->VarType.pComplexTypeInfo->variableIndex + 2;

    int rawType = 0;
    bool equal = (*(const unsigned char*)arVar->uiValue != 0
                  && ((rawType = BSScript_TypeInfo_GetRawType(compared)) == 0
                      || (((unsigned int)(compared->VarType.eRawType - 11) <= 6
                            || (compared->VarType.eRawType >= 0x12
                                && (compared->VarType.eRawType & 1) != 0)
                            || rawType == 1
                            || (unsigned int)(rawType - 6) <= 1)
                          && compared->uiValue == 0)))
                 || Internal_CodeTasklet_CompareVariables(arVar[1].VarType.pComplexTypeInfo, compared,
                                  (const BSScriptVariable*)arVar[1].uiValue) == 0;

    pPtr->StructLock.Unlock();

    if (_InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        BSScript_Struct_dtor(pPtr);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, pPtr, false);
    }
    return equal;

notFound:
    return false;
}
}   // namespace f4m_14277b750

// @f4 0x142786c10
// BSScript::Internal::CachedErrorMessageImpl<<lambda_df72233bb555817fc5d61a5aef375967> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_142786c20 {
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
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_df72233b_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_33(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_df72233b_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_142786c20

// @f4 0x1427870b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_f096702f25223fa3b599c8bf13f939fd> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_1427870c0 {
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
extern void QEmptyString_2_destroy_empty_2();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_f096702f_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg_36(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_f096702f_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_1427870c0
