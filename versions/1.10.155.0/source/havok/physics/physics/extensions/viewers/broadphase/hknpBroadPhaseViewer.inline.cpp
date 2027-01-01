// The inline functions and templates of headers that the original's compiler wrote out for hknpBroadPhaseViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkDisplayAABB;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/shape/hkdisplayaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template hkDisplayAABB * hkAllocateStack<hkDisplayAABB>(int, char const *);
template void hkDeallocateStack<hkDisplayAABB>(hkDisplayAABB *, int);
template hkFixedArray<hkDisplayAABB>::hkFixedArray();
template hkLocalBuffer<hkDisplayAABB>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkDisplayAABB *>::hkPadSpu();
template hkLocalBuffer<hkDisplayAABB>::~hkLocalBuffer();
template void hkPadSpu<hkDisplayAABB *>::operator=(hkDisplayAABB *);
template hkDisplayAABB & hkFixedArray<hkDisplayAABB>::operator[](int);
template hkPadSpu<hkDisplayAABB *>::operator hkDisplayAABB *() const;
template hkDisplayAABB * hkPadSpu<hkDisplayAABB *>::val() const;
#endif
