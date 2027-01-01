// The inline functions and templates of headers that the original's compiler wrote out for hkcdStaticMeshTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdStaticTree { class __declspec(dllexport) DynamicStorage5; }

#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/source/common/base/container/array/hkarray.h"

template int hkcdStaticMeshTreeBase::arraySizeInBytes<unsigned char>(hkArrayBase<unsigned char> const &);
template int hkcdStaticMeshTreeBase::arraySizeInBytes<hkcdStaticMeshTreeBase::Connectivity::SectionHeader>(hkArrayBase<hkcdStaticMeshTreeBase::Connectivity::SectionHeader> const &);
template bool hkcdStaticTree::Filtering<1>::computeFilter<hkcdStaticMeshTreeBase>(hkcdStaticMeshTreeBase const &, unsigned int *);
template hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>::DynamicStorage(hkFinishLoadedObjectFlag);
template hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Tree(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticMeshTreeBase::Primitive, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticTree::Codec3Axis5>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdStaticMeshTreeBase::Section>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkcdStaticMeshTreeBase::Connectivity::SectionHeader const & hkArrayBase<hkcdStaticMeshTreeBase::Connectivity::SectionHeader>::operator[](int) const;
template unsigned char const * hkArrayBase<unsigned char>::begin() const;
template int hkcdStaticTree::Filtering<2>::get(unsigned int const *, int);
template int hkArrayBase<hkcdStaticMeshTreeBase::Connectivity::SectionHeader>::getSize() const;
template void hkcdStaticTree::Filtering<2>::set(unsigned int *, int, int);
