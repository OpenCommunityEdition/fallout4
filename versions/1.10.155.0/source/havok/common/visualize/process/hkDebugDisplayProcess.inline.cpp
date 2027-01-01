// The inline functions and templates of headers that the original's compiler wrote out for hkDebugDisplayProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkProcess;
class __declspec(dllexport) hkDebugDisplayHandler;
class __declspec(dllexport) hkDebugDisplayProcess;

#include "havok/common/base/object/hksingleton.h"
#include "havok/common/visualize/hkdebugdisplayhandler.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/common/visualize/process/hkdebugdisplayprocess.h"
#include "havok/source/common/base/object/hksingleton.h"

template hkProcessFactory & hkSingleton<hkProcessFactory>::getInstance();
