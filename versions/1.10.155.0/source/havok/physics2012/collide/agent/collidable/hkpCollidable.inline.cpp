// The inline functions and templates of headers that the original's compiler wrote out for hkpCollidable.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#endif

#ifdef BETAVERSION
template hkAabbUint32 * hkAllocateChunk<hkAabbUint32>(int, int);
template void hkDeallocateChunk<hkAabbUint32>(hkAabbUint32 *, int, int);
#endif
