#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include <memory>
#include <new>
#include "BSTArray.h"
#include <stdlib.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <utility>
#include "Setting.h"

// @f4 0x141309200
// <lambda_74a5677d8445429941d293114f04ff81>::operator()   bgsgamescriptfragmenteventhandler.cpp:270
namespace f4m_141309210 {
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

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> / <Actor> (no decorated names in the shared symbol map)
BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor* apValue, BSScript::IVirtualMachine& arVM);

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

// stand-in for the event the handler forwards (two references)
struct FragmentEvent_141309210
{
    TESObjectREFR* pRef;     // 00
    TESObjectREFR* pActor;   // 08
};

// stand-in for BGSGameScriptFragmentEventHandler (only the VM it keeps)
struct Handler_141309210
{
    uint8_t pad00[0x60];
    BSScript::IVirtualMachine* pVM;   // 60
};

// closure of <lambda_74a5677d8445429941d293114f04ff81> (captures &aEvent, this)
struct Closure_141309210
{
    const FragmentEvent_141309210* pEvent;
    Handler_141309210* pThis;
};

// src: PC_PDB_2019 0x141309210
// <lambda_74a5677d8445429941d293114f04ff81>::operator()(BSScrapArray<BSScript::Variable>& arArgs)
bool lambda_74a5677d_op_call(const Closure_141309210* apClosure, BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs)
{
    AutoMemContext kContext(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue(apClosure->pEvent->pRef, *apClosure->pThis->pVM);
        arArgs[0] = static_cast<BSScript::Variable&&>(kVar);
    }
    TESObjectREFR* pRef = apClosure->pEvent->pActor;
    if (pRef && AsActor(pRef))
    {
        BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_2(static_cast<Actor*>(pRef), *apClosure->pThis->pVM);
        arArgs[1] = static_cast<BSScript::Variable&&>(kVar);
    }
    else
    {
        arArgs[1] = GetNoneVar();
    }
    return true;
}
}   // namespace f4m_141309210
