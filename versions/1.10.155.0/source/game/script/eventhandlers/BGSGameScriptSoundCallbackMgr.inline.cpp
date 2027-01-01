// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptSoundCallbackMgr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.local.h"

template BSTSingletonSDM<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>();
template BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>();
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SoundMgrInternal::WaitingOnSoundScripts *);
