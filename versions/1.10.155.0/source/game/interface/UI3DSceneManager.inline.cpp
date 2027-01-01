// The inline functions and templates of headers that the original's compiler wrote out for UI3DSceneManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMatrix3;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "game/gameenums.h"
#include "game/interface/ui3dscenemanager.h"
#include "game/interface/ui3dscenemanager.local.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/imagespacemodifierinstance.h"

template void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<ImageSpaceModifierInstance> const &>(unsigned int, unsigned int, NiPointer<ImageSpaceModifierInstance> const &);
template void BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::ConstructItems<INTERFACE_LIGHT_SCHEME const &>(unsigned int, unsigned int, INTERFACE_LIGHT_SCHEME const &);
template unsigned int Find<NiPointer<ImageSpaceModifierInstance>, ArrayEqualFunctor<NiPointer<ImageSpaceModifierInstance>, NiPointer<ImageSpaceModifierInstance>>, BSTArrayHeapAllocator, NiPointer<ImageSpaceModifierInstance>>(BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator> const &, NiPointer<ImageSpaceModifierInstance> const &, unsigned int, ArrayEqualFunctor<NiPointer<ImageSpaceModifierInstance>, NiPointer<ImageSpaceModifierInstance>> const &);
template unsigned int Find<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator, NiPointer<ImageSpaceModifierInstance>>(BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator> const &, NiPointer<ImageSpaceModifierInstance> const &);
template BSTArray<MenuLight *, BSTArrayHeapAllocator>::BSTArray<MenuLight *, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>();
template BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME>::BSTArrayConstIterator(INTERFACE_LIGHT_SCHEME const *);
template BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME>::BSTArrayConstIterator(BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME> const &);
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME>::BSTArrayIterator(INTERFACE_LIGHT_SCHEME *);
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME>::BSTArrayIterator(BSTArrayIterator<INTERFACE_LIGHT_SCHEME> const &);
template BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>();
template BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>::BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>();
template BSTArray<MenuLight *, BSTArrayHeapAllocator>::~BSTArray<MenuLight *, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>();
template BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::~BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME>::~BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME>();
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME>::~BSTArrayIterator<INTERFACE_LIGHT_SCHEME>();
template BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>>>();
template BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>::~BSTSingletonSDMOpStaticBuffer<UI3DSceneManager>();
template bool NiPointer<ImageSpaceModifierInstance>::operator==(NiPointer<ImageSpaceModifierInstance> const &) const;
template bool BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME>::operator!=(BSTArrayConstIterator<INTERFACE_LIGHT_SCHEME> const &) const;
template MenuLight *& BSTArray<MenuLight *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<ImageSpaceModifierInstance> const & BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template INTERFACE_LIGHT_SCHEME & BSTArrayIterator<INTERFACE_LIGHT_SCHEME>::operator*() const;
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> & BSTArrayIterator<INTERFACE_LIGHT_SCHEME>::operator--();
template bool ArrayEqualFunctor<NiPointer<ImageSpaceModifierInstance>, NiPointer<ImageSpaceModifierInstance>>::operator()(NiPointer<ImageSpaceModifierInstance> const &, NiPointer<ImageSpaceModifierInstance> const &) const;
template unsigned int BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Add(NiPointer<ImageSpaceModifierInstance> const &);
template unsigned int BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::Add(INTERFACE_LIGHT_SCHEME const &);
template unsigned int BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<MenuLight *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MenuLight *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<MenuLight *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<INTERFACE_LIGHT_SCHEME>);
template INTERFACE_LIGHT_SCHEME & BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::GetLast();
template void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::RBegin();
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::REnd();
template void BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<INTERFACE_LIGHT_SCHEME>);
template bool BSTArray<MenuLight *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::end();
