// The inline functions and templates of headers that the original's compiler wrote out for DebugTextMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#endif

#ifdef BETAVERSION
template void BSSwap<BSSpinLock *>(BSSpinLock *&, BSSpinLock *&);
template BSSpinLock *&& std::move<BSSpinLock *&>(BSSpinLock *&);
template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> & BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::operator=(BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy> &&);
#endif
