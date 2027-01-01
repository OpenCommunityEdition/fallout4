#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class T> class BSScrapArray;

namespace BSScript {
class IVirtualMachine;
class Variable;
}

namespace {

class TopicInfoEventArguments {
public:
    TopicInfoEventArguments(const NiPointer<TESObjectREFR> &aspSpeaker, bool aHasBeenSaid, BSScript::IVirtualMachine &arVM)
        : spSpeaker(aspSpeaker), HasBeenSaid(aHasBeenSaid), rVM(arVM) {}

    TopicInfoEventArguments(const TopicInfoEventArguments &aOther)
        : spSpeaker(aOther.spSpeaker), HasBeenSaid(aOther.HasBeenSaid), rVM(aOther.rVM) {}

    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    TopicInfoEventArguments &operator=(const TopicInfoEventArguments &);
    const NiPointer<TESObjectREFR> spSpeaker;
    const bool HasBeenSaid;
    BSScript::IVirtualMachine &rVM;
};

}  // namespace
