// The inline functions and templates of headers that the original's compiler wrote out for hkaSkinningUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkxMeshSection;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"
#include "havok/source/common/scenedata/mesh/hkxvertexanimation.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>(hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<short, hkContainerHeapAllocator> *>(hkArray<short, hkContainerHeapAllocator> **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>(hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::hkArrayBase();
template hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::hkArrayBase();
template hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::~hkArrayBase();
template hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkxMeshSection>::operator=(hkxMeshSection *);
template hkArray<short, hkContainerHeapAllocator> *& hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::operator[](int);
template hkaMeshBinding::Mapping & hkArrayBase<hkaMeshBinding::Mapping>::operator[](int);
template hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::operator[](int);
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkaMeshBinding::Mapping>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::clear();
template void hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::getCapacity() const;
template int hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::getSize() const;
template int hkArrayBase<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>>::getSize() const;
template void hkArray<short, hkContainerHeapAllocator>::insertAt(int, short const *, int);
template void hkArray<hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
#endif
