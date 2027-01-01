// The inline functions and templates of headers that the original's compiler wrote out for hkHardwareInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkHardwareInfo;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/system/hardware/hkhardwareinfo.h"
#include "havok/source/common/base/object/hksingleton.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkSingleton<hkHardwareInfo>::hkSingleton();
