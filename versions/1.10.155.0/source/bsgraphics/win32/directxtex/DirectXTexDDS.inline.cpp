// The inline functions and templates of headers that the original's compiler wrote out for DirectXTexDDS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) handle_closer;
namespace DirectX { class __declspec(dllexport) Blob; }
namespace DirectX { class __declspec(dllexport) ScratchImage; }

#include <memory>
#include "bsgraphics/win32/directxtex/directxtex.h"
#include "bsgraphics/win32/directxtex/scoped.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned __int64 const & std::min<unsigned __int64>(unsigned __int64 const &, unsigned __int64 const &);
template std::_Unique_ptr_base<unsigned int, std::default_delete<unsigned int[]>, 1>::_Unique_ptr_base(unsigned int *);
template std::_Unique_ptr_base<DirectX::Image, std::default_delete<DirectX::Image[]>, 1>::_Unique_ptr_base(DirectX::Image *);
template std::_Unique_ptr_base<void, handle_closer, 1>::_Unique_ptr_base(void *);
template std::default_delete<unsigned int[]>::default_delete();
template std::default_delete<DirectX::Image[]>::default_delete();
template std::unique_ptr<unsigned int[], std::default_delete<unsigned int[]>>::unique_ptr();
template std::unique_ptr<DirectX::Image[], std::default_delete<DirectX::Image[]>>::unique_ptr(DirectX::Image *);
template std::unique_ptr<void, handle_closer>::unique_ptr(void *);
template std::unique_ptr<unsigned int[], std::default_delete<unsigned int[]>>::~unique_ptr();
template std::unique_ptr<DirectX::Image[], std::default_delete<DirectX::Image[]>>::~unique_ptr();
template std::unique_ptr<void, handle_closer>::~unique_ptr();
template DirectX::Image & std::unique_ptr<DirectX::Image[], std::default_delete<DirectX::Image[]>>::operator[](unsigned __int64) const;
template void std::default_delete<unsigned int[]>::operator()(unsigned int *) const;
template void std::default_delete<DirectX::Image[]>::operator()(DirectX::Image *) const;
template void std::unique_ptr<unsigned int[], std::default_delete<unsigned int[]>>::_Delete();
template void std::unique_ptr<DirectX::Image[], std::default_delete<DirectX::Image[]>>::_Delete();
template void std::unique_ptr<void, handle_closer>::_Delete();
template unsigned int * std::unique_ptr<unsigned int[], std::default_delete<unsigned int[]>>::get() const;
template DirectX::Image * std::unique_ptr<DirectX::Image[], std::default_delete<DirectX::Image[]>>::get() const;
template void * std::unique_ptr<void, handle_closer>::get() const;
template std::default_delete<unsigned int[]> & std::_Unique_ptr_base<unsigned int, std::default_delete<unsigned int[]>, 1>::get_deleter();
template std::default_delete<DirectX::Image[]> & std::_Unique_ptr_base<DirectX::Image, std::default_delete<DirectX::Image[]>, 1>::get_deleter();
template handle_closer & std::_Unique_ptr_base<void, handle_closer, 1>::get_deleter();
template void std::unique_ptr<unsigned int[], std::default_delete<unsigned int[]>>::reset(unsigned int *);
template struct Emit<void * (*)(void *), &safe_handle>;
