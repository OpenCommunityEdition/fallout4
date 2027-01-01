// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "shared/misc/bgssceneinfo.h"
#endif

#ifdef BETAVERSION
template void BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::ConstructItems<SCENE_INFO_DATA_STRUCT const &>(unsigned int, unsigned int, SCENE_INFO_DATA_STRUCT const &);
template BSSimpleList<unsigned int>::BSSimpleList(unsigned int const &);
template BSSimpleList<unsigned int>::BSSimpleList<unsigned int>();
template BSSimpleList<BGSSceneInfo *>::BSSimpleList(BGSSceneInfo *const &);
template BSSimpleList<BGSSceneInfo *>::BSSimpleList<BGSSceneInfo *>();
template BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>();
template NiTMap<NiTexture *, bool>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::NiTMapBase(unsigned int);
template BSSimpleList<BGSSceneInfo *>::~BSSimpleList<BGSSceneInfo *>();
template BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::~BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>();
template NiTMap<NiTexture *, bool>::~NiTMap<NiTexture *, bool>();
template NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::~NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>();
template SCENE_INFO_DATA_STRUCT & BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSSimpleList<BGSSceneInfo *>::AddHead(BGSSceneInfo *const &, BSSimpleList<BGSSceneInfo *> * (*)(BGSSceneInfo *, void *), void *);
template void * DFALL<NiTMapItem<NiTexture *, bool>>::Allocate();
template void BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::Clear(bool);
template void NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::ClearValue(NiTMapItem<NiTexture *, bool> *);
template void DFALL<NiTMapItem<NiTexture *, bool>>::Deallocate(void *);
template void NiTMap<NiTexture *, bool>::DeleteItem(NiTMapItem<NiTexture *, bool> *);
template void BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template SCENE_INFO_DATA_STRUCT const & BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSSceneInfo *const & BSSimpleList<BGSSceneInfo *>::GetItem() const;
template bool BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::Insert(unsigned int, SCENE_INFO_DATA_STRUCT const &);
template bool BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<BGSSceneInfo *>::IsEmpty() const;
template bool BSSimpleList<unsigned int>::IsInList(unsigned int const &) const;
template unsigned int NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::KeyToHashIndex(NiTexture *) const;
template NiTMapItem<NiTexture *, bool> * NiTMap<NiTexture *, bool>::NewItem();
template void NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::RemoveAll();
template void NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::SetAt(NiTexture *, bool);
#endif
