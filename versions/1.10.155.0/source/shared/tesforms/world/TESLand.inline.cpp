// The inline functions and templates of headers that the original's compiler wrote out for TESLand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpBSMaterialProperties;
class __declspec(dllexport) TESLandTexture;
class __declspec(dllexport) TESGrass;
class __declspec(dllexport) BSMultiBoundAABB;
class __declspec(dllexport) NiBound;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmultiboundaabb.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"

template unsigned int AddUnique<TESGrass *, BSScrapArrayAllocator>(BSTArray<TESGrass *, BSScrapArrayAllocator> &, TESGrass *const &);
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::ConstructItems<TESGrass *const &>(unsigned int, unsigned int, TESGrass *const &);
template unsigned int Find<TESGrass *, ArrayEqualFunctor<TESGrass *, TESGrass *>, BSScrapArrayAllocator, TESGrass *>(BSTArray<TESGrass *, BSScrapArrayAllocator> const &, TESGrass *const &, unsigned int, ArrayEqualFunctor<TESGrass *, TESGrass *> const &);
template unsigned int Find<TESGrass *, BSScrapArrayAllocator, TESGrass *>(BSTArray<TESGrass *, BSScrapArrayAllocator> const &, TESGrass *const &);
template void hkArrayUtil::destruct<hknpBSMaterial>(hknpBSMaterial *, int, hkTrait::TraitBool<0>);
template BSScrapArray<TESGrass *>::BSScrapArray<TESGrass *>();
template BSTArray<TESGrass *, BSScrapArrayAllocator>::BSTArray<TESGrass *, BSScrapArrayAllocator>();
template BSTTuple<void (*)(void *, bool), void *>::BSTTuple<void (*)(void *, bool), void *>(void (*const &)(void *, bool), void *const &);
template ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(char const *);
template NiPointer<NiAlphaProperty>::NiPointer(NiAlphaProperty *);
template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::hkArray<hknpBSMaterial, hkContainerHeapAllocator>();
template hkArrayBase<hknpBSMaterial>::hkArrayBase<hknpBSMaterial>();
template BSTArray<TESGrass *, BSScrapArrayAllocator>::~BSTArray<TESGrass *, BSScrapArrayAllocator>();
template ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory<TESObjectLAND, 75>();
template NiPointer<NiAlphaProperty>::~NiPointer<NiAlphaProperty>();
template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::~hkArray<hknpBSMaterial, hkContainerHeapAllocator>();
template hkArrayBase<hknpBSMaterial>::~hkArrayBase<hknpBSMaterial>();
template TESGrass *& BSTArray<TESGrass *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESGrass *const & BSTArray<TESGrass *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::operator->() const;
template bool ArrayEqualFunctor<TESGrass *, TESGrass *>::operator()(TESGrass *const &, TESGrass *const &) const;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::Acquire(NiAlphaProperty *);
template unsigned int BSTArray<TESGrass *, BSScrapArrayAllocator>::Add(TESGrass *const &);
template unsigned int BSTArray<TESGrass *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<TESObjectLAND, 75>::Create();
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESObjectLAND, 75>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectLAND, 75>::GetFormName() const;
template void NiPointer<NiAlphaProperty>::Release(NiAlphaProperty *);
template void hkArrayBase<hknpBSMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBSMaterial>::clear();
template void hkArray<hknpBSMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpBSMaterial>::getCapacity() const;
