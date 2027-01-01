// The inline functions and templates of headers that the original's compiler wrote out for BGSAnimAudioStateManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy>::BSAutoLock(BSSpinLock *);
template TESObjectWEAP * BGSObjectInstanceT<TESObjectWEAP>::operator->() const;
template TESObjectWEAP * BGSObjectInstanceT<TESObjectWEAP>::QObject() const;
