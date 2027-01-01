#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class TESObjectREFR;
template <class T> class BSScrapArray;
namespace BSScript { class IVirtualMachine; class Variable; }
namespace GameScript { class SingleActorArgument; class SingleObjectRefrHandleArgument; template <class T> class SingleSimpleArgument; }

namespace GameScript {

template <class T>
class SingleSimpleArgument {
public:
    SingleSimpleArgument(const GameScript::SingleSimpleArgument<T> & aOther);
    SingleSimpleArgument(T aValue, BSScript::IVirtualMachine & arVM);
    bool operator()(BSScrapArray<BSScript::Variable> & arArgs) const;
private:
    GameScript::SingleSimpleArgument<T> & operator=(const GameScript::SingleSimpleArgument<T> &);
    const T TheValue;
    BSScript::IVirtualMachine & rVM;
};

class SingleObjectRefrHandleArgument {
public:
    SingleObjectRefrHandleArgument(const GameScript::SingleObjectRefrHandleArgument & aOther);
    SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> & apArg, BSScript::IVirtualMachine & arVM);
    bool operator()(BSScrapArray<BSScript::Variable> & arArgs) const;
private:
    GameScript::SingleObjectRefrHandleArgument & operator=(const GameScript::SingleObjectRefrHandleArgument &);
    NiPointer<TESObjectREFR> pArg;  // 0x0
    BSScript::IVirtualMachine & rVM;  // 0x8
};

class SingleActorArgument {
public:
    SingleActorArgument(const GameScript::SingleActorArgument & aOther);
    SingleActorArgument(const NiPointer<TESObjectREFR> & apArg, BSScript::IVirtualMachine & arVM);
    bool operator()(BSScrapArray<BSScript::Variable> & arArgs) const;
private:
    GameScript::SingleActorArgument & operator=(const GameScript::SingleActorArgument &);
    NiPointer<TESObjectREFR> pArg;  // 0x0
    BSScript::IVirtualMachine & rVM;  // 0x8
};

}  // namespace GameScript
