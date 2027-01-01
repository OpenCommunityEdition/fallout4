// The inline functions and templates of headers that the original's compiler wrote out for MemoryOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstsingleton.h"
#include "bssystemmonitor/bssystemmonitor.h"
#endif

#ifdef BETAVERSION
template BSSystemMonitor & BSTSingletonSDM<BSSystemMonitor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSSystemMonitor & BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstance();
template BSSystemMonitor *& BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstancePtr();
#endif
