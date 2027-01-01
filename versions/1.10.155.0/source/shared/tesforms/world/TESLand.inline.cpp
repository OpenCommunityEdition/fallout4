// The inline functions and templates of headers that the original's compiler wrote out for TESLand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESChildCell;
struct __declspec(dllexport) hknpBSMaterialProperties;
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) TESObjectCELL;
class __declspec(dllexport) BGSTerrainNode;
class __declspec(dllexport) BGSTerrainChunk;
class __declspec(dllexport) TESObjectLAND;
class __declspec(dllexport) TESLandTexture;
class __declspec(dllexport) TESGrass;
class __declspec(dllexport) BSMultiBoundAABB;
class __declspec(dllexport) NiBound;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) NiPoint2;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundaabb.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/teschildcell.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/tesgrass.h"
#include "shared/tesforms/world/tesland.h"
#include "shared/tesforms/world/teslandtexture.h"
#include "shared/tesforms/world/tesobjectcell.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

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
template BSScrapArray<BGSTextureSet *>::BSScrapArray();
template BSScrapArray<TESGrass *>::BSScrapArray();
template BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<TESGrass *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::BSTArray();
template BSTTuple<void (*)(void *, bool), void *>::BSTTuple(void (*const &)(void *, bool), void *const &);
template ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(char const *);
template NiPointer<BGSQueuedGrassModelHandles>::NiPointer(BGSQueuedGrassModelHandles *);
template NiPointer<NiAlphaProperty>::NiPointer(NiAlphaProperty *);
template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpBSMaterial>::hkArrayBase();
template BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESGrass *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::~BSTArray();
template ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
template NiPointer<BGSQueuedGrassModelHandles>::~NiPointer();
template NiPointer<NiAlphaProperty>::~NiPointer();
template hkArray<hknpBSMaterial, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpBSMaterial>::~hkArrayBase();
template void hkRefPtr<hknpShape const>::operator delete(void *, unsigned __int64);
template bool NiPointer<NiTexture>::operator==(NiPointer<NiTexture> const &) const;
template BGSTextureSet *const & BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template TESGrass *& BSTArray<TESGrass *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESGrass *const & BSTArray<TESGrass *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<NiAlphaProperty>, NiAlphaProperty *>;
template BGSQueuedGrassModelHandles * NiPointer<BGSQueuedGrassModelHandles>::operator->() const;
template NiAlphaProperty * NiPointer<NiAlphaProperty>::operator->() const;
template bool ArrayEqualFunctor<BGSTextureSet *, BGSTextureSet *>::operator()(BGSTextureSet *const &, BGSTextureSet *const &) const;
template bool ArrayEqualFunctor<TESGrass *, TESGrass *>::operator()(TESGrass *const &, TESGrass *const &) const;
template BGSQueuedGrassModelHandles * NiPointer<BGSQueuedGrassModelHandles>::Acquire(BGSQueuedGrassModelHandles *);
template NiAlphaProperty * NiPointer<NiAlphaProperty>::Acquire(NiAlphaProperty *);
template unsigned int BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::Add(BGSTextureSet *&&);
template unsigned int BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::Add(BGSTextureSet *const &);
template unsigned int BSTArray<TESGrass *, BSScrapArrayAllocator>::Add(TESGrass *const &);
template unsigned int BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESGrass *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::Clear(bool);
template TESForm * ConcreteFormFactory<TESObjectLAND, 75>::Create();
template void BSTArray<BGSTextureSet *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESGrass *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hknpShape const>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template ENUM_FORM_ID ConcreteFormFactory<TESObjectLAND, 75>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectLAND, 75>::GetFormName() const;
template TESGrass *const & BSSimpleList<TESGrass *>::GetItem() const;
template BSSimpleList<TESGrass *> * BSSimpleList<TESGrass *>::GetNext() const;
template bool BSSimpleList<TESGrass *>::IsEmpty() const;
template void NiPointer<BGSQueuedGrassModelHandles>::Release(BGSQueuedGrassModelHandles *);
template void NiPointer<NiAlphaProperty>::Release(NiAlphaProperty *);
template void hkArrayBase<hknpBSMaterial>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpBSMaterial>::clear();
template void hkArray<hknpBSMaterial, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpBSMaterial>::getCapacity() const;
template struct Emit<float (*)(float, float *), &modf>;
