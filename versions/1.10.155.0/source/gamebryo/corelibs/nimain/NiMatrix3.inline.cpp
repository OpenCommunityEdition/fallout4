// The inline functions and templates of headers that the original's compiler wrote out for NiMatrix3.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint4;

#include <directxmath.h>
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"

template __m128 DirectX::XMVectorPermute<0, 1, 6, 7>(__m128 const &, __m128 const &);
template __m128 DirectX::XMVectorPermute<0, 5, 2, 7>(__m128 const &, __m128 const &);
template __m128 DirectX::Internal::PermuteHelper<228, 0, 1, 0, 1>::Permute(__m128 const &, __m128 const &);
template __m128 DirectX::Internal::PermuteHelper<228, 0, 0, 1, 1>::Permute(__m128 const &, __m128 const &);
