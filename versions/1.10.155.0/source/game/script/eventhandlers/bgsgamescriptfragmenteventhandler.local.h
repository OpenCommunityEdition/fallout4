#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class TESObjectREFR;
template <class T> class BSScrapArray;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace `anonymous-namespace' {

class TopicInfoEventArguments {
public:
    TopicInfoEventArguments(const `anonymous-namespace'::TopicInfoEventArguments &);
    TopicInfoEventArguments(const NiPointer<TESObjectREFR> &, bool, BSScript::IVirtualMachine &);
    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    `anonymous-namespace'::TopicInfoEventArguments & operator=(const `anonymous-namespace'::TopicInfoEventArguments &);
    const NiPointer<TESObjectREFR> spSpeaker;  // 0x0
    const bool HasBeenSaid;  // 0x8
    BSScript::IVirtualMachine & rVM;  // 0x10
};

}  // namespace `anonymous-namespace'
