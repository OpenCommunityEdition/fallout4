// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformRenderer_Win32.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { struct __declspec(dllexport) HALInitParams; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) ImageData; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) ImagePlane; } }
namespace Scaleform { namespace Render { struct __declspec(dllexport) MeshCacheParams; } }
struct __declspec(dllexport) SFRendererInitializedEvent;
namespace Scaleform { class __declspec(dllexport) Memory; }
namespace Scaleform { namespace Render { class __declspec(dllexport) TextureManager; } }
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderBuffer; } }
namespace Scaleform { namespace Render { namespace D3D1x { class __declspec(dllexport) TextureManager; } } }
namespace Scaleform { namespace Render { class __declspec(dllexport) Palette; } }

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bsmenu/bsscaleformrenderer.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/d3d1x/d3d1x_texture.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_context.h"
#include "scaleform/render/render_hal.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_meshcacheconfig.h"
#include "scaleform/render/render_treenode.h"
#include "scaleform/render/renderer2d.h"

template void BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<SFRendererInitializedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<SFRendererInitializedEvent> *const &);
template unsigned int Find<BSTEventSink<SFRendererInitializedEvent> *, ArrayEqualFunctor<BSTEventSink<SFRendererInitializedEvent> *, BSTEventSink<SFRendererInitializedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<SFRendererInitializedEvent> *>(BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SFRendererInitializedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<SFRendererInitializedEvent> *, BSTEventSink<SFRendererInitializedEvent> *> const &);
template unsigned int Find<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator, BSTEventSink<SFRendererInitializedEvent> *>(BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SFRendererInitializedEvent> *const &);
template bool IsInArray<BSTEventSink<SFRendererInitializedEvent> *, ArrayEqualFunctor<BSTEventSink<SFRendererInitializedEvent> *, BSTEventSink<SFRendererInitializedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<SFRendererInitializedEvent> *>(BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SFRendererInitializedEvent> *const &, ArrayEqualFunctor<BSTEventSink<SFRendererInitializedEvent> *, BSTEventSink<SFRendererInitializedEvent> *> const &);
template bool IsInArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator, BSTEventSink<SFRendererInitializedEvent> *>(BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<SFRendererInitializedEvent> *const &);
template BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<SFRendererInitializedEvent> *>::BSTArrayConstIterator(BSTEventSink<SFRendererInitializedEvent> *const *);
template BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *>::BSTArrayIterator(BSTEventSink<SFRendererInitializedEvent> **);
template BSTEventSource<SFRendererInitializedEvent>::BSTEventSource();
template Scaleform::Render::Matrix2x4<float>::Matrix2x4(Scaleform::Render::Matrix2x4<float> const &);
template Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>::Ptr(Scaleform::Render::DepthStencilBuffer *);
template Scaleform::Ptr<Scaleform::Render::HAL>::Ptr();
template Scaleform::Ptr<Scaleform::Render::Palette>::Ptr();
template Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::Ptr(Scaleform::Render::RenderBufferManager *);
template Scaleform::Ptr<Scaleform::Render::Renderer2D>::Ptr();
template Scaleform::Ptr<Scaleform::Render::TextureManager>::Ptr(Scaleform::Render::TextureManager *);
template Scaleform::Ptr<Scaleform::Render::TextureManager>::Ptr();
template BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<SFRendererInitializedEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *>::~BSTArrayIterator();
template Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::HAL>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Palette>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::RenderBufferManager>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::Renderer2D>::~Ptr();
template Scaleform::Ptr<Scaleform::Render::TextureManager>::~Ptr();
template void * Scaleform::NewOverrideBase<72>::operator new(unsigned __int64);
template void * Scaleform::NewOverrideBase<72>::operator new(unsigned __int64, Scaleform::MemAddressStub *);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::operator new(unsigned __int64);
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 72>::operator new(unsigned __int64);
template void Scaleform::NewOverrideBase<72>::operator delete(void *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 72>::operator delete(void *);
template Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer> const & Scaleform::Ptr<Scaleform::Render::DepthStencilBuffer>::operator=(Scaleform::Render::DepthStencilBuffer *);
template Scaleform::Ptr<Scaleform::Render::HAL> const & Scaleform::Ptr<Scaleform::Render::HAL>::operator=(Scaleform::Render::HAL &);
template Scaleform::Ptr<Scaleform::Render::HAL> const & Scaleform::Ptr<Scaleform::Render::HAL>::operator=(Scaleform::Render::HAL *);
template Scaleform::Ptr<Scaleform::Render::Renderer2D> const & Scaleform::Ptr<Scaleform::Render::Renderer2D>::operator=(Scaleform::Render::Renderer2D &);
template Scaleform::Ptr<Scaleform::Render::Renderer2D> const & Scaleform::Ptr<Scaleform::Render::Renderer2D>::operator=(Scaleform::Render::Renderer2D *);
template Scaleform::Ptr<Scaleform::Render::TextureManager> const & Scaleform::Ptr<Scaleform::Render::TextureManager>::operator=(Scaleform::Render::TextureManager &);
template Scaleform::Ptr<Scaleform::Render::TextureManager> const & Scaleform::Ptr<Scaleform::Render::TextureManager>::operator=(Scaleform::Render::TextureManager *);
template bool BSTArrayConstIterator<BSTEventSink<SFRendererInitializedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SFRendererInitializedEvent> *> const &) const;
template BSTEventSink<SFRendererInitializedEvent> *const & BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Scaleform::Render::Renderer2D * Scaleform::Ptr<Scaleform::Render::Renderer2D>::operator->() const;
template BSTEventSink<SFRendererInitializedEvent> *& BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *>::operator*() const;
template Scaleform::Render::HAL & Scaleform::Ptr<Scaleform::Render::HAL>::operator*() const;
template BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *> & BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<SFRendererInitializedEvent> *, BSTEventSink<SFRendererInitializedEvent> *>::operator()(BSTEventSink<SFRendererInitializedEvent> *const &, BSTEventSink<SFRendererInitializedEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<SFRendererInitializedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template int Scaleform::AtomicInt<int>::ExchangeAdd_NoSync(int);
template int Scaleform::AtomicOps<int>::ExchangeAdd_NoSync(int volatile *, int);
template Scaleform::Render::HAL * Scaleform::Ptr<Scaleform::Render::HAL>::GetPtr() const;
template Scaleform::Render::TextureManager * Scaleform::Ptr<Scaleform::Render::TextureManager>::GetPtr() const;
template Scaleform::Render::TreeRoot * Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>::GetRenderEntry() const;
template void BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<SFRendererInitializedEvent>::Notify(SFRendererInitializedEvent const &);
template void BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void Scaleform::Render::Matrix2x4<float>::SetMatrix(Scaleform::Render::Matrix2x4<float> const &);
template BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *> BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SFRendererInitializedEvent> *> BSTArray<BSTEventSink<SFRendererInitializedEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void Scaleform::NewOverrideBase<72>::operator delete(void *, Scaleform::MemAddressStub *);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 65>::operator delete(void *);
#endif
