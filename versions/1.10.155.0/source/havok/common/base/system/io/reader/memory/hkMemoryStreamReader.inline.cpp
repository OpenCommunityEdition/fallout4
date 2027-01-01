// The inline functions and templates of headers that the original's compiler wrote out for hkMemoryStreamReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMemoryStreamReader;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/system/io/reader/memory/hkmemorystreamreader.h"
#include "havok/source/common/base/system/io/reader/memory/hkmemorystreamreader.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
