// The inline functions and templates of headers that the original's compiler wrote out for DrawWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSImagespaceShaderCopyParam;
struct __declspec(dllexport) GFSDK_SSAO_InputViewport;
class __declspec(dllexport) BSCullingGroup;
namespace BSGraphics { class __declspec(dllexport) Renderer; }
class __declspec(dllexport) BSDFCompositeShader;
class __declspec(dllexport) BSShadowLight;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSShaderManager;
class __declspec(dllexport) BSPortalGraphEntry;
class __declspec(dllexport) BSShadowFrustumLight;
class __declspec(dllexport) BSDFLightShader;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) ShadowSceneNode;
class __declspec(dllexport) BSShaderAccumulator;
class __declspec(dllexport) NiCullingProcess;

#include <new>
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsdecalstructuredbuffermanager.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadowfrustumlight.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bsdfcompositeshader.h"
#include "bsshader/shaders/bsdflightshader.h"
#include "bsshader/shaders/bsimagespaceshadercopy.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"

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

template void BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::ConstructItems<BSDeferredDecal::BSDFDecal *const &>(unsigned int, unsigned int, BSDeferredDecal::BSDFDecal *const &);
template unsigned int FindFirstGreaterThanSorted<BSDeferredDecal::BSDFDecal *, int (BSDeferredDecal::BSDFDecal *, BSDeferredDecal::BSDFDecal *), BSScrapArrayAllocator, BSDeferredDecal::BSDFDecal *>(BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator> const &, BSDeferredDecal::BSDFDecal *const &, int (&)(BSDeferredDecal::BSDFDecal *, BSDeferredDecal::BSDFDecal *));
template unsigned int SortedInsertLast<BSDeferredDecal::BSDFDecal *, int (BSDeferredDecal::BSDFDecal *, BSDeferredDecal::BSDFDecal *), BSScrapArrayAllocator>(BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator> &, BSDeferredDecal::BSDFDecal *const &, int (&)(BSDeferredDecal::BSDFDecal *, BSDeferredDecal::BSDFDecal *));
template BSScrapArray<BSDeferredDecal::BSDFDecal *>::BSScrapArray(unsigned int);
template BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiBound const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray();
template BSTArrayConstIterator<BSCullingGroup>::BSTArrayConstIterator(BSCullingGroup const *);
template BSTArrayIterator<BSCullingGroup>::BSTArrayIterator(BSCullingGroup *);
template NiPointer<BSShadowFrustumLight>::NiPointer();
template BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiBound const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSCullingGroup>::~BSTArrayConstIterator();
template BSTArrayIterator<BSCullingGroup>::~BSTArrayIterator();
template NiPointer<BSShadowFrustumLight>::~NiPointer();
template NiPointer<BSShadowFrustumLight> & NiPointer<BSShadowFrustumLight>::operator=(BSShadowFrustumLight *);
template bool BSTArrayConstIterator<BSCullingGroup>::operator!=(BSTArrayConstIterator<BSCullingGroup> const &) const;
template bool BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator!=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &);
template BSDeferredDecal::BSDFDecal *& BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSDeferredDecal::BSDFDecal *const & BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSShadowLight::ShadowMapData & BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSCullingGroup & BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template struct EmitConversion<NiPointer<BSShadowFrustumLight>, BSShadowFrustumLight *>;
template BSShadowFrustumLight * NiPointer<BSShadowFrustumLight>::operator->() const;
template NiPointer<NiAVObject> const & BSTArrayConstIterator<NiPointer<NiAVObject>>::operator*() const;
template BSCullingGroup & BSTArrayIterator<BSCullingGroup>::operator*() const;
template BSTArrayConstIterator<NiPointer<NiAVObject>> & BSTArrayConstIterator<NiPointer<NiAVObject>>::operator++();
template BSTArrayIterator<BSCullingGroup> & BSTArrayIterator<BSCullingGroup>::operator++();
template BSShadowFrustumLight * NiPointer<BSShadowFrustumLight>::Acquire(BSShadowFrustumLight *);
template unsigned int BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::Add(BSDeferredDecal::BSDFDecal *const &);
template unsigned int BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add();
template unsigned int BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template void BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::Insert(unsigned int, BSDeferredDecal::BSDFDecal *const &);
template bool BSTArray<BSDeferredDecal::BSDFDecal *, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template struct Emit<NiPointer<BSTriShape> (ImageSpaceManager::*)() const, &ImageSpaceManager::QDynamicScreenTriShape>;
template void NiPointer<BSShadowFrustumLight>::Release(BSShadowFrustumLight *);
template bool BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::SetAllocSize(unsigned int);
template BSTArrayConstIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayConstIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, unsigned int a1, unsigned int a2, const void * a3) { ::new (p) BSDecalStructuredBufferManager::DecalBuffersDesc(a0, a1, a2, a3); }
#pragma inline_depth()
