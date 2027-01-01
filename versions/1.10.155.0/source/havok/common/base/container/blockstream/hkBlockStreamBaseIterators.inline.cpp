// The inline functions and templates of headers that the original's compiler wrote out for hkBlockStreamBaseIterators.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { struct __declspec(dllexport) Block; }
class __declspec(dllexport) hkCriticalSection;
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
namespace hkBlockStreamBase { class __declspec(dllexport) Consumer; }
namespace hkBlockStreamBase { class __declspec(dllexport) Reader; }

#include "havok/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hkBlockStreamBase::Block const * hkAddByteOffsetConst<hkBlockStreamBase::Block>(hkBlockStreamBase::Block const *, __int64);
