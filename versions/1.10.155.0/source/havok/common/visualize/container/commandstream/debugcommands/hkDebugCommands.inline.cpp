// The inline functions and templates of headers that the original's compiler wrote out for hkDebugCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkEmptyDebugCommand;
class __declspec(dllexport) hkDebugDisplayProcess;

#include "havok/common/base/object/hksingleton.h"
#include "havok/common/visualize/container/commandstream/debugcommands/hkdebugcommands.h"
#include "havok/common/visualize/hkdebugdisplay.h"
#include "havok/common/visualize/process/hkdebugdisplayprocess.h"
#include "havok/source/common/base/object/hksingleton.h"

template hkDebugDisplay & hkSingleton<hkDebugDisplay>::getInstance();
