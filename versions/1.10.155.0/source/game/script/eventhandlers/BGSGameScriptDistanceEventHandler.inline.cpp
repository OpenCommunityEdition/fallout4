// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptDistanceEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.local.h"

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[24]>(char const (&)[24], BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[97]>(char const (&)[97], BSScript::ErrorLogger::Severity) const;
template GameScript::Internal::DistanceEventData::EventType && std::forward<GameScript::Internal::DistanceEventData::EventType>(GameScript::Internal::DistanceEventData::EventType &);
template BSTSingletonSDM<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>::BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>();
template BSTSingletonSDM<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>::~BSTSingletonSDMBase<BSTSDMTraits<GameScript::DistanceEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>::~BSTSingletonSDMOpStaticBuffer<GameScript::DistanceEventHandler>();
