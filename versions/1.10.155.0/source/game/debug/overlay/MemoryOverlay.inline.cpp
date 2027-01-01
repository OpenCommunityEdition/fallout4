// The inline functions and templates of headers that the original's compiler wrote out for MemoryOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemMonitorMessage;
class __declspec(dllexport) BSSystemMonitorMessageForceRequestMemAllocCapture;
#endif

#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/win32/bscorememory_win32.inl"
#include "bsmain/setting.h"
#include "bssystemmonitor/bssystemmonitor.h"
#include "bssystemmonitor/bssystemmonitormessage.h"
#endif

#ifdef BETAVERSION
// template SettingT<DPageSettingCollection> const & SettingT<DPageSettingCollection>::operator=(int);
template BSSystemMonitor & BSTSingletonSDM<BSSystemMonitor, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSSystemMonitor & BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstance();
template BSSystemMonitor *& BSTSingletonSDMBase<BSTSDMTraits<BSSystemMonitor, BSTSingletonSDMOpStaticBuffer<BSSystemMonitor>>>::QInstancePtr();
#endif
