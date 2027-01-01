#pragma once
#include "bscore/bsscraparray.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripttypetraits.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class TESObjectREFR;

namespace BSScript {
class IVirtualMachine;
class Variable;
}

namespace GameScript {
class SingleActorArgument;
class SingleObjectRefrHandleArgument;
template <class T> class SingleSimpleArgument;
}

#undef BS_FILE
#ifdef BS_ALT_BGSGAMESCRIPTARGUMENTHELPERS   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\BGSGameScriptArgumentHelpers.h"
#else
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\eventhandlers\\../BGSGameScriptArgumentHelpers.h"
#endif

namespace GameScript {

template <class T>
class SingleSimpleArgument {
public:
    SingleSimpleArgument(const SingleSimpleArgument<T> &aOther) : TheValue(aOther.TheValue), rVM(aOther.rVM) {}
    SingleSimpleArgument(T aValue, BSScript::IVirtualMachine &arVM) : TheValue(aValue), rVM(arVM) {}

    bool operator()(BSScrapArray<BSScript::Variable> &arArgs) const {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 52);
        arArgs.SetSize(1);
        arArgs[0] = BSScript::TypeTraits<T>::CreateVarFromValue(TheValue, rVM);
        return true;
    }

private:
    SingleSimpleArgument<T> &operator=(const SingleSimpleArgument<T> &);
    const T TheValue;
    BSScript::IVirtualMachine &rVM;
};

class SingleObjectRefrHandleArgument {
public:
    SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument &aOther);
    SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &apArg, BSScript::IVirtualMachine &arVM);
    bool operator()(BSScrapArray<BSScript::Variable> &arArgs) const;
private:
    SingleObjectRefrHandleArgument &operator=(const SingleObjectRefrHandleArgument &);
    NiPointer<TESObjectREFR> pArg;
    BSScript::IVirtualMachine &rVM;
};

class SingleActorArgument {
public:
    SingleActorArgument(const SingleActorArgument &aOther);
    SingleActorArgument(const NiPointer<TESObjectREFR> &apArg, BSScript::IVirtualMachine &arVM);
    bool operator()(BSScrapArray<BSScript::Variable> &arArgs) const;
private:
    SingleActorArgument &operator=(const SingleActorArgument &);
    NiPointer<TESObjectREFR> pArg;
    BSScript::IVirtualMachine &rVM;
};

}  // namespace GameScript
