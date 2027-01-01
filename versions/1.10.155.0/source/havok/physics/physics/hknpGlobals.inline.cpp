// The inline functions and templates of headers that the original's compiler wrote out for hknpGlobals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpGlobals;
#ifdef BETAVERSION
struct __declspec(dllexport) hkSingletonInitNode;
#endif

#include "havok/common/base/object/hksingleton.h"
#include "havok/physics/physics/hknpglobals.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/physics/physics/hknpglobals.h"

template hkSingleton<hknpGlobals>::hkSingleton();
