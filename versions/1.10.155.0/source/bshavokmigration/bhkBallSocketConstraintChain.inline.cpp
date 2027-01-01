// The inline functions and templates of headers that the original's compiler wrote out for bhkBallSocketConstraintChain.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpBallSocketChainData;
class __declspec(dllexport) hkConstraintChainCinfo;
class __declspec(dllexport) bhkBallSocketConstraintChain;
class __declspec(dllexport) bhkConstraintChain;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
// template void hkArrayUtil::construct<hkpBallSocketChainData::ConstraintInfo>(hkpBallSocketChainData::ConstraintInfo *, int, hkTrait::TraitBool<0>);
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkpBallSocketChainData::ConstraintInfo>(hkpBallSocketChainData::ConstraintInfo *, int, hkTrait::TraitBool<0>);
#endif
#ifndef BETAVERSION
template hkpBallSocketChainData::ConstraintInfo & hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::operator[](int);
#endif
#ifndef BETAVERSION
template hkResult hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::_reserve(hkMemoryAllocator &, int);
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::_setSize(hkMemoryAllocator &, int);
#endif
#ifndef BETAVERSION
template hkpBallSocketChainData::ConstraintInfo * hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::begin();
#endif
#ifndef BETAVERSION
template void hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::copy(hkpBallSocketChainData::ConstraintInfo *, hkpBallSocketChainData::ConstraintInfo const *, int);
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::getCapacity() const;
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::getSize() const;
#endif
#ifndef BETAVERSION
template void hkArray<hkpBallSocketChainData::ConstraintInfo, hkContainerHeapAllocator>::setSize(int);
#endif
#endif
