#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>
#include <functional>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <utility>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14145ee90
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()   bgsgamescriptbasiceventhandler.cpp:413
namespace f4m_14145eea0 {
extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        // move assignment swaps type and value with the temporary, whose destructor (Cleanup) then releases the old value
        Variable& operator=(Variable&& arOther)
        {
            std::swap(arOther.kType, kType);
            std::swap(arOther.kValue.p, kValue.p);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);
        void Cleanup();

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

// TESForm::As<Actor>() as the image inlines it (form type 0x41 = ACHR)
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// BSScript::Internal::CreateVarFromValue<Actor> / <BGSMod::Attachment::Mod> (no decorated names in the shared symbol map)
BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(BGSMod::Attachment::Mod* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

inline const BSScript::Variable& GetNoneVar()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(QNoneValue_2_destroy_noneVar);
    }
    return DAT_145a69250;
}

// stand-in for the event the handler forwards (the actor and the mod)
struct ModEvent_14145eea0
{
    TESObjectREFR* pActor;              // 00
    BGSMod::Attachment::Mod* pMod;      // 08
};

// stand-in for BGSGameScriptBasicEventHandler (only the VM it keeps)
struct Handler_14145eea0
{
    uint8_t pad00[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// closure of <lambda_a7f34831f1a4f8719fb3c49ce8627133> (captures &aEvent, this)
struct Closure_14145eea0
{
    const ModEvent_14145eea0* pEvent;
    Handler_14145eea0* pThis;
};

// src: PC_PDB_2019 0x14145eea0
// <lambda_a7f34831f1a4f8719fb3c49ce8627133>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool lambda_a7f34831_op_call(const Closure_14145eea0* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[0] = GetNoneVar();
    }
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_2(apClosure->pEvent->pMod, *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    return true;
}
}   // namespace f4m_14145eea0

// @f4 0x14145f020
// <lambda_0bc91e0ed7f0805edf36c7aa85993e84>::operator()   bgsgamescriptbasiceventhandler.cpp:523
namespace f4m_14145f030 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

// BSScript::Internal::CreateVarFromValue<Actor>
BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void QNoneValue_2_destroy_noneVar();

// stand-in for the event the handler forwards (two references)
struct ActorPairEvent_14145f030
{
    TESObjectREFR* pRef00;   // 00
    TESObjectREFR* pRef08;   // 08
};

// stand-in for the owner whose virtual machine the lambda uses
struct EventHandlerOwner_14145f030
{
    uint8_t pad000[0x218];
    BSScript::IVirtualMachine* pVM;   // 218
};

// the lambda's closure: captures the event and the owner by reference
struct EventArgsLambda_14145f030
{
    bool lambda_0bc91e0e_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

    const ActorPairEvent_14145f030& rEvent;
    EventHandlerOwner_14145f030& rOwner;
};

// src: PC_PDB_2019 0x14145f030 (lambda in BGSGameScriptBasicEventHandler.cpp)
bool EventArgsLambda_14145f030::lambda_0bc91e0e_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);

    TESObjectREFR* pRef0 = rEvent.pRef08;
    if (pRef0 && AsActor(pRef0))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(pRef0), *rOwner.pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(QNoneValue_2_destroy_noneVar);
        }
        arArgs[0] = DAT_145a69250;
    }

    TESObjectREFR* pRef1 = rEvent.pRef00;
    if (pRef1 && AsActor(pRef1))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(pRef1), *rOwner.pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(QNoneValue_2_destroy_noneVar);
        }
        arArgs[1] = DAT_145a69250;
    }
    return true;
}
}   // namespace f4m_14145f030
