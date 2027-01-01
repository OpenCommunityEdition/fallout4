// The inline functions and templates of headers that the original's compiler wrote out for BSGraphicsRenderTargetManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSGraphics { struct __declspec(dllexport) CubeMapRenderTargetProperties; }
namespace BSGraphics { struct __declspec(dllexport) DepthStencilTargetProperties; }
namespace BSGraphics { struct __declspec(dllexport) RenderTargetProperties; }
namespace BSGraphics { class __declspec(dllexport) Renderer; }
namespace BSGraphics { class __declspec(dllexport) RenderTargetManager; }
namespace BSGraphics { struct __declspec(dllexport) RendererShadowState; }

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstlist.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"

template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::ConstructItems<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *const &>(unsigned int, unsigned int, BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *const &);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::ConstructItems<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *const &>(unsigned int, unsigned int, BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *const &);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::ConstructItems<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *const &>(unsigned int, unsigned int, BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *const &);
template BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::BSTArrayConstIterator(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *const *);
template BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::BSTArrayConstIterator(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *const *);
template BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::BSTArrayConstIterator(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *const *);
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::BSTArrayIterator(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> **);
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::BSTArrayIterator(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> **);
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::BSTArrayIterator(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> **);
template BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::BSTList();
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *>::BSTListConstIterator(BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *> *);
template BSTListHeapAllocator<BSGraphics::RenderTargetManager::TargetHandle *>::BSTListHeapAllocator();
template BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::~BSTArrayIterator();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::~BSTArrayIterator();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::~BSTArrayIterator();
template BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::~BSTList();
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *>::~BSTListConstIterator();
template bool BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::operator!=(BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *> const &) const;
template bool BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::operator!=(BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *> const &) const;
template bool BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::operator!=(BSTArrayConstIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *> const &) const;
template bool BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *>::operator!=(BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *> const &) const;
template BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *& BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::operator*() const;
template BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *& BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::operator*() const;
template BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *& BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::operator*() const;
template BSGraphics::RenderTargetManager::TargetHandle *const & BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *>::operator*() const;
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *> & BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *>::operator++();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *> & BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *>::operator++();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *> & BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *>::operator++();
template int BSTAtomicValue<int>::operator++();
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *> & BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *>::operator++();
template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::Add(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *const &);
template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::Add(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *const &);
template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::Add(BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *const &);
template void BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::AddBack(BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *> *);
template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *> * BSTListHeapAllocator<BSGraphics::RenderTargetManager::TargetHandle *>::Allocate();
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *> BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::Begin() const;
template int BSTAtomicValue<int>::CAS(int, int);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::Clear();
template void BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *>::ConstructT(BSGraphics::RenderTargetManager::TargetHandle *const &);
template bool BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::CreateList();
template BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *> * BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::CreateNode(BSGraphics::RenderTargetManager::TargetHandle *const &);
template void BSTListHeapAllocator<BSGraphics::RenderTargetManager::TargetHandle *>::Deallocate(BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *> *);
template void BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::DestroyList();
template void BSTListNode<BSGraphics::RenderTargetManager::TargetHandle *>::DestroyT();
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *> BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::End() const;
template int BSTAtomicValue<int>::Increment();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *> BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *> BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *> BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::begin();
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *> BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::begin() const;
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *> BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *> BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *> BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> *, BSTArrayHeapAllocator>::end();
template BSTListConstIterator<BSGraphics::RenderTargetManager::TargetHandle *> BSTList<BSGraphics::RenderTargetManager::TargetHandle *, ::BSTListHeapAllocator>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSGraphics::RenderTargetManager::TargetHandle(); }
#pragma inline_depth()
