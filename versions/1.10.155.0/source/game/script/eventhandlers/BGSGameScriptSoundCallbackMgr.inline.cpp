// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptSoundCallbackMgr.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.local.h"

template BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SoundMgrInternal::WaitingOnSoundScripts *);
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>::~BSTSingletonSDMOpStaticBuffer();
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::operator==(GameScript::SoundMgrInternal::WaitingOnSoundScripts const *) const;
template bool BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::operator!=(GameScript::SoundMgrInternal::WaitingOnSoundScripts const *) const;
template GameScript::SoundMgrInternal::WaitingOnSoundScripts * BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template GameScript::SoundMgrInternal::WaitingOnSoundScripts * BSTSmartPointerIntrusiveRefCount<GameScript::SoundMgrInternal::WaitingOnSoundScripts>::Acquire(GameScript::SoundMgrInternal::WaitingOnSoundScripts *);
template GameScript::SoundCallbackMgr & BSTSingletonSDM<GameScript::SoundCallbackMgr, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template GameScript::SoundCallbackMgr & BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::QInstance();
template GameScript::SoundCallbackMgr *& BSTSingletonSDMBase<BSTSDMTraits<GameScript::SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::SoundCallbackMgr>>>::QInstancePtr();
template void BSTSmartPointerIntrusiveRefCount<GameScript::SoundMgrInternal::WaitingOnSoundScripts>::Release(GameScript::SoundMgrInternal::WaitingOnSoundScripts *);
