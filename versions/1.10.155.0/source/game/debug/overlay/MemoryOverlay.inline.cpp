// The inline functions and templates of headers that the original's compiler wrote out for MemoryOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemMonitorMessage;
#endif

#ifdef BETAVERSION
#include "bscore/bstarrayalg.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "bssystemmonitor/bssystemmonitormessage.h"
#endif

#ifdef BETAVERSION
template BSSystemMonitor & BSTSingletonSDM<BSSystemMonitor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSSystemMonitor & BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstance();
template BSSystemMonitor *& BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstancePtr();
#endif
