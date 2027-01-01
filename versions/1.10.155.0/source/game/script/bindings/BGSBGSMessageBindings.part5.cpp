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
