#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class TESObjectREFR;
template <class T> class BSScrapArray;

namespace BSScript {
class IVirtualMachine;
class Variable;
}

namespace {

class TopicInfoEventArguments {
public:
    TopicInfoEventArguments(const TopicInfoEventArguments &);
    TopicInfoEventArguments(const NiPointer<TESObjectREFR> &, bool, BSScript::IVirtualMachine &);
    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    TopicInfoEventArguments &operator=(const TopicInfoEventArguments &);
    const NiPointer<TESObjectREFR> spSpeaker;
    const bool HasBeenSaid;
    BSScript::IVirtualMachine &rVM;
};

}  // namespace
