// The inline functions and templates of headers that the original's compiler wrote out for BSCombinedTriShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCombinedTriShape;

#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bstexturearray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::ConstructItems<BSGraphics::Texture *const &>(unsigned int, unsigned int, BSGraphics::Texture *const &);
template void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::ConstructItems<BSCombinedTriShape::WorldData const &>(unsigned int, unsigned int, BSCombinedTriShape::WorldData const &);
template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::CopyTo<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>(BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator> &) const;
template BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>();
template BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSCombinedTriShape::WorldData>::BSTArrayConstIterator(BSCombinedTriShape::WorldData const *);
template BSTArrayIterator<BSCombinedTriShape::WorldData>::BSTArrayIterator(BSCombinedTriShape::WorldData *);
template BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<BSTextureArray::StaticTexture>::NiPointer<BSTextureArray::StaticTexture>();
template BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::~BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>();
template BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::~BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSCombinedTriShape::WorldData>::~BSTArrayConstIterator<BSCombinedTriShape::WorldData>();
template BSTArrayIterator<BSCombinedTriShape::WorldData>::~BSTArrayIterator<BSCombinedTriShape::WorldData>();
template BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>();
template NiPointer<BSTextureArray::StaticTexture>::~NiPointer<BSTextureArray::StaticTexture>();
template BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>::operator=(BSCombinedTriShape::TextureFileNameArray *);
template NiPointer<BSTextureArray::StaticTexture> & NiPointer<BSTextureArray::StaticTexture>::operator=(NiPointer<BSTextureArray::StaticTexture> const &);
template NiPointer<BSTextureArray::StaticTexture> & NiPointer<BSTextureArray::StaticTexture>::operator=(BSTextureArray::StaticTexture *);
template bool BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator!=(BSTArrayConstIterator<BSCombinedTriShape::WorldData> const &) const;
template unsigned int & BSStaticArray<unsigned int>::operator[](unsigned int);
template BSCombinedTriShape::WorldData & BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSCombinedTriShape::TextureFileNameArray * BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSCombinedTriShape::WorldData const & BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator*() const;
template BSCombinedTriShape::WorldData & BSTArrayIterator<BSCombinedTriShape::WorldData>::operator*() const;
template BSTArrayConstIterator<BSCombinedTriShape::WorldData> & BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator++();
template BSTArrayIterator<BSCombinedTriShape::WorldData> & BSTArrayIterator<BSCombinedTriShape::WorldData>::operator++();
template BSCombinedTriShape::TextureFileNameArray * BSTSmartPointerIntrusiveRefCount<BSCombinedTriShape::TextureFileNameArray>::Acquire(BSCombinedTriShape::TextureFileNameArray *);
template BSTextureArray::StaticTexture * NiPointer<BSTextureArray::StaticTexture>::Acquire(BSTextureArray::StaticTexture *);
template unsigned int BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::Add(BSGraphics::Texture *const &);
template unsigned int BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::Add(BSCombinedTriShape::WorldData const &);
template unsigned int BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSStaticArray<unsigned int>::AllocateElements();
template void BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSStaticArray<unsigned int>::ConstructElements();
template void BSStaticArray<unsigned int>::DeallocateElements();
template void BSStaticArray<unsigned int>::DestructElements();
template void BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSGraphics::Texture *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template unsigned int BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::QAllocSize() const;
template void BSTSmartPointerIntrusiveRefCount<BSCombinedTriShape::TextureFileNameArray>::Release(BSCombinedTriShape::TextureFileNameArray *);
template void NiPointer<BSTextureArray::StaticTexture>::Release(BSTextureArray::StaticTexture *);
template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSStaticArray<unsigned int>::SetSize(unsigned int);
template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSCombinedTriShape::WorldData> BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSCombinedTriShape::WorldData> BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSCombinedTriShape::WorldData> BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSCombinedTriShape::WorldData> BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::end() const;
