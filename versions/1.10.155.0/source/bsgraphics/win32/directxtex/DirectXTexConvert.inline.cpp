// The inline functions and templates of headers that the original's compiler wrote out for DirectXTexConvert.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <directxmath.h>
#include <memory>
#include <xmmintrin.h>
#include "bsgraphics/win32/directxtex/scoped.h"

template unsigned int DirectX::XMMax<unsigned int>(unsigned int, unsigned int);
template __m128 DirectX::XMVectorPermute<2, 1, 0, 7>(__m128 const &, __m128 const &);
template __m128 DirectX::XMVectorSwizzle<1, 2, 3, 0>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<1, 0, 3, 2>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<2, 1, 0, 3>(__m128 const &);
template __m128 DirectX::XMVectorSwizzle<0, 3, 2, 1>(__m128 const &);
template float const & std::max<float>(float const &, float const &);
template float const & std::min<float>(float const &, float const &);
template std::_Unique_ptr_base<__m128, aligned_deleter, 1>::_Unique_ptr_base(__m128 *);
template std::unique_ptr<__m128, aligned_deleter>::unique_ptr(__m128 *);
template __m128 DirectX::Internal::PermuteHelper<198, 0, 0, 0, 1>::Permute(__m128 const &, __m128 const &);
template __m128 * std::unique_ptr<__m128, aligned_deleter>::get() const;
template aligned_deleter & std::_Unique_ptr_base<__m128, aligned_deleter, 1>::get_deleter();
