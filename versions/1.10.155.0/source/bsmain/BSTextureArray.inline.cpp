// The inline functions and templates of headers that the original's compiler wrote out for BSTextureArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { class __declspec(dllexport) Renderer; }

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bstexturearray.local.h"
#include "bsresource/bsresourceid.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSScrapArray<BSTextureArray::MasterTexture *>::BSScrapArray(BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator> const &);
template BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::BSTArray(BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator> const &);
template void BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::ConstructItems<BSTextureArray::MasterTexture *const &>(unsigned int, unsigned int, BSTextureArray::MasterTexture *const &);
template void BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::ConstructItems<BSTextureArray::MasterTexture *const &>(unsigned int, unsigned int, BSTextureArray::MasterTexture *const &);
template BSTextureArray::MasterTexture::VirtualToPhysicalEntry && std::move<BSTextureArray::MasterTexture::VirtualToPhysicalEntry &>(BSTextureArray::MasterTexture::VirtualToPhysicalEntry &);
template NiPointer<BSTextureArray::MasterTexture> && std::move<NiPointer<BSTextureArray::MasterTexture> &>(NiPointer<BSTextureArray::MasterTexture> &);
template BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *>::BSTArrayConstIterator(BSTextureArray::MasterTexture *const *);
template BSTArrayIterator<BSTextureArray::MasterTexture *>::BSTArrayIterator(BSTextureArray::MasterTexture **);
template BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSTextureArray::MasterTexture>::NiPointer(NiPointer<BSTextureArray::MasterTexture> const &);
template NiPointer<BSTextureArray::MasterTexture>::NiPointer(BSTextureArray::MasterTexture *);
template BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTextureArray::MasterTexture *>::~BSTArrayIterator();
template BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSTextureArray::MasterTexture>::~NiPointer();
template bool BSTArrayConstIterator<BSTextureArray::MasterTexture *>::operator!=(BSTArrayConstIterator<BSTextureArray::MasterTexture *> const &) const;
template BSResource::ID & BSTArray<BSResource::ID, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTextureArray::MasterTexture::VirtualToPhysicalEntry & BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTextureArray::MasterTexture *const & BSTArrayConstIterator<BSTextureArray::MasterTexture *>::operator*() const;
template BSTextureArray::MasterTexture *& BSTArrayIterator<BSTextureArray::MasterTexture *>::operator*() const;
template BSTArrayConstIterator<BSTextureArray::MasterTexture *> & BSTArrayConstIterator<BSTextureArray::MasterTexture *>::operator++();
template BSTArrayIterator<BSTextureArray::MasterTexture *> & BSTArrayIterator<BSTextureArray::MasterTexture *>::operator++();
template BSTextureArray::MasterTexture * NiPointer<BSTextureArray::MasterTexture>::Acquire(BSTextureArray::MasterTexture *);
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::Add(BSTextureArray::MasterTexture *const &);
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::Add(BSTextureArray::MasterTexture *const &);
template unsigned int BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::Add(BSTextureArray::MasterTexture::VirtualToPhysicalEntry &&);
template unsigned int BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Add(NiPointer<BSTextureArray::MasterTexture> &&);
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSResource::ID, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSTextureArray::MasterTextureDB * BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::Destroy(BSTextureArray::MasterTextureDB *);
template void BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::InitSDM();
template bool BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::KillSDM();
template unsigned int BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>::QBuffer();
template BSTextureArray::MasterTextureDB & BSTSingletonSDM<BSTextureArray::MasterTextureDB, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTextureArray::MasterTextureDB & BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::QInstance();
template BSTextureArray::MasterTextureDB *& BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB, BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB>>>::QInstancePtr();
template void NiPointer<BSTextureArray::MasterTexture>::Release(BSTextureArray::MasterTexture *);
template bool BSTArray<BSResource::ID, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTextureArray::MasterTexture *> BSTArray<BSTextureArray::MasterTexture *, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSResource::ID> BSTArray<BSResource::ID, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<BSResource::ID, BSTArrayHeapAllocator>::AppendTo<BSResource::ID, BSTArrayHeapAllocator>(BSTArray<BSResource::ID, BSTArrayHeapAllocator> &) const;
#endif
