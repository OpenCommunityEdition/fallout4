// The inline functions and templates of headers that the original's compiler wrote out for DebugTextExteriorLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#endif

#ifdef BETAVERSION
template BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy>::BSAutoLock(BSReadWriteLock *);
#endif
