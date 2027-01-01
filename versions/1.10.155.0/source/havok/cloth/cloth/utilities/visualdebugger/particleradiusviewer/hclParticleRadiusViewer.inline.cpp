// The inline functions and templates of headers that the original's compiler wrote out for hclParticleRadiusViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclParticleRadiusViewer;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/particleradiusviewer/hclparticleradiusviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#endif

#ifdef BETAVERSION
template hkDisplayGeometry ** hkMemoryAllocator::_bufAlloc<hkDisplayGeometry *>(int &);
template void hkArrayUtil::construct<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkTrait::TraitBool<1>);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::hkArray(int);
template hclSimClothData::ParticleData const & hkArrayBase<hclSimClothData::ParticleData>::operator[](int) const;
template void hkArrayBase<hkDisplayGeometry *>::_setDataUnchecked(hkDisplayGeometry **, int, int);
#endif
