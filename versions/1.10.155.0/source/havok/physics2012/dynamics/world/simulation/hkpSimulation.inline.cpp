// The inline functions and templates of headers that the original's compiler wrote out for hkpSimulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#endif

#ifdef BETAVERSION
template hkAabbUint32 * hkAllocateStack<hkAabbUint32>(int, char const *);
template void hkDeallocateStack<hkAabbUint32>(hkAabbUint32 *, int);
template void hkMemUtil::memCpyOneAligned<32, 16>(void *, void const *);
#endif
