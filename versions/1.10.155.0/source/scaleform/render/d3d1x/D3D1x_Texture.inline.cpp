// The inline functions and templates of headers that the original's compiler wrote out for D3D1x_Texture.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace Render { class __declspec(dllexport) Texture; } }

#include <d3d11.h>
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

template Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>();
template Scaleform::ArrayConstPolicy<8, 8, 0>::ArrayConstPolicy<8, 8, 0>();
template Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayLH<ID3D11Resource *, 72, Scaleform::ArrayConstPolicy<8, 8, 0>>::ArrayLH<ID3D11Resource *, 72, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayLH<ID3D11View *, 72, Scaleform::ArrayConstPolicy<8, 8, 0>>::ArrayLH<ID3D11View *, 72, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::Ptr<ID3D11Device>::Ptr(ID3D11Device *);
template Scaleform::Ptr<ID3D11DeviceContext>::Ptr(ID3D11DeviceContext *);
template Scaleform::RefCountBase<Scaleform::Render::DepthStencilSurface, 72>::RefCountBase<Scaleform::Render::DepthStencilSurface, 72>();
template Scaleform::RefCountBase<Scaleform::Render::Texture, 72>::RefCountBase<Scaleform::Render::Texture, 72>();
template Scaleform::Render::Size<unsigned long>::Size<unsigned long>();
template Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::~ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>();
template Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::~ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>();
template Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::~ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::~ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::~ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::~ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>();
template Scaleform::Ptr<ID3D11Device>::~Ptr<ID3D11Device>();
template Scaleform::Ptr<ID3D11DeviceContext>::~Ptr<ID3D11DeviceContext>();
template Scaleform::RefCountBase<Scaleform::Render::DepthStencilSurface, 72>::~RefCountBase<Scaleform::Render::DepthStencilSurface, 72>();
template Scaleform::RefCountBase<Scaleform::Render::Texture, 72>::~RefCountBase<Scaleform::Render::Texture, 72>();
template bool Scaleform::Render::Size<unsigned long>::operator==(Scaleform::Render::Size<unsigned long> const &) const;
template ID3D11Resource *& Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::operator[](unsigned __int64);
template ID3D11View *& Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::operator[](unsigned __int64);
template ID3D11Device * Scaleform::Ptr<ID3D11Device>::operator->() const;
template ID3D11DeviceContext * Scaleform::Ptr<ID3D11DeviceContext>::operator->() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::Clear();
template void Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::Clear();
template void Scaleform::ConstructorMov<ID3D11Resource *>::Construct(void *);
template void Scaleform::ConstructorMov<ID3D11Resource *>::Construct(void *, ID3D11Resource *const &);
template void Scaleform::ConstructorMov<ID3D11View *>::Construct(void *);
template void Scaleform::ConstructorMov<ID3D11View *>::Construct(void *, ID3D11View *const &);
template void Scaleform::ConstructorMov<ID3D11Resource *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<ID3D11View *>::ConstructArray(void *, unsigned __int64);
template void Scaleform::ConstructorMov<ID3D11Resource *>::Destruct(ID3D11Resource **);
template void Scaleform::ConstructorMov<ID3D11View *>::Destruct(ID3D11View **);
template void Scaleform::ConstructorMov<ID3D11Resource *>::DestructArray(ID3D11Resource **, unsigned __int64);
template void Scaleform::ConstructorMov<ID3D11View *>::DestructArray(ID3D11View **, unsigned __int64);
template unsigned __int64 Scaleform::ArrayConstPolicy<8, 8, 0>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::GetCapacity() const;
template unsigned __int64 Scaleform::ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::GetCapacity() const;
template Scaleform::Render::DepthStencilSurface * Scaleform::List<Scaleform::Render::DepthStencilSurface, Scaleform::Render::DepthStencilSurface>::GetFirst();
template Scaleform::Render::Texture * Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::GetFirst();
template unsigned __int64 Scaleform::ArrayConstPolicy<8, 8, 0>::GetGranularity() const;
template unsigned __int64 Scaleform::ArrayConstPolicy<8, 8, 0>::GetMinCapacity() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::GetSize() const;
template unsigned __int64 Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::GetSize() const;
template bool Scaleform::List<Scaleform::Render::DepthStencilSurface, Scaleform::Render::DepthStencilSurface>::IsEmpty() const;
template bool Scaleform::List<Scaleform::Render::Texture, Scaleform::Render::Texture>::IsEmpty() const;
template bool Scaleform::ConstructorMov<ID3D11Resource *>::IsMovable();
template bool Scaleform::ConstructorMov<ID3D11View *>::IsMovable();
template bool Scaleform::ArrayConstPolicy<8, 8, 0>::NeverShrinking() const;
template void Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::PushBack(ID3D11Resource *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>>::PushBack(ID3D11View *const &);
template void Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>>::PushBack(Scaleform::Render::TextureFormat *const &);
template void Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::PushBack(ID3D11Resource *const &);
template void Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::PushBack(ID3D11View *const &);
template void Scaleform::ArrayData<Scaleform::Render::TextureFormat *, Scaleform::AllocatorLH<Scaleform::Render::TextureFormat *, 2>, Scaleform::ArrayDefaultPolicy>::PushBack(Scaleform::Render::TextureFormat *const &);
template void Scaleform::ListNode<Scaleform::Render::DepthStencilSurface>::RemoveNode();
template void Scaleform::ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::Reserve(void const *, unsigned __int64);
template void Scaleform::ArrayData<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::Resize(unsigned __int64);
template void Scaleform::ArrayData<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::Resize(unsigned __int64);
template void Scaleform::ArrayDataBase<ID3D11Resource *, Scaleform::AllocatorLH<ID3D11Resource *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayDataBase<ID3D11View *, Scaleform::AllocatorLH<ID3D11View *, 72>, Scaleform::ArrayConstPolicy<8, 8, 0>>::ResizeNoConstruct(void const *, unsigned __int64);
template void Scaleform::ArrayConstPolicy<8, 8, 0>::SetCapacity(unsigned __int64);
