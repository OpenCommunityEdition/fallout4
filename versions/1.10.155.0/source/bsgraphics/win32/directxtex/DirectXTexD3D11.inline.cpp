// The inline functions and templates of headers that the original's compiler wrote out for DirectXTexD3D11.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <d3d11.h>
#include <memory>
#include "bsgraphics/win32/directxtex/scoped.h"

template ScopedObject<ID3D11Resource>::ScopedObject(ID3D11Resource *);
template ScopedObject<ID3D11Texture1D>::ScopedObject(ID3D11Texture1D *);
template ScopedObject<ID3D11Texture2D>::ScopedObject(ID3D11Texture2D *);
template ScopedObject<ID3D11Texture3D>::ScopedObject(ID3D11Texture3D *);
template std::_Unique_ptr_base<D3D11_SUBRESOURCE_DATA, std::default_delete<D3D11_SUBRESOURCE_DATA[]>, 1>::_Unique_ptr_base(D3D11_SUBRESOURCE_DATA *);
template std::default_delete<D3D11_SUBRESOURCE_DATA[]>::default_delete<D3D11_SUBRESOURCE_DATA[]>();
template std::unique_ptr<D3D11_SUBRESOURCE_DATA[], std::default_delete<D3D11_SUBRESOURCE_DATA[]>>::unique_ptr(D3D11_SUBRESOURCE_DATA *);
template ScopedObject<ID3D11Resource>::~ScopedObject<ID3D11Resource>();
template ScopedObject<ID3D11Texture1D>::~ScopedObject<ID3D11Texture1D>();
template ScopedObject<ID3D11Texture2D>::~ScopedObject<ID3D11Texture2D>();
template ScopedObject<ID3D11Texture3D>::~ScopedObject<ID3D11Texture3D>();
template std::unique_ptr<D3D11_SUBRESOURCE_DATA[], std::default_delete<D3D11_SUBRESOURCE_DATA[]>>::~unique_ptr<D3D11_SUBRESOURCE_DATA[], std::default_delete<D3D11_SUBRESOURCE_DATA[]>>();
template D3D11_SUBRESOURCE_DATA & std::unique_ptr<D3D11_SUBRESOURCE_DATA[], std::default_delete<D3D11_SUBRESOURCE_DATA[]>>::operator[](unsigned __int64) const;
template ID3D11Texture1D * ScopedObject<ID3D11Texture1D>::operator->();
template ID3D11Texture2D * ScopedObject<ID3D11Texture2D>::operator->();
template ID3D11Texture3D * ScopedObject<ID3D11Texture3D>::operator->();
template ID3D11Resource ** ScopedObject<ID3D11Resource>::operator&();
template ID3D11Texture1D ** ScopedObject<ID3D11Texture1D>::operator&();
template ID3D11Texture2D ** ScopedObject<ID3D11Texture2D>::operator&();
template ID3D11Texture3D ** ScopedObject<ID3D11Texture3D>::operator&();
template void std::default_delete<D3D11_SUBRESOURCE_DATA[]>::operator()(D3D11_SUBRESOURCE_DATA *) const;
template ID3D11Resource * ScopedObject<ID3D11Resource>::Get() const;
template ID3D11Texture1D * ScopedObject<ID3D11Texture1D>::Get() const;
template ID3D11Texture2D * ScopedObject<ID3D11Texture2D>::Get() const;
template ID3D11Texture3D * ScopedObject<ID3D11Texture3D>::Get() const;
template void std::unique_ptr<D3D11_SUBRESOURCE_DATA[], std::default_delete<D3D11_SUBRESOURCE_DATA[]>>::_Delete();
template D3D11_SUBRESOURCE_DATA * std::unique_ptr<D3D11_SUBRESOURCE_DATA[], std::default_delete<D3D11_SUBRESOURCE_DATA[]>>::get() const;
template std::default_delete<D3D11_SUBRESOURCE_DATA[]> & std::_Unique_ptr_base<D3D11_SUBRESOURCE_DATA, std::default_delete<D3D11_SUBRESOURCE_DATA[]>, 1>::get_deleter();
