// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSSoundDescriptorFormBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSoundHandle;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"

template GameScript::SoundCallbackMgr * BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::Create();
template void BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::Destroy(GameScript::SoundCallbackMgr *);
template void BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::InitSDM();
template bool BSScript::SelfTraits<BGSSoundDescriptorForm>::IsValid(BGSSoundDescriptorForm *&);
template void BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::KillSDM();
template void * BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::QBuffer();
template BGSSoundDescriptorForm * BSScript::SelfTraits<BGSSoundDescriptorForm>::TypeToPointer(BGSSoundDescriptorForm *&);
