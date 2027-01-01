// The inline functions and templates of headers that the original's compiler wrote out for ShadowSceneNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPointLight;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) NiDirectionalLight;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSMultiBoundNode;
class __declspec(dllexport) BSShadowLight;
class __declspec(dllexport) BSCullingProcess;
class __declspec(dllexport) BSCompoundFrustum;
class __declspec(dllexport) BSPortalGraphEntry;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bsportal.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#ifdef BETAVERSION
#include "bsmain/bsmodeldb.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::Add<BSDeferredDecal::BSDFDecal *>(BSDeferredDecal::BSDFDecal *);
template unsigned int BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::Add<BSLight *>(BSLight *);
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<BSPortalSharedNode *>(BSPortalSharedNode *);
template unsigned int BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom>>(NiPointer<BSMultiBoundRoom>);
template unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add<NiPointer<BSMultiBoundRoom>>(NiPointer<BSMultiBoundRoom>);
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::ConstructItems<BSLight *const &>(unsigned int, unsigned int, BSLight *const &);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::ConstructItems<BSMultiBoundRoom *const &>(unsigned int, unsigned int, BSMultiBoundRoom *const &);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::ConstructItems<BSPortal *const &>(unsigned int, unsigned int, BSPortal *const &);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSLight> const &>(unsigned int, unsigned int, NiPointer<BSLight> const &);
template void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::ConstructItems<BSDeferredDecal::BSDFDecal *>(unsigned int, unsigned int, BSDeferredDecal::BSDFDecal *);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConstructItems<BSLight *>(unsigned int, unsigned int, BSLight *);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::ConstructItems<BSPortalSharedNode *>(unsigned int, unsigned int, BSPortalSharedNode *);
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSMultiBoundRoom>>(unsigned int, unsigned int, NiPointer<BSMultiBoundRoom>);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<BSMultiBoundRoom>>(unsigned int, unsigned int, NiPointer<BSMultiBoundRoom>);
template unsigned int Find<BSLight *, ArrayEqualFunctor<BSLight *, BSLight *>, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> const &, BSLight *const &, unsigned int, ArrayEqualFunctor<BSLight *, BSLight *> const &);
template unsigned int Find<BSLight *, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> const &, BSLight *const &);
template unsigned int Find<BSMultiBoundNode *, ArrayEqualFunctor<BSMultiBoundNode *, NiPointer<BSMultiBoundRoom>>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &, unsigned int, ArrayEqualFunctor<BSMultiBoundNode *, NiPointer<BSMultiBoundRoom>> const &);
template unsigned int Find<BSMultiBoundNode *, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &);
template unsigned int Find<BSPortal *, ArrayEqualFunctor<BSPortal *, BSPortal *>, BSTArrayHeapAllocator, BSPortal *>(BSTArray<BSPortal *, BSTArrayHeapAllocator> const &, BSPortal *const &, unsigned int, ArrayEqualFunctor<BSPortal *, BSPortal *> const &);
template unsigned int Find<BSPortal *, BSTArrayHeapAllocator, BSPortal *>(BSTArray<BSPortal *, BSTArrayHeapAllocator> const &, BSPortal *const &);
template unsigned int Find<NiPointer<BSDeferredDecal::BSDFDecal>, ArrayEqualFunctor<NiPointer<BSDeferredDecal::BSDFDecal>, BSDeferredDecal::BSDFDecal *>, BSTArrayHeapAllocator, BSDeferredDecal::BSDFDecal *>(BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator> const &, BSDeferredDecal::BSDFDecal *const &, unsigned int, ArrayEqualFunctor<NiPointer<BSDeferredDecal::BSDFDecal>, BSDeferredDecal::BSDFDecal *> const &);
template unsigned int Find<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator, BSDeferredDecal::BSDFDecal *>(BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator> const &, BSDeferredDecal::BSDFDecal *const &);
template unsigned int Find<NiPointer<BSLight>, ArrayEqualFunctor<NiPointer<BSLight>, NiPointer<BSLight>>, BSTArrayHeapAllocator, NiPointer<BSLight>>(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> const &, NiPointer<BSLight> const &, unsigned int, ArrayEqualFunctor<NiPointer<BSLight>, NiPointer<BSLight>> const &);
template unsigned int Find<NiPointer<BSLight>, BSTArrayHeapAllocator, NiPointer<BSLight>>(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> const &, NiPointer<BSLight> const &);
template unsigned int Find<NiPointer<NiAVObject>, ArrayEqualFunctor<NiPointer<NiAVObject>, BSPortalSharedNode *>, BSTArrayHeapAllocator, BSPortalSharedNode *>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> const &, BSPortalSharedNode *const &, unsigned int, ArrayEqualFunctor<NiPointer<NiAVObject>, BSPortalSharedNode *> const &);
template unsigned int Find<NiPointer<NiAVObject>, BSTArrayHeapAllocator, BSPortalSharedNode *>(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> const &, BSPortalSharedNode *const &, unsigned int);
template BSMultiBoundRoom *&& std::move<BSMultiBoundRoom *&>(BSMultiBoundRoom *&);
template BSScrapArray<BSMultiBoundRoom *>::BSScrapArray();
template BSScrapArray<BSPortal *>::BSScrapArray();
template BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSPortal *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSLight *>::BSTArrayConstIterator(BSLight *const *);
template BSTArrayConstIterator<BSShadowLight *>::BSTArrayConstIterator(BSShadowLight *const *);
template BSTArrayConstIterator<NiPointer<BSLight>>::BSTArrayConstIterator(NiPointer<BSLight> const *);
template BSTArrayConstIterator<NiPointer<BSLight>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<BSLight>> const &);
template BSTArrayIterator<BSLight *>::BSTArrayIterator(BSLight **);
template BSTArrayIterator<BSShadowLight *>::BSTArrayIterator(BSShadowLight **);
template BSTArrayIterator<NiPointer<BSLight>>::BSTArrayIterator(NiPointer<BSLight> *);
template BSTArrayIterator<NiPointer<BSLight>>::BSTArrayIterator(BSTArrayIterator<NiPointer<BSLight>> const &);
template BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSPortal *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSLight *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSShadowLight *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<NiPointer<BSLight>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSLight *>::~BSTArrayIterator();
template BSTArrayIterator<BSShadowLight *>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSLight>>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSLight>> const & BSTArrayIterator<NiPointer<BSLight>>::operator=(BSTArrayIterator<NiPointer<BSLight>> const &);
template NiPointer<BSMultiBoundRoom> & NiPointer<BSMultiBoundRoom>::operator=(NiPointer<BSMultiBoundRoom> const &);
template bool NiPointer<BSLight>::operator==(NiPointer<BSLight> const &) const;
template bool BSTArrayConstIterator<BSLight *>::operator!=(BSTArrayConstIterator<BSLight *> const &) const;
template bool BSTArrayConstIterator<BSShadowLight *>::operator!=(BSTArrayConstIterator<BSShadowLight *> const &) const;
template bool BSTArrayConstIterator<NiPointer<BSLight>>::operator!=(BSTArrayConstIterator<NiPointer<BSLight>> const &) const;
template bool NiPointer<BSMultiBoundRoom>::operator!=(NiPointer<BSMultiBoundRoom> const &) const;
template BSLight *const & BSTArray<BSLight *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSMultiBoundNode *const & BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPortal *const & BSTArray<BSPortal *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSShadowLight *& BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSDeferredDecal::BSDFDecal> const & BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<BSLight> const & BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<NiNode> & BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLight *const & BSTArrayConstIterator<BSLight *>::operator*() const;
template NiPointer<BSLight> const & BSTArrayConstIterator<NiPointer<BSLight>>::operator*() const;
template BSLight *& BSTArrayIterator<BSLight *>::operator*() const;
template BSShadowLight *& BSTArrayIterator<BSShadowLight *>::operator*() const;
template NiPointer<BSLight> & BSTArrayIterator<NiPointer<BSLight>>::operator*() const;
template BSTArrayConstIterator<BSLight *> & BSTArrayConstIterator<BSLight *>::operator++();
template BSTArrayConstIterator<NiPointer<BSLight>> & BSTArrayConstIterator<NiPointer<BSLight>>::operator++();
template BSTArrayIterator<BSLight *> & BSTArrayIterator<BSLight *>::operator++();
template BSTArrayIterator<BSShadowLight *> & BSTArrayIterator<BSShadowLight *>::operator++();
template BSTArrayIterator<NiPointer<BSLight>> & BSTArrayIterator<NiPointer<BSLight>>::operator++();
template bool ArrayEqualFunctor<BSLight *, BSLight *>::operator()(BSLight *const &, BSLight *const &) const;
template bool ArrayEqualFunctor<BSMultiBoundNode *, NiPointer<BSMultiBoundRoom>>::operator()(BSMultiBoundNode *const &, NiPointer<BSMultiBoundRoom> const &) const;
template bool ArrayEqualFunctor<BSPortal *, BSPortal *>::operator()(BSPortal *const &, BSPortal *const &) const;
template bool ArrayEqualFunctor<NiPointer<BSDeferredDecal::BSDFDecal>, BSDeferredDecal::BSDFDecal *>::operator()(NiPointer<BSDeferredDecal::BSDFDecal> const &, BSDeferredDecal::BSDFDecal *const &) const;
template bool ArrayEqualFunctor<NiPointer<BSLight>, NiPointer<BSLight>>::operator()(NiPointer<BSLight> const &, NiPointer<BSLight> const &) const;
template bool ArrayEqualFunctor<NiPointer<NiAVObject>, BSPortalSharedNode *>::operator()(NiPointer<NiAVObject> const &, BSPortalSharedNode *const &) const;
template unsigned int BSTArray<BSLight *, BSTArrayHeapAllocator>::Add(BSLight *const &);
template unsigned int BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Add(BSMultiBoundRoom *&&);
template unsigned int BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Add(BSMultiBoundRoom *const &);
template unsigned int BSTArray<BSPortal *, BSTArrayHeapAllocator>::Add(BSPortal *const &);
template unsigned int BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::Add(NiPointer<BSLight> const &);
template unsigned int BSTArray<BSLight *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPortal *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPortal *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSMultiBoundRoom *& BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::GetFirst();
template unsigned int BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<BSLight>>);
template bool BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::IsEmpty() const;
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSTArray<BSLight *, BSTArrayHeapAllocator> & (BSMultiBoundRoom::*)(), &BSMultiBoundRoom::QLights>;
template struct Emit<const BSTArray<BSLight *, BSTArrayHeapAllocator> & (BSMultiBoundRoom::*)() const, &BSMultiBoundRoom::QLights>;
template struct Emit<BSTArray<BSLight *, BSTArrayHeapAllocator> & (BSPortalSharedNode::*)(), &BSPortalSharedNode::QLights>;
template struct Emit<const BSTArray<BSLight *, BSTArrayHeapAllocator> & (BSPortalSharedNode::*)() const, &BSPortalSharedNode::QLights>;
template struct Emit<BSTArray<BSPortal *, BSTArrayHeapAllocator> & (BSLight::*)(), &BSLight::QPortals>;
template struct Emit<BSTArray<NiNode *, BSTArrayHeapAllocator> & (BSLight::*)(), &BSLight::QProcessedNodes>;
template struct Emit<BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator> & (BSLight::*)(), &BSLight::QRooms>;
template struct Emit<BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & (BSShadowLight::*)(), &BSShadowLight::QSceneAccumArray>;
template struct Emit<BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> & (BSPortalGraph::*)(), &BSPortalGraph::QUnboundNodes>;
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<BSLight>> BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSLight>>);
template BSTArrayIterator<NiPointer<BSLight>> BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<NiPointer<BSLight>>);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSShadowLight *> BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSLight>> BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<NiPointer<BSLight>> BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSShadowLight *> BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<BSLight>> BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<NiPointer<BSLight>> BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::end() const;
template BSLight * NiPointer<BSLight>::getPtr() const;

#ifdef BETAVERSION
template bool IsInArray<NiPointer<BSLight>, ArrayEqualFunctor<NiPointer<BSLight>, NiPointer<BSLight>>, BSTArrayHeapAllocator, NiPointer<BSLight>>(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> const &, NiPointer<BSLight> const &, ArrayEqualFunctor<NiPointer<BSLight>, NiPointer<BSLight>> const &);
template bool IsInArray<NiPointer<BSLight>, BSTArrayHeapAllocator, NiPointer<BSLight>>(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> const &, NiPointer<BSLight> const &);
template bool NiPointer<BSLight>::operator==(BSLight *) const;
template NiPointer<BSLight> & BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::operator[](unsigned int);
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
