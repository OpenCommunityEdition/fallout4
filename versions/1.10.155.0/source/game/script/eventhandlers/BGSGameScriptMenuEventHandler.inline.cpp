// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptMenuEventHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/ui.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.h"

template BSTSingletonSDM<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>::BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>::BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>();
template BSTEventSink<TutorialEvent>::~BSTEventSink<TutorialEvent>();
template BSTSingletonSDM<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>::~BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>::~BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>();
template GameScript::MenuEventHandler *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer<GameScript::MenuEventHandler>>>::QInstancePtr();
template void BSTEventSource<TutorialEvent>::RegisterSink(BSTEventSink<TutorialEvent> *);
template void BSTEventSource<TutorialEvent>::UnregisterSink(BSTEventSink<TutorialEvent> *);
