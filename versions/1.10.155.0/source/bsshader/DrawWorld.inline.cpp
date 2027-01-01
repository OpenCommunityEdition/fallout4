// The inline functions and templates of headers that the original's compiler wrote out for DrawWorld.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) GFSDK_SSAO_InputViewport;
class __declspec(dllexport) BSShadowLight;
class __declspec(dllexport) BSShadowFrustumLight;
class __declspec(dllexport) BSLight;
class __declspec(dllexport) NiCullingProcess;

#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadowfrustumlight.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "sdk/nvidia/include/gfsdk_ssao.h"

template BSTArray<NiBound const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>();
template BSTArrayConstIterator<BSCullingGroup>::BSTArrayConstIterator(BSCullingGroup const *);
template BSTArrayIterator<BSCullingGroup>::BSTArrayIterator(BSCullingGroup *);
template NiPointer<BSShadowFrustumLight>::NiPointer();
template BSTArray<NiBound const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSCullingGroup>::~BSTArrayConstIterator();
template BSTArrayIterator<BSCullingGroup>::~BSTArrayIterator();
template NiPointer<BSShadowFrustumLight>::~NiPointer();
template NiPointer<BSShadowFrustumLight> & NiPointer<BSShadowFrustumLight>::operator=(BSShadowFrustumLight *);
template bool BSTArrayConstIterator<BSCullingGroup>::operator!=(BSTArrayConstIterator<BSCullingGroup> const &) const;
template bool BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>>::operator!=(BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits>> const &);
template BSShadowLight::ShadowMapData & BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSCullingGroup & BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template BSShadowFrustumLight * NiPointer<BSShadowFrustumLight>::Acquire(BSShadowFrustumLight *);
template unsigned int BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiBound const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void NiPointer<BSShadowFrustumLight>::Release(BSShadowFrustumLight *);
template bool BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::SetAllocSize(unsigned int);
template BSTArrayConstIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin();
template BSTArrayConstIterator<NiPointer<NiAVObject>> BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSCullingGroup> BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::Allocator>::end();
