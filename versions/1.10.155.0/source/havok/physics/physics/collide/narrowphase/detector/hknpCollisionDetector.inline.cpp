// The inline functions and templates of headers that the original's compiler wrote out for hknpCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) Consumer; }

#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncacheutils.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"

void (*phknpCollisionCacheUtils_getLeafShapeKeys)(const hknpCollisionCache *, unsigned int *, unsigned int *) = &hknpCollisionCacheUtils::getLeafShapeKeys;
template hknpCollisionCache const * hkBlockStream<hknpCollisionCache>::Consumer::access();
template hknpCollisionCache const * hkBlockStream<hknpCollisionCache>::Reader::advanceAndAccessNext(hknpCollisionCache const *__restrict);
template hknpCollisionCache const * hkBlockStream<hknpCollisionCache>::Consumer::consumeAndAccessNext(int);
template hknpCollisionCache const * hkBlockStream<hknpCollisionCache>::Consumer::consumeAndAccessNext(hknpCollisionCache const *__restrict);
template void hkBlockStream<hknpCollisionCache>::Consumer::setToRange(hkThreadLocalBlockStreamAllocator *, hkBlockStream<hknpCollisionCache> *, hkBlockStream<hknpCollisionCache> *, hkBlockStreamBase::Range const *);
template hknpCollisionCache * hkBlockStream<hknpCollisionCache>::Writer::write16(hknpCollisionCache const *__restrict);
template hknpCollisionCache * hkBlockStream<hknpCollisionCache>::Writer::write16(hknpCollisionCache const *__restrict, int);
