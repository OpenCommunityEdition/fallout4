#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <utility>
#include "Setting.h"
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x14145ea40
// <lambda_2f5dbdab527b375862b772755a0f8758>::operator()   bgsgamescriptbasiceventhandler.cpp:299
namespace f4m_14145ea50 {
extern __declspec(thread) int32_t etMemContextS;

class Actor : public TESForm
{
};

namespace BSScript
{
    struct TypeInfo
    {
        uint64_t raw;
    };

    union VariableValue
    {
        uint64_t raw;
        void* ptr;
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }
        void InitNone()
        {
            varType.raw = 0;
            value.raw = 0;
            *reinterpret_cast<uint32_t*>(&varType) = 0;
        }
        void CopyFrom(const Variable& other) { Assign(other); }
        void Swap(Variable& other)
        {
            TypeInfo tmpType = varType;
            varType = other.varType;
            other.varType = tmpType;

            uint64_t tmpVal = value.raw;
            value.raw = other.value.raw;
            other.value.raw = tmpVal;
        }

        TypeInfo varType;
        VariableValue value;

    private:
        void Cleanup();
        void Assign(const Variable& other);
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct EventHandlerInfo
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    void* vmHandle;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor* actor, void* vmHandle);
extern "C" int atexit(void (*fn)(void));
extern "C" void QNoneValue_2_destroy_noneVar(void);
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;

struct EventCallback
{
    TESForm** formRef;
    EventHandlerInfo* handlerInfo;

    bool lambda_2f5dbdab_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

// src: PC_PDB_2019 0x14145ea50
bool EventCallback::lambda_2f5dbdab_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    arArgs.SetSize(1);

    TESForm* form = *formRef;
    Actor* actor = 0;
    if (form != 0)
    {
        actor = (form->cFormType == 0x41) ? static_cast<Actor*>(form) : 0;
    }
    if (actor != 0)
    {
        BSScript::Variable createdVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(form), handlerInfo->vmHandle);
        createdVar.Swap(arArgs[0]);
    }
    else
    {
        if ((DAT_145a69260 & 1) == 0)
        {
            DAT_145a69250.InitNone();
            DAT_145a69260 |= 1;
            atexit(&QNoneValue_2_destroy_noneVar);
        }
        arArgs[0].CopyFrom(DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_14145ea50

// @f4 0x141460740
// <lambda_5afbf860ec49fc8d226dbeba84d63424>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141460750 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5afbf860_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141460750

// @f4 0x1414617f0
// <lambda_680ea244a13d96af653e6c44166dfcf3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141461800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_680ea244_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141461800

// @f4 0x14146b360
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b370 {
// src: reasoned name

extern unsigned char DAT_143823ae0[];

void* std_Func_impl_Target_type_15()
{
    return DAT_143823ae0;
}
}   // namespace f4m_14146b370

// @f4 0x14146b370
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b380 {
// src: reasoned name

extern unsigned char DAT_1438239e0[];

void* std_Func_impl_Target_type_16()
{
    return DAT_1438239e0;
}
}   // namespace f4m_14146b380

// @f4 0x14146b380
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b390 {
// src: reasoned name

extern unsigned char DAT_143823a20[];

void* std_Func_impl_Target_type_17()
{
    return DAT_143823a20;
}
}   // namespace f4m_14146b390
