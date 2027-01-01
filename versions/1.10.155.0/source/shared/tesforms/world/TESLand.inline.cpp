// The inline functions and templates of headers that the original's compiler wrote out for TESLand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/world/tesland.h"

template unsigned int AddUnique<BGSTextureSet *, BSScrapArrayAllocator>(BSTArray<BGSTextureSet *, BSScrapArrayAllocator> &, BGSTextureSet *const &);
template unsigned int AddUnique<TESGrass *, BSScrapArrayAllocator>(BSTArray<TESGrass *, BSScrapArrayAllocator> &, TESGrass *const &);
template void BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::ConstructItems<BGSTextureSet *const &>(unsigned int, unsigned int, BGSTextureSet *const &);
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::ConstructItems<TESGrass *const &>(unsigned int, unsigned int, TESGrass *const &);
template unsigned int Find<BGSTextureSet *, ArrayEqualFunctor<BGSTextureSet *, BGSTextureSet *>, BSScrapArrayAllocator, BGSTextureSet *>(BSTArray<BGSTextureSet *, BSScrapArrayAllocator> const &, BGSTextureSet *const &, unsigned int, ArrayEqualFunctor<BGSTextureSet *, BGSTextureSet *> const &);
template unsigned int Find<BGSTextureSet *, BSScrapArrayAllocator, BGSTextureSet *>(BSTArray<BGSTextureSet *, BSScrapArrayAllocator> const &, BGSTextureSet *const &);
template unsigned int Find<TESGrass *, ArrayEqualFunctor<TESGrass *, TESGrass *>, BSScrapArrayAllocator, TESGrass *>(BSTArray<TESGrass *, BSScrapArrayAllocator> const &, TESGrass *const &, unsigned int, ArrayEqualFunctor<TESGrass *, TESGrass *> const &);
template unsigned int Find<TESGrass *, BSScrapArrayAllocator, TESGrass *>(BSTArray<TESGrass *, BSScrapArrayAllocator> const &, TESGrass *const &);
template void hkArrayUtil::destruct<hknpBSMaterial>(hknpBSMaterial *, int, hkTrait::TraitBool<0>);
template BGSTextureSet *&& std::move<BGSTextureSet *&>(BGSTextureSet *&);
template BSScrapArray<BGSTextureSet *>::BSScrapArray<BGSTextureSet *>();
template BSScrapArray<TESGrass *>::BSScrapArray<TESGrass *>();
template BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::BSTArray<BGSTextureSet *, BSScrapArrayAllocator>();
template BSTArray<TESGrass *, BSScrapArrayAllocator>::BSTArray<TESGrass *, BSScrapArrayAllocator>();
template BSTTuple<void (*)(void *, bool), void *>::BSTTuple<void (*)(void *, bool), void *>(void (*const &)(void *, bool), void *const &);
template ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(char const *);
template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::hkArray<hknpBSMaterial, hkContainerHeapAllocator>();
template hkArrayBase<hknpBSMaterial>::hkArrayBase<hknpBSMaterial>();
template BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::~BSTArray<BGSTextureSet *, BSScrapArrayAllocator>();
template BSTArray<TESGrass *, BSScrapArrayAllocator>::~BSTArray<TESGrass *, BSScrapArrayAllocator>();
template ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory<TESObjectLAND, 75>();
template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::~hkArray<hknpBSMaterial, hkContainerHeapAllocator>();
template hkArrayBase<hknpBSMaterial>::~hkArrayBase<hknpBSMaterial>();
template BGSTextureSet *const & BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESGrass *& BSTArray<TESGrass *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESGrass *const & BSTArray<TESGrass *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BGSTextureSet *, BGSTextureSet *>::operator()(BGSTextureSet *const &, BGSTextureSet *const &) const;
template bool ArrayEqualFunctor<TESGrass *, TESGrass *>::operator()(TESGrass *const &, TESGrass *const &) const;
template unsigned int BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::Add(BGSTextureSet *&&);
template unsigned int BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::Add(BGSTextureSet *const &);
template unsigned int BSTArray<TESGrass *, BSScrapArrayAllocator>::Add(TESGrass *const &);
template unsigned int BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESGrass *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<TESObjectLAND, 75>::Create();
template void BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESObjectLAND, 75>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectLAND, 75>::GetFormName() const;
template TESGrass *const & BSSimpleList<TESGrass *>::GetItem() const;
template BSSimpleList<TESGrass *> * BSSimpleList<TESGrass *>::GetNext() const;
template bool BSSimpleList<TESGrass *>::IsEmpty() const;
template void hkArrayBase<hknpBSMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBSMaterial>::clear();
template void hkArray<hknpBSMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpBSMaterial>::getCapacity() const;
