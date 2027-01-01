// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSoundDescriptorFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"

template GameScript::SoundCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::Destroy(GameScript::SoundCallbackMgr *);
template void BSTSingletonSDM<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::InitSDM();
template void BSTSingletonSDM<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::QBuffer();
