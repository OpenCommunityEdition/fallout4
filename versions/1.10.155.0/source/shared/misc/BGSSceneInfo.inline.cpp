// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
struct __declspec(dllexport) SCENE_INFO_DATA_STRUCT;
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) BGSSceneInfo;
class __declspec(dllexport) NiPSysData;
class __declspec(dllexport) NiParticleSystem;
#endif

#ifdef BETAVERSION
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitdefaultallocator.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitmap.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysdata.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/bgssceneinfo.h"
#endif

#ifdef BETAVERSION
template void BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::ConstructItems<SCENE_INFO_DATA_STRUCT const &>(unsigned int, unsigned int, SCENE_INFO_DATA_STRUCT const &);
template BSSimpleList<unsigned int>::BSSimpleList(unsigned int const &);
template BSSimpleList<unsigned int>::BSSimpleList();
template BSSimpleList<BGSSceneInfo *>::BSSimpleList(BGSSceneInfo *const &);
template BSSimpleList<BGSSceneInfo *>::BSSimpleList();
template BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::BSTArray();
template NiTMap<NiTexture *, bool>::NiTMap(unsigned int);
template NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::NiTMapBase(unsigned int);
template BSSimpleList<BGSSceneInfo *>::~BSSimpleList();
template BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::~BSTArray();
template NiTMap<NiTexture *, bool>::~NiTMap();
template NiTMapBase<DFALL<NiTMapItem<NiTexture *, bool>>, NiTexture *, bool>::~NiTMapBase();
template SCENE_INFO_DATA_STRUCT & BSTArray<SCENE_INFO_DATA_STRUCT, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSSimpleList<BGSSceneInfo *>::AddHead(BGSSceneInfo *const &, BSSimpleList<BGSSceneInfo *> * (*)(BGSSceneInfo *, void *), void *);
template void BSSimpleList<unsigned int>::AddTail(unsigned int const &, BSSimpleList<unsigned int> * (*)(unsigned int, void *), void *);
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
template NiParticlesData * NiPointer<NiParticlesData>::getPtr() const;
#endif
