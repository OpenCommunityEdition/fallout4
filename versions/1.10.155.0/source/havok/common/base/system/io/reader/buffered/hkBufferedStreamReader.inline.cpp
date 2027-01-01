// The inline functions and templates of headers that the original's compiler wrote out for hkBufferedStreamReader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkBufferedStreamReader;
class __declspec(dllexport) hkSeekableStreamReader;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/buffered/hkbufferedstreamreader.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template char * hkAddByteOffset<char>(char *, __int64);
template char * hkAlignedAllocate<char>(int, int, int);
template void hkAlignedDeallocate<char>(char *);
