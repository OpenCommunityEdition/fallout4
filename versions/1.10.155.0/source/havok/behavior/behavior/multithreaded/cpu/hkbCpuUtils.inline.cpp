// The inline functions and templates of headers that the original's compiler wrote out for hkbCpuUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbClipGenerator;
class __declspec(dllexport) hkbScriptGenerator;
class __declspec(dllexport) hkbTransitionEffect;

#include "havok/behavior/behavior/generator/script/hkbscriptgenerator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayBase<short>::removeAt(int);
