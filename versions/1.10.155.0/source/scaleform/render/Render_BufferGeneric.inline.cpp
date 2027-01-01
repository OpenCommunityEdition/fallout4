// The inline functions and templates of headers that the original's compiler wrote out for Render_BufferGeneric.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) RenderBufferManager; } }
namespace Scaleform { namespace Render { namespace RBGenericImpl { class __declspec(dllexport) RenderTarget; } } }
namespace Scaleform { namespace Render { namespace RBGenericImpl { class __declspec(dllexport) DepthStencilBuffer; } } }

#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_buffer.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/src/render/render_buffergeneric.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::List();
template Scaleform::Ptr<Scaleform::Render::DepthStencilSurface>::Ptr(Scaleform::Render::DepthStencilSurface &);
template Scaleform::Ptr<Scaleform::Render::DepthStencilSurface>::Ptr();
template Scaleform::RefCountBase<Scaleform::Render::RenderBufferManager, 72>::RefCountBase();
template Scaleform::Ptr<Scaleform::Render::DepthStencilSurface>::~Ptr();
template Scaleform::RefCountBase<Scaleform::Render::RenderBufferManager, 72>::~RefCountBase();
template Scaleform::Ptr<Scaleform::Render::DepthStencilSurface> const & Scaleform::Ptr<Scaleform::Render::DepthStencilSurface>::operator=(Scaleform::Render::DepthStencilSurface *);
template struct EmitConversion<Scaleform::Ptr<Scaleform::Render::DepthStencilSurface>, Scaleform::Render::DepthStencilSurface *>;
template unsigned long Scaleform::Render::Size<unsigned long>::Area() const;
template void Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::Clear();
template void Scaleform::Ptr<Scaleform::Render::TextureManager>::Clear();
template Scaleform::Render::RBGenericImpl::CacheData * Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::GetFirst();
template Scaleform::Render::RBGenericImpl::CacheData * Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::GetLast();
template bool Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::IsNull(Scaleform::Render::RBGenericImpl::CacheData const *) const;
template bool Scaleform::Render::Size<unsigned long>::IsNull() const;
template void Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::PushFront(Scaleform::Render::RBGenericImpl::CacheData *);
template void Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData>::PushListToFront(Scaleform::List<Scaleform::Render::RBGenericImpl::CacheData, Scaleform::Render::RBGenericImpl::CacheData> &);
template void Scaleform::ListNode<Scaleform::Render::RBGenericImpl::CacheData>::RemoveNode();
