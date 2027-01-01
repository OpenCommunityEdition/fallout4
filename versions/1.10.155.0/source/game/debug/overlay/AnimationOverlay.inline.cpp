// The inline functions and templates of headers that the original's compiler wrote out for AnimationOverlay.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) Setting;
struct __declspec(dllexport) hkbNodeInfo;
class __declspec(dllexport) hkbNode;
class __declspec(dllexport) hkbBehaviorGraph;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template unsigned int ArrayPartitionRecursive<BSFixedString, int (BSFixedString const &, BSFixedString const &), BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &, int (&)(BSFixedString const &, BSFixedString const &), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSFixedString, int (BSFixedString const &, BSFixedString const &), BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &, int (&)(BSFixedString const &, BSFixedString const &), unsigned int, unsigned int);
template void QuickSort<BSFixedString, int (BSFixedString const &, BSFixedString const &), BSTArrayHeapAllocator>(BSTArray<BSFixedString, BSTArrayHeapAllocator> &, int (&)(BSFixedString const &, BSFixedString const &));
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> & BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::operator=(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &);
template BSTPoint2Base<unsigned int> & BSTPoint2Base<unsigned int>::operator=(BSTPoint2Base<unsigned int> const &);
template hkbNodeInfo *const & hkArrayBase<hkbNodeInfo *>::operator[](int) const;
template void BSTArray<BSFixedString, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template unsigned int hkFlags<hkbNodeInfo::Flags, signed char>::anyIsSet(signed char) const;
#endif
