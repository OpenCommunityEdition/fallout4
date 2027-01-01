// The inline functions and templates of headers that the original's compiler wrote out for BSProceduralGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSProceduralGeometry { class __declspec(dllexport) Geometry; }
namespace BSProceduralGeometry { namespace Lightning { class __declspec(dllexport) Instance; } }
class __declspec(dllexport) BSShaderProperty;

#include <memory>
#include <new>
#include <xmemory0>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::ConstructItems<BSProceduralGeometry::Lightning::Instance::BranchInfo const &>(unsigned int, unsigned int, BSProceduralGeometry::Lightning::Instance::BranchInfo const &);
template BSLightingShaderProperty * std::addressof<BSLightingShaderProperty>(BSLightingShaderProperty &);
template BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::BSTArrayConstIterator(BSProceduralGeometry::Lightning::Instance::BranchInfo const *);
template BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::BSTArrayIterator(BSProceduralGeometry::Lightning::Instance::BranchInfo *);
template std::_Unique_ptr_base<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>, 1>::_Unique_ptr_base(BSLightingShaderProperty *);
template std::default_delete<BSLightingShaderProperty>::default_delete();
template std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::unique_ptr(BSLightingShaderProperty *);
template BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::~BSTArrayConstIterator();
template BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::~BSTArrayIterator();
template std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::~unique_ptr();
template bool BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::operator!=(BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> const &) const;
template BSProceduralGeometry::Lightning::Instance::BranchInfo & BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLightingShaderProperty * std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::operator->() const;
template BSProceduralGeometry::Lightning::Instance::BranchInfo const & BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::operator*() const;
template BSProceduralGeometry::Lightning::Instance::BranchInfo & BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::operator*() const;
template BSLightingShaderProperty & std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::operator*() const;
template BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> & BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::operator++();
template BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> & BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo>::operator++();
template void std::default_delete<BSLightingShaderProperty>::operator()(BSLightingShaderProperty *) const;
template unsigned int BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::Add(BSProceduralGeometry::Lightning::Instance::BranchInfo const &);
template unsigned int BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::QAllocSize() const;
template struct Emit<BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator> & (BSProceduralGeometry::Lightning::Instance::*)(), &BSProceduralGeometry::Lightning::Instance::QBranches>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint3> (BSProceduralGeometry::Geometry::*)() const, &BSProceduralGeometry::Geometry::QNormals>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint2> & (BSProceduralGeometry::Geometry::*)() const, &BSProceduralGeometry::Geometry::QTexCoords>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiColorA> & (BSProceduralGeometry::Geometry::*)() const, &BSProceduralGeometry::Geometry::QVertColors>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint3> & (BSProceduralGeometry::Geometry::*)() const, &BSProceduralGeometry::Geometry::QVerts>;
template bool BSTArray<unsigned short, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::_Delete();
template BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSProceduralGeometry::Lightning::Instance::BranchInfo> BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::end() const;
template BSLightingShaderProperty * std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::get() const;
template std::default_delete<BSLightingShaderProperty> & std::_Unique_ptr_base<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>, 1>::get_deleter();
template BSLightingShaderProperty * std::pointer_traits<BSLightingShaderProperty *>::pointer_to(BSLightingShaderProperty &);
template BSLightingShaderProperty * std::unique_ptr<BSLightingShaderProperty, std::default_delete<BSLightingShaderProperty>>::release();

#ifdef BETAVERSION
template bool BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::CopyTo<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>(BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator> &) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSProceduralGeometry::Lightning::Instance::BranchInfo(); }
#pragma inline_depth()
